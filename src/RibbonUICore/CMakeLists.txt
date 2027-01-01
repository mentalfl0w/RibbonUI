cmake_minimum_required(VERSION 3.21)
if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    project(RibbonUICore LANGUAGES CXX)
    include(GNUInstallDirs)
    include(CTest)
endif()

if(NOT DEFINED QT_VERSION_MAJOR)
    find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui)
endif()
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui)

# The same glyph tables feed both the C++ and QML enums.
foreach(face IN ITEMS Regular Filled)
    set(table "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons${face}.inc")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${table}")
    file(READ "${table}" icons_${face})
endforeach()
configure_file(include/RibbonUICore/ribbonicons.h.in generated/RibbonUICore/ribbonicons.h @ONLY)

add_library(RibbonUICore INTERFACE)
add_library(RibbonUI::Core ALIAS RibbonUICore)
target_compile_features(RibbonUICore INTERFACE cxx_std_17)
target_include_directories(RibbonUICore INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/generated>"
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)
target_link_libraries(RibbonUICore INTERFACE Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Gui)

set_target_properties(RibbonUICore PROPERTIES EXPORT_NAME Core)
if(BUILD_TESTING)
    add_subdirectory(../../tests/core "${CMAKE_CURRENT_BINARY_DIR}/tests")
endif()
