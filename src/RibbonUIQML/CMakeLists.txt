cmake_minimum_required(VERSION 3.21)

project(RibbonUIQML VERSION ${PROJECT_VERSION} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(GNUInstallDirs)

# Qt version check to set up standard project settings
if(QT_VERSION VERSION_GREATER_EQUAL "6.3")
    qt_standard_project_setup()
else()
    # Automatic Qt moc, rcc, and uic processing for older Qt versions
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)
    set(CMAKE_AUTOUIC ON)
endif()

# Find Qt package
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Core Quick Qml LinguistTools REQUIRED)

# Determine library type and plugin target name based on build type
if (RIBBONUI_BUILD_STATIC_LIB)
    set(LIB_TYPE "STATIC")
    set(PLUGIN_TARGET_NAME "")
    set(RIBBONUI_QML_PLUGIN_DIRECTORY ${CMAKE_BINARY_DIR}/qml/RibbonUI)
else()
    set(LIB_TYPE "SHARED")
    set(PLUGIN_TARGET_NAME ${PROJECT_NAME})
endif()

# List all ts files to be used in the project
set(ts_files i18n/RibbonUI_zh_CN.ts i18n/RibbonUI_en_US.ts)

# List of QML files to be included in the project
set(qml_files
    RibbonTabBar.qml RibbonTabButton.qml RibbonView.qml
    RibbonTabPage.qml RibbonTabGroup.qml RibbonButton.qml
    RibbonBottomBar.qml RibbonIcon.qml RibbonToolTip.qml
    RibbonTitleBar.qml RibbonSlider.qml RibbonSwitchButton.qml
    RibbonCheckBox.qml RibbonMenu.qml RibbonMenuItem.qml
    RibbonShadow.qml RibbonBlur.qml RibbonMenuSeparator.qml
    RibbonPaperView.qml RibbonPushButton.qml RibbonRectangle.qml
    RibbonText.qml RibbonTextBoxMenu.qml RibbonPopup.qml
    RibbonPopupDialog.qml RibbonLineEdit.qml RibbonTextEdit.qml
    RibbonComboBox.qml RibbonSpinBox.qml RibbonScrollIndicator.qml
    RibbonScrollBar.qml RibbonWindow.qml RibbonMessage.qml
    RibbonMessageListView.qml RibbonTour.qml RibbonTourContent.qml
    RibbonBackStageView.qml RibbonBackStagePage.qml RibbonBackStageGroup.qml
    RibbonRadioButton.qml RibbonBackStageMenuItem.qml RibbonTourItem.qml
    RibbonObject.qml RibbonProgressBar.qml RibbonProgressRing.qml
    RibbonBusyBar.qml RibbonBusyRing.qml RibbonPageIndicator.qml
    RibbonMessageBar.qml RibbonMessageBarGroup.qml RibbonSplashScreen.qml
    RibbonSplashScreenContent.qml RibbonTableView.qml RibbonDelegateChoice.qml
)

# Set the QML prefix path
set(qml_prefix "qml/Qt${QT_VERSION_MAJOR}/")

# Add prefix to all QML files
list(TRANSFORM qml_files PREPEND ${qml_prefix})
list(APPEND qml_files "qml/RibbonThemeCenter.qml")
list(APPEND qml_files qml/RibbonSwatchColorPicker.qml qml/RibbonColorPicker.qml qml/RibbonDatePicker.qml)
# Rectangle gained individual corner radii in Qt 6.7.
if(QT_VERSION_MAJOR EQUAL 6 AND QT_VERSION VERSION_LESS "6.7")
    list(APPEND qml_files "qml/Qt5/RibbonSurface.qml")
else()
    list(APPEND qml_files "${qml_prefix}RibbonSurface.qml")
endif()

foreach(face IN ITEMS Regular Filled)
    set(table "${RIBBONUI_SOURCE_DIR}/src/RibbonUICore/resources/icons${face}.inc")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${table}")
    file(READ "${table}" icons_${face})
