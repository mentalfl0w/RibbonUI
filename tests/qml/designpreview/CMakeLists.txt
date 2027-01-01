find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Quick Test)
add_executable(ribbon_qml_design_preview preview.cpp)
target_link_libraries(ribbon_qml_design_preview PRIVATE Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)
add_dependencies(ribbon_qml_design_preview RibbonUIQML)
if(BUILD_TESTING)
    add_test(NAME ribbon_qml_design_preview COMMAND ribbon_qml_design_preview
        "${preview_import_root}" "${design_project_dir}")
    set_tests_properties(ribbon_qml_design_preview PROPERTIES TIMEOUT 30
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software")
endif()
