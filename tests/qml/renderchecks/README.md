# RibbonUI render checks

This standalone executable loads an existing shared RibbonUI QML plugin. Build it with the same Qt SDK as the plugin. The import root is the directory **containing** `RibbonUIQML/qmldir`. Use a separate build directory for each Qt version.

```sh
cmake -S tests/qml/renderchecks -B build/renderchecks \
  -DCMAKE_PREFIX_PATH="$QT_ROOT" \
  -DRIBBONUI_IMPORT_ROOT="$PWD/build/qml"
cmake --build build/renderchecks --config Release
ctest --test-dir build/renderchecks -C Release --output-on-failure
```

Alternatively, run `ribbon_renderchecks /absolute/path/to/build/qml` directly. Ensure the Qt libraries, platform plugin, Qt Quick modules and Qt Graphical Effects (Qt 5) or Qt5Compat.GraphicalEffects (Qt 6) are available to the process.

Use a display and a shader-capable Qt Quick backend. On headless Linux, Mesa llvmpipe via Xvfb works with the OpenGL backend. This differs from `QT_QUICK_BACKEND=software`, which cannot run the mask and blur shaders. The test fails explicitly for that backend.

```sh
LIBGL_ALWAYS_SOFTWARE=1 QSG_RHI_BACKEND=opengl QSG_RENDER_LOOP=basic \
  xvfb-run -a build/renderchecks/ribbon_renderchecks "$PWD/build/qml"
```

The 25 checks read pixels from the actual window. The first checks a transparent asymmetric mask with an opaque child before any radius changes. The remaining checks cover fills at three alpha values with and without opaque children, uniform and asymmetric corner geometry, padding and the rectangular clipping option. The blur checks compare sharp and softened black/white edges at radii 0, 12 and 32. They reverse the source pattern to check that the capture is live and sample both sides of the edge to distinguish blur from ordinary interpolation. They also inspect the capture subtree and verify that a disabled or fully covered effect releases its capture while keeping the assigned target. Each check waits up to three seconds for the scene to settle. Exit status 0 means all checks passed, 1 means a rendering or lifecycle check failed and 2 means the test could not load the requested module or scene.
