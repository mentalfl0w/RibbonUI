find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Designer UiPlugin)
add_library(RibbonDesignerPages STATIC gallerypage.cpp gallerypage.h)
target_include_directories(RibbonDesignerPages PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(RibbonDesignerPages PUBLIC RibbonWidgetGallery)
set_target_properties(RibbonDesignerPages PROPERTIES AUTOMOC ON POSITION_INDEPENDENT_CODE ON)
add_library(RibbonUIWidgetDesigner MODULE designerplugin.cpp)
target_link_libraries(RibbonUIWidgetDesigner PRIVATE RibbonDesignerPages
    Qt${QT_VERSION_MAJOR}::Designer Qt${QT_VERSION_MAJOR}::UiPlugin)
set_target_properties(RibbonUIWidgetDesigner PROPERTIES AUTOMOC ON
    LIBRARY_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/plugins/designer>"
    RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/plugins/designer>")
install(TARGETS RibbonUIWidgetDesigner
    LIBRARY DESTINATION plugins/designer RUNTIME DESTINATION plugins/designer)
set(preview_dir "${RIBBONUI_SOURCE_DIR}/tests/designer")
install(FILES "${preview_dir}/RibbonDesignerPreview.ui"
    DESTINATION "${CMAKE_INSTALL_DATADIR}/RibbonUI/designer")
add_executable(RibbonUIWidgetPreview preview.cpp "${preview_dir}/RibbonDesignerPreview.ui")
target_link_libraries(RibbonUIWidgetPreview PRIVATE RibbonDesignerPages)
set_target_properties(RibbonUIWidgetPreview PROPERTIES
    AUTOUIC ON
    AUTOUIC_SEARCH_PATHS "${preview_dir}"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/app/$<IF:$<CONFIG:Debug>,debug,release>")

if(BUILD_TESTING)
    add_subdirectory("${RIBBONUI_SOURCE_DIR}/tests/designer" "${CMAKE_CURRENT_BINARY_DIR}/tests")
endif()
