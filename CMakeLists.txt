cmake_minimum_required(VERSION 3.21)

project(RibbonUI_Project VERSION 1.2.0 LANGUAGES CXX)

# Find Qt Package
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)

# Set Qt SDK Directory
set(QT_SDK_DIR ${Qt${QT_VERSION_MAJOR}_DIR}/../../..)
cmake_path(SET QT_SDK_DIR NORMALIZE ${QT_SDK_DIR})
list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_LIST_DIR}/.cmake/ ${CMAKE_CURRENT_LIST_DIR}/3rdparty/Qt5QMLPlugin)

# Set RibbonUI QML Plugin Directory
option(RIBBONUI_BUILD_QUICK "Build the RibbonUI Quick module and optional demo." ON)
option(RIBBONUI_BUILD_EXAMPLES "Build RibbonUI APP." ON)
option(RIBBONUI_BUILD_QWINDOWKIT "Build QWindowKit." ON)
option(RIBBONUI_BUILD_STATIC_LIB "Build RibbonUI static library." OFF)
option(RIBBONUI_UNIVERSAL_BUILD_MACOS "Universal build RibbonUI for macOS." ON)

if(APPLE AND RIBBONUI_UNIVERSAL_BUILD_MACOS)
    if(QT_VERSION VERSION_GREATER_EQUAL 6.0)
        set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "" FORCE)
    else()
        set(CMAKE_OSX_ARCHITECTURES "x86_64" CACHE STRING "" FORCE)
        set(RIBBONUI_UNIVERSAL_BUILD_MACOS OFF)
    endif()
else()
    set(RIBBONUI_UNIVERSAL_BUILD_MACOS OFF)
endif()

add_subdirectory(core)
option(RIBBONUI_BUILD_WIDGETS "Build native RibbonUI controls" OFF)
option(RIBBONUI_WIDGET_TESTS "Test native RibbonUI controls" OFF)
if(RIBBONUI_WIDGET_TESTS)
    enable_testing()
    set(RIBBONUI_BUILD_WIDGETS ON)
endif()
if(RIBBONUI_BUILD_WIDGETS)
    add_subdirectory(widgets)
endif()
option(RIBBONUI_BUILD_WIDGET_APP "Build the native RibbonUIAPP gallery" OFF)
if(RIBBONUI_BUILD_WIDGET_APP)
    if(NOT TARGET RibbonUI::Widgets)
        add_subdirectory(widgets)
    endif()
    add_subdirectory(RibbonUIAPP/widgets)
endif()
if(NOT RIBBONUI_BUILD_QUICK)
    return()
endif()

if(NOT RIBBONUI_QML_PLUGIN_DIRECTORY)
    set(RIBBONUI_QML_PLUGIN_DIRECTORY ${QT_SDK_DIR}/qml/RibbonUI CACHE PATH "RibbonUI Plugin Path")
endif()

if (RIBBONUI_BUILD_QWINDOWKIT)
    # Recent Qt SDKs package private targets separately. Resolve them in the
    # parent scope so QWindowKit's static link interface is also visible here.
    if(QT_VERSION VERSION_GREATER_EQUAL "6.10")
        find_package(Qt6 REQUIRED COMPONENTS CorePrivate GuiPrivate QuickPrivate)
    endif()
    set(QWINDOWKIT_BUILD_STATIC ON)
    set(QWINDOWKIT_BUILD_EXAMPLES OFF)
    set(QWINDOWKIT_BUILD_QUICK ON)
    set(QWINDOWKIT_BUILD_WIDGETS OFF)
    set(QWINDOWKIT_ENABLE_STYLE_AGENT ON)
    set(QWINDOWKIT_INSTALL OFF)
    add_subdirectory(3rdparty/qwindowkit)
endif()

add_subdirectory(lib_source)

if (RIBBONUI_BUILD_EXAMPLES)
    add_subdirectory(RibbonUIAPP)
endif()

message("---------------------------- RibbonUI ----------------------------")
message("Build RibbonUI APP: ${RIBBONUI_BUILD_EXAMPLES}")
message("Build RibbonUI static library: ${RIBBONUI_BUILD_STATIC_LIB}")
message("Build QWindowKit: ${RIBBONUI_BUILD_QWINDOWKIT}")
message("Universal build RibbonUI for macOS: ${RIBBONUI_UNIVERSAL_BUILD_MACOS}")
message("RibbonUI QML Plugin Path: ${RIBBONUI_QML_PLUGIN_DIRECTORY}")
message("------------------------------------------------------------------")