endforeach()
configure_file(include/RibbonUIQML/definitions.h.in generated/RibbonUIQML/definitions.h @ONLY)

# List of source files to be included in the project
set (source_files
    include/RibbonUIQML/ribbonui.h src/ribbonui.cpp
    "${CMAKE_CURRENT_BINARY_DIR}/generated/RibbonUIQML/definitions.h"
    include/RibbonUIQML/ribbontheme.h src/ribbontheme.cpp
    include/RibbonUIQML/platformsupport.h
    include/RibbonUIQML/ribbonlocalization.h src/ribbonlocalization.cpp
    include/RibbonUIQML/ribbonsingleton.h
    include/RibbonUIQML/ribbonconfig.h src/ribbonconfig.cpp
)

# Configure version header
set(__ribbonui_project_version "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH}")
string(TOUPPER ${PROJECT_NAME} __ribbonui_project_name)
string(TOLOWER ${PROJECT_NAME} __ribbonui_project_name_lower)
configure_file(${RIBBONUI_SOURCE_DIR}/cmake/version.h.in ${CMAKE_CURRENT_BINARY_DIR}/${__ribbonui_project_name_lower}_version.h)
list(APPEND source_files ${CMAKE_CURRENT_BINARY_DIR}/${__ribbonui_project_name_lower}_version.h)

# Add platform-specific source files for Apple
if(APPLE)
    list(APPEND source_files src/platformsupport.mm)
endif()

# Set properties for QML files
foreach(qmlfile ${qml_files})
    get_filename_component(fixedfile "${qmlfile}" NAME)
    set_source_files_properties(${qmlfile} PROPERTIES QT_RESOURCE_ALIAS ${fixedfile})
    if(QT_VERSION_MAJOR EQUAL 5)
        # Match Qt 6's 1.0 QML exports so versioned imports from 1.1.1 still resolve.
        set_source_files_properties(${qmlfile} PROPERTIES QT_QML_SOURCE_VERSIONS "1.0;${RIBBONUI_QML_VERSION}")
    endif()
endforeach(qmlfile)

# Include Qt5 QML plugin for Qt versions less than 6.0
if(QT_VERSION VERSION_LESS 6.0)
    include(Qt5QMLPlugin)
    set(design_support NO_PUBLIC_SOURCES)
    if(RIBBONUI_BUILD_QML_DESIGN_PREVIEW)
        list(APPEND design_support DESIGNER_SUPPORTED)
    endif()
    set(__qml_plugin_depend_module "QWindowKit")
    set(__qml_plugin_depend_module_version 1.0)
endif()

# Define the RibbonUI library
qt_add_library(${PROJECT_NAME} ${LIB_TYPE})
add_library(RibbonUI::QML ALIAS ${PROJECT_NAME})
set_target_properties(${PROJECT_NAME} PROPERTIES AUTORCC ON)
if(QT_VERSION_MAJOR EQUAL 5 AND RIBBONUI_BUILD_QML_DESIGN_PREVIEW)
    target_compile_definitions(${PROJECT_NAME} PRIVATE RIBBONUI_QT5_DESIGN_PREVIEW)
endif()

# Add i18n files
set_source_files_properties(${ts_files} PROPERTIES OUTPUT_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/i18n)

if(QT_VERSION VERSION_LESS 6.0)
    qt5_create_translation_plus(qm_files ${CMAKE_CURRENT_SOURCE_DIR} ${ts_files})
    foreach(qm_file ${qm_files})
        string(REPLACE "${CMAKE_CURRENT_SOURCE_DIR}/" "" r_qm_file ${qm_file})
        list(APPEND r_qm_files ${r_qm_file})
    endforeach()
    qt5_add_resources_plus(${PROJECT_NAME} "${PROJECT_NAME}-translations"
        PREFIX "/"
        FILES ${r_qm_files}
    )
    # Qt5QMLPlugin only depends on the generator target. Refresh the staged
    # translations on incremental builds when the .qm contents change.
    foreach(qm_file IN LISTS qm_files)
        file(RELATIVE_PATH staged_qm "${CMAKE_CURRENT_SOURCE_DIR}" "${qm_file}")
        add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/${staged_qm}"
            APPEND DEPENDS "${qm_file}")
    endforeach()
