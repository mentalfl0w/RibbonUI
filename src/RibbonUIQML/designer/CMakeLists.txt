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
    foreach(scene IN ITEMS RibbonButtonPreview RibbonWithNotificationPreview)
        configure_file("${scene}.ui.qml" "${design_project_dir}/${scene}.ui.qml" COPYONLY)
    endforeach()
    foreach(scene IN ITEMS RibbonGalleryPreview.qml RibbonGalleryPreviewForm.ui.qml)
        configure_file("${scene}" "${design_project_dir}/${scene}" COPYONLY)
    endforeach()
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
