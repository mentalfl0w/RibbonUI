# Ribbon control interactions

Run from the repository root with a built dynamic plugin and the matching Qt SDK.
The import root contains the `RibbonUIQML` directory. Tests use Qt Quick Test and need
a window that can receive focus. Do not interact with that window during a run.

```sh
"$QT_ROOT/bin/qmltestrunner" -import "$PWD/build/qml" -input tests/qml/controlchecks/tst_RibbonControls.qml
```

CI runs the same file on Qt 5.15.2 and Qt 6.12.1 LTS. On headless Linux, start a display
(e.g. xvfb-run) and use QT_QUICK_BACKEND=software for these input tests.
Use the separate renderchecks suite with OpenGL to test masks and blur.

`tst_RibbonControls.qml` checks window and control border colors, local palette
overrides, popup and control radii, text selection, focus and read-only behavior.
It exercises radio buttons in both styles, switches, mouse and keyboard steps,
split-button menu navigation, slider buttons and combo-box selection.

The dark-mode checks sample rendered pixels on the button face, inside a
checkbox preview and on each half of a split button. They wait for the visual
states to settle and avoid glyphs, outlines and rounded corners.

To include the theme editor and blur geometry, pass the whole directory to Qt Quick Test.

```sh
"$QT_ROOT/bin/qmltestrunner" -import "$PWD/build/qml" -input tests/qml/controlchecks
```

`tst_ThemeCenter.qml` checks presets, typed colors, invalid input, live bindings in
both modes, per-control overrides, border locking and reset. `tst_BlurMapping.qml`
moves source and bar parents, checks overlap, removes the source and compares
the resulting capture rectangles with the mapped scene coordinates.

`tst_ScrollArrows.qml` creates a scroll bar asynchronously, expands its track,
then presses each end. Both orientations verify the glyph, hover and pressed
colors, pointer ownership and the exact single-step change.

`tst_SwitchContrast.qml` checks the rendered label's text color in both modes,
local and theme fills, translucent surfaces, the black/white crossover, explicit
overrides and an animated transition without an intermediate gray foreground.

`tst_deferredmenus.qml` checks that context menus are created on first use
and reused per editor. It covers selection, focus, read-only and password
behavior, view-only labels and live theme changes. `tst_deferredtips.qml`
checks delayed hover, cancellation, focus, disabled states and popup ownership.

`tst_RibbonTabLoading.qml` checks group dimensions, default neighbor loading,
cancellation of delayed preloading, direct selection and re-entry. It uses
short and long timer intervals to exercise both ways of opening a page.

`tst_GraphicsLifetime.qml` checks that closing a tour also releases the
highlight overlay, including when its exit callback requests a refresh.
It checks reopening and confirms that an offscreen preloaded tab keeps
its layout, remains visible while sliding out and reuses its controls.

`tst_TourTargets.qml` checks a delayed target, adjacent steps sharing the same
target and closing the tour before its target exists. `tst_BackstageNavigation.qml`
checks the visible page on opening, jumping, executing a command and reopening.
`tst_MessageGroup.qml` checks the selected row and height when messages arrive
in a burst, expand, clear and arrive again.

For Qt 6, also run the version-independent Qt Quick imports in a separate
directory to verify native menu separator handling and shadow opacity on
6.12 and their fallbacks on 6.8.

```sh
"$QT_ROOT/bin/qmltestrunner" -import "$PWD/build/qml" -input tests/qml/qt6checks
```
