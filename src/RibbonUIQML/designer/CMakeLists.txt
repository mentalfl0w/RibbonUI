# Ship Qt Quick design metadata beside qmldir and stage the editable preview scenes.
configure_file(RibbonUIQML.metainfo
    "${RIBBONUI_QML_PLUGIN_DIRECTORY}/RibbonUIQML.metainfo" COPYONLY)
if(RIBBONUI_BUILD_QML_DESIGN_PREVIEW)
    if(RIBBONUI_BUILD_STATIC_LIB)
        message(FATAL_ERROR "QML design tools need a shared RibbonUIQML plugin")
    endif()
    get_filename_component(preview_import_root "${RIBBONUI_QML_PLUGIN_DIRECTORY}" DIRECTORY)
    file(TO_CMAKE_PATH "${preview_import_root}" preview_import_root)
    set(design_project_dir "${CMAKE_BINARY_DIR}/design/RibbonUIQML")
    configure_file(RibbonWithNotificationPreview.ui.qml
        "${design_project_dir}/RibbonWithNotificationPreview.ui.qml" COPYONLY)
    foreach(scene IN ITEMS RibbonGalleryPreview.qml RibbonGalleryPreviewForm.ui.qml)
        configure_file("${scene}" "${design_project_dir}/${scene}" COPYONLY)
    endforeach()
    if(QT_VERSION_MAJOR EQUAL 5)
        # Qt 5's Form Editor resolves a local component before loading the module's QML.
        configure_file(RibbonButtonPreview.ui.qml
            "${design_project_dir}/RibbonButtonCanvas.qml" COPYONLY)
        configure_file(RibbonButtonPreviewQt5.ui.qml
            "${design_project_dir}/RibbonButtonPreview.ui.qml" COPYONLY)
        foreach(scene IN ITEMS RibbonWindowCanvas.qml RibbonWindowPreview.ui.qml RibbonGalleryCanvas.qml)
            configure_file("${scene}" "${design_project_dir}/${scene}" COPYONLY)
        endforeach()
        set(page_index 0)
        foreach(page IN ITEMS Basic Input Progress Indicator Views Others)
            configure_file(RibbonGalleryPage.ui.qml.in
                "${design_project_dir}/Ribbon${page}Preview.ui.qml" @ONLY)
            math(EXPR page_index "${page_index} + 1")
        endforeach()
    else()
        configure_file(RibbonButtonPreview.ui.qml
            "${design_project_dir}/RibbonButtonPreview.ui.qml" COPYONLY)
    endif()
    # Preview the same six pages and view examples that ship in RibbonUIAPP.
    set(app_qml_dir "${RIBBONUI_SOURCE_DIR}/apps/RibbonUIAPP/qml/qml/Qt${QT_VERSION_MAJOR}/components")
    foreach(component IN ITEMS TabBar RibbonTableViewExample RibbonMessageListViewExample)
        configure_file("${app_qml_dir}/${component}.qml" "${design_project_dir}/${component}.qml" COPYONLY)
    endforeach()
    configure_file("${RIBBONUI_SOURCE_DIR}/apps/RibbonUIAPP/resources/imgs/heart.png"
        "${design_project_dir}/heart.png" COPYONLY)
    configure_file(RibbonDesignPreview.qmlproject.in
        "${design_project_dir}/RibbonDesignPreview.qmlproject" @ONLY)
    add_subdirectory("${RIBBONUI_SOURCE_DIR}/tests/qml/designpreview"
        "${CMAKE_CURRENT_BINARY_DIR}/designpreview")
endif()
