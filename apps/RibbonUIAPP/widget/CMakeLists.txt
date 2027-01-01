add_executable(RibbonUIAPPWidgets WIN32 MACOSX_BUNDLE main.cpp)
target_link_libraries(RibbonUIAPPWidgets PRIVATE RibbonWidgetGallery)
set_target_properties(RibbonUIAPPWidgets PROPERTIES
    OUTPUT_NAME RibbonUI-APP-Widgets
    MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
    MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/app/$<IF:$<CONFIG:Debug>,debug,release>")

target_compile_definitions(RibbonUIAPPWidgets PRIVATE RIBBONUI_APP_VERSION="${PROJECT_VERSION}")
