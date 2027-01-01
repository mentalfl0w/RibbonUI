cmake_minimum_required(VERSION 3.21)
project(RibbonDocumentComparison LANGUAGES CXX)

set(RIBBONUI_BUILD_QUICK OFF)
set(RIBBONUI_BUILD_WIDGETS ON)
add_subdirectory(../.. RibbonUI)
add_executable(document_widgets ../NativeWidgets/main.cpp)
target_link_libraries(document_widgets PRIVATE RibbonUI::Widget)

find_package(Qt6 REQUIRED COMPONENTS Quick)
set(RIBBONUI_IMPORT_ROOT "" CACHE PATH "Directory containing the shared RibbonUI QML module")
find_library(ribbon_plugin NAMES RibbonUIQML PATHS "${RIBBONUI_IMPORT_ROOT}/RibbonUIQML" NO_DEFAULT_PATH REQUIRED)
add_executable(document_qml main.cpp formatter.h)
set_target_properties(document_qml PROPERTIES AUTOMOC ON)
target_compile_features(document_qml PRIVATE cxx_std_17)
target_include_directories(document_qml PRIVATE ../../src/RibbonUIQML/include)
target_link_libraries(document_qml PRIVATE Qt6::Quick "${ribbon_plugin}")
target_compile_definitions(document_qml PRIVATE
    RIBBON_DOCUMENT_QML="${CMAKE_CURRENT_SOURCE_DIR}/Document.qml"
    RIBBON_DOCUMENT_IMPORT="${RIBBONUI_IMPORT_ROOT}")
