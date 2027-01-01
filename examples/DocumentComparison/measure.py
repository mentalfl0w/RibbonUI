"""Capture and measure the examples on an otherwise empty 1280×900 X11 display."""
import argparse
import ctypes as C
import json
import os
from pathlib import Path
import subprocess
import time

from PIL import ImageGrab, Image, ImageDraw, ImageFont
import numpy as np


def bind(library, name, result, *arguments):
    function = getattr(library, name)
    function.restype = result
    function.argtypes = arguments
    return function


class Pointer:
    def __init__(self):
        xlib = C.CDLL("libX11.so.6")
        xtest = C.CDLL("libXtst.so.6")
        display = bind(xlib, "XOpenDisplay", C.c_void_p, C.c_char_p)(None)
        if not display:
            raise RuntimeError("No X11 display")
        self.display = display
        self.motion = bind(xtest, "XTestFakeMotionEvent", C.c_int, C.c_void_p,
                           C.c_int, C.c_int, C.c_int, C.c_ulong)
        self.button = bind(xtest, "XTestFakeButtonEvent", C.c_int, C.c_void_p,
                           C.c_uint, C.c_int, C.c_ulong)
        self.flush = bind(xlib, "XFlush", C.c_int, C.c_void_p)

    def move(self, x, y):
        self.motion(self.display, -1, x, y, 0)
        self.flush(self.display)

    def click(self, x, y):
        self.motion(self.display, -1, x, y, 0)
        self.button(self.display, 1, 1, 0)
        self.button(self.display, 1, 0, 0)
        self.flush(self.display)


def grab(bounds):
    return ImageGrab.grab(bbox=bounds, xdisplay=os.environ["DISPLAY"]).convert("RGB")


def wait_for(predicate):
    deadline = time.perf_counter() + 5
    while time.perf_counter() < deadline:
        if predicate():
            return
        time.sleep(.002)
    raise RuntimeError("Timed out waiting for the expected view")


def sample(binary, output, kind, pointer, trial):
    window = (40, 40, 1080, 800)
    paper = (230, 325, 360, 362)
    toolbar = (56, 141, 460, 204)

    def visible_document():
        rgb = np.asarray(grab(paper))
        light = rgb.mean(axis=2) > 240
        dark = rgb.mean(axis=2) < 60
        return light.mean() > .70 and dark.sum() > 35

    pointer.move(1160, 850)
    start = time.perf_counter()
    log = output / f"{kind}.log"
    with log.open("w") as stream:
        process = subprocess.Popen([binary], stdout=stream, stderr=stream)
    try:
        wait_for(visible_document)
        startup = (time.perf_counter() - start) * 1000
        time.sleep(.65)
        rss = int(next(line.split()[1] for line in
                       Path(f"/proc/{process.pid}/status").read_text().splitlines()
                       if line.startswith("VmRSS:"))) / 1024
        home = np.asarray(grab(toolbar), dtype=np.int16)
        if trial == 0:
            grab(window).save(output / f"{kind}-home.png")
        timings = []
        for repeat in range(3):
            start = time.perf_counter()
            pointer.click(201, 85)
            wait_for(lambda: np.abs(np.asarray(grab(toolbar), dtype=np.int16) - home).mean() > 2.5)
            timings.append((time.perf_counter() - start) * 1000)
            time.sleep(.28)
            insert = np.asarray(grab(toolbar), dtype=np.int16)
            if np.abs(insert - home).mean() <= 2.5:
                raise RuntimeError("Insert tab did not stay visible")
            if trial == repeat == 0:
                pointer.move(1160, 850)
                grab(window).save(output / f"{kind}-insert.png")
            pointer.click(141, 85)
            wait_for(lambda: np.abs(np.asarray(grab(toolbar), dtype=np.int16) - home).mean() < 2.5)
            time.sleep(.28)
        return {"startup_ms": startup, "rss_mib": rss, "insert_ms": timings}
    finally:
        if process.poll() is None:
            process.terminate()
        process.wait(timeout=5)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("qml", type=Path)
    parser.add_argument("widgets", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--runs", type=int, default=7)
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    pointer = Pointer()
    binaries = [("qml", args.qml), ("widgets", args.widgets)]
    data = {kind: [] for kind, _ in binaries}
    for trial in range(args.runs + 1):
        order = binaries if trial % 2 == 0 else reversed(binaries)
        for kind, binary in order:
            result = sample(binary.resolve(), args.output, kind, pointer, trial)
            if trial:
                data[kind].append(result)
            print(kind, trial, result, flush=True)
    (args.output / "samples.json").write_text(json.dumps(data, indent=2) + "\n")
    canvas = Image.new("RGB", (2112, 1620), "#e8edf5")
    draw = ImageDraw.Draw(canvas)
    font = ImageFont.truetype("DejaVuSans-Bold.ttf", 26)
    for row, tab in enumerate(("home", "insert")):
        for col, (kind, label) in enumerate((("qml", "QML"), ("widgets", "QWidget"))):
            x, y = 10 + col * 1052, row * 810
            draw.text((x + 12, y + 8), f"{label}   /   {tab.title()}", font=font, fill="#20477b")
            canvas.paste(Image.open(args.output / f"{kind}-{tab}.png"), (x, y + 42))
    canvas.save(args.output / "RibbonUI-apps.png")


if __name__ == "__main__":
    main()
