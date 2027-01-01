include(CMakePackageConfigHelpers)
set(package_dir "${CMAKE_INSTALL_LIBDIR}/cmake/RibbonUI")
install(TARGETS RibbonUICore EXPORT RibbonUITargets)
install(DIRECTORY src/RibbonUICore/include/ DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    FILES_MATCHING PATTERN "*.h")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/src/RibbonUICore/generated/RibbonUICore/ribbonicons.h"
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/RibbonUICore")
if(TARGET RibbonUIWidget)
    install(TARGETS RibbonUIWidget EXPORT RibbonUITargets ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")
    install(DIRECTORY src/RibbonUIWidget/include/ DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
        FILES_MATCHING PATTERN "*.h")
endif()
set(RIBBONUI_PACKAGE_WIDGETS ${RIBBONUI_BUILD_WIDGETS})
if(TARGET RibbonUIWidget)
    set(RIBBONUI_PACKAGE_WIDGETS ON)
endif()
configure_package_config_file(cmake/RibbonUIConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/RibbonUIConfig.cmake" INSTALL_DESTINATION "${package_dir}")
write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/RibbonUIConfigVersion.cmake"
    COMPATIBILITY SameMajorVersion)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/RibbonUIConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/RibbonUIConfigVersion.cmake" DESTINATION "${package_dir}")
install(EXPORT RibbonUITargets NAMESPACE RibbonUI:: DESTINATION "${package_dir}")
