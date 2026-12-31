cmake_minimum_required(VERSION 3.21)
project(RibbonUICore LANGUAGES CXX)

if(NOT DEFINED QT_VERSION_MAJOR)
    find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui)
endif()
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui)

# The existing public QML enums are the sole source of glyph numbers. Generate
# a header without QML registration macros so a Widgets-only build needs no Qml.
set(icon_source "${CMAKE_CURRENT_SOURCE_DIR}/../lib_source/include/definitions.h")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${icon_source}")
file(READ "${icon_source}" icon_definitions)
foreach(face IN ITEMS Regular Filled)
    string(REGEX MATCH "enum[ \t\n\r]+class[ \t\n\r]+RibbonIcons_${face}[ \t\n\r]*[{]([^}]*)[}]"
        icon_enum "${icon_definitions}")
    if(NOT icon_enum)
        message(FATAL_ERROR "Cannot read RibbonIcons_${face} from ${icon_source}")
    endif()
    set(icons_${face} "${CMAKE_MATCH_1}")
endforeach()
configure_file(include/ribbonicons.h.in generated/ribbonicons.h @ONLY)

add_library(RibbonUICore INTERFACE)
add_library(RibbonUI::Core ALIAS RibbonUICore)
target_compile_features(RibbonUICore INTERFACE cxx_std_17)
target_include_directories(RibbonUICore INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/generated>"
)
target_link_libraries(RibbonUICore INTERFACE Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Gui)

if(PROJECT_IS_TOP_LEVEL)
    include(CTest)
    if(BUILD_TESTING)
        add_executable(ribbon_core_test tests/core.cpp)
        target_link_libraries(ribbon_core_test PRIVATE RibbonUI::Core)
        add_test(NAME ribbon_core_test COMMAND ribbon_core_test)
    endif()
endif()
