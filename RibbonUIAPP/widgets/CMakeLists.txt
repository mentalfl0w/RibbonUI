add_executable(RibbonUIAPPWidgets WIN32 MACOSX_BUNDLE main.cpp)
target_link_libraries(RibbonUIAPPWidgets PRIVATE RibbonUI::Widgets)
set_target_properties(RibbonUIAPPWidgets PROPERTIES
    OUTPUT_NAME RibbonUI-APP-Widgets
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/app/$<IF:$<CONFIG:Debug>,debug,release>")

set_target_properties(RibbonUIAPPWidgets PROPERTIES AUTORCC ON)
target_sources(RibbonUIAPPWidgets PRIVATE artwork.qrc)
