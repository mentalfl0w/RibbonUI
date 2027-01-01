find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS UiTools)
add_executable(ribbon_widget_designer_test designer.cpp)
target_link_libraries(ribbon_widget_designer_test PRIVATE Qt${QT_VERSION_MAJOR}::Designer
    Qt${QT_VERSION_MAJOR}::UiTools Qt${QT_VERSION_MAJOR}::Widgets)
add_dependencies(ribbon_widget_designer_test RibbonUIWidgetDesigner)
add_test(NAME ribbon_widget_designer COMMAND ribbon_widget_designer_test
    "$<TARGET_FILE:RibbonUIWidgetDesigner>" "${CMAKE_CURRENT_SOURCE_DIR}/RibbonDesignerPreview.ui")
set_tests_properties(ribbon_widget_designer PROPERTIES TIMEOUT 30 ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
