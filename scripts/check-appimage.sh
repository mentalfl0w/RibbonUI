#!/usr/bin/env bash
# Verify the packaged demo without falling back to the runner's Qt installation.
set -euo pipefail
image=$(realpath "$1")
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"
"$image" --appimage-extract >/dev/null

env -u LD_LIBRARY_PATH -u QML2_IMPORT_PATH -u QML_IMPORT_PATH -u QT_PLUGIN_PATH \
    -u QT_QPA_PLATFORM_PLUGIN_PATH -u QT_ROOT_DIR PATH=/usr/bin:/bin LC_ALL=C.UTF-8 \
    QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 \
    xvfb-run -a -s '-screen 0 1600x1000x24' bash -eu <<'CHECK'
./squashfs-root/AppRun >app-start.log 2>&1 &
pid=$!
trap 'kill "$pid" 2>/dev/null || true' EXIT
for attempt in {1..100}; do
    if xdotool search --onlyvisible --name 'RibbonUI APP' >/dev/null; then
        echo "Found the packaged RibbonUI demo window"
        exit 0
    fi
    kill -0 "$pid" 2>/dev/null || break
    sleep 0.2
done
cat app-start.log
exit 1
CHECK