else()
    qt6_create_translation(qm_files ${CMAKE_CURRENT_SOURCE_DIR} ${ts_files})
    foreach(qm_file ${qm_files})
        string(REPLACE "${CMAKE_CURRENT_SOURCE_DIR}/" "" r_qm_file ${qm_file})
        list(APPEND r_qm_files ${r_qm_file})
    endforeach()
    qt6_add_resources(${PROJECT_NAME} "${PROJECT_NAME}-translations"
        PREFIX "/"
        FILES ${r_qm_files}
    )
endif()

if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    set(design_support DESIGNER_SUPPORTED)
    get_filename_component(import_root "${RIBBONUI_QML_PLUGIN_DIRECTORY}" DIRECTORY)
    list(APPEND QML_IMPORT_PATH "${import_root}")
    list(REMOVE_DUPLICATES QML_IMPORT_PATH)
    set(QML_IMPORT_PATH "${QML_IMPORT_PATH}" CACHE STRING "QML import paths for Qt Creator" FORCE)
endif()

set(font ../RibbonUICore/resources/FluentSystemIcons-Resizable.ttf)
set(mark ../RibbonUICore/resources/imgs/icon.png)
set_source_files_properties("${font}" PROPERTIES QT_RESOURCE_ALIAS resources/FluentSystemIcons-Resizable.ttf)
set_source_files_properties("${mark}" PROPERTIES QT_RESOURCE_ALIAS resources/imgs/icon.png)

# Define the QML module for the library
qt_add_qml_module(${PROJECT_NAME}
    PLUGIN_TARGET ${PLUGIN_TARGET_NAME}
    OUTPUT_DIRECTORY ${RIBBONUI_QML_PLUGIN_DIRECTORY}
    URI RibbonUI
    VERSION ${RIBBONUI_QML_VERSION}
    ${design_support}
    QML_FILES ${qml_files}
    SOURCES ${source_files}
    RESOURCES "${font}" "${mark}"
    RESOURCE_PREFIX "/qt/qml/"
)

# Set properties for MinGW and MSVC compilers
if (MINGW)
    set_target_properties(${PROJECT_NAME} PROPERTIES PREFIX "")
endif()

if (MSVC)
    set_target_properties(${PROJECT_NAME} PROPERTIES DEBUG_POSTFIX "d")
endif()

# Set target compile definitions
target_compile_definitions(${PROJECT_NAME}
    PRIVATE $<$<OR:$<CONFIG:Debug>,$<CONFIG:RelWithDebInfo>>:QT_QML_DEBUG>
)
if(RIBBONUI_BUILD_STATIC_LIB)
    # Consumers must import the static QML plugin and avoid DLL import attributes.
    target_compile_definitions(${PROJECT_NAME} PUBLIC RIBBONUI_BUILD_STATIC_LIB)
else()
    target_compile_definitions(${PROJECT_NAME} PRIVATE RIBBONUI_LIBRARY)
endif()

# Link required libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt::Quick
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    RibbonUI::Core
    QWindowKit::Quick
)

# Include directories
target_include_directories(${PROJECT_NAME} PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_BINARY_DIR}/generated
    PRIVATE ${PROJECT_SOURCE_DIR}/include/RibbonUIQML
    ${CMAKE_CURRENT_BINARY_DIR}/generated/RibbonUIQML
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${PROJECT_BINARY_DIR}
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(${PROJECT_NAME} PRIVATE QT_QML_DEBUG)
endif()

# Install QML plugin directory
install(DIRECTORY "${RIBBONUI_QML_PLUGIN_DIRECTORY}/" DESTINATION imports/RibbonUI)

add_subdirectory(designer)
