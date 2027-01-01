cmake_minimum_required(VERSION 3.21)
project(RibbonTableChecks LANGUAGES NONE)

set(RIBBONUI_IMPORT_ROOT "" CACHE PATH "Directory containing RibbonUIQML/qmldir")
if(NOT EXISTS "${RIBBONUI_IMPORT_ROOT}/RibbonUIQML/qmldir")
    message(FATAL_ERROR "Set RIBBONUI_IMPORT_ROOT to the QML import root of a shared RibbonUI build")
endif()
find_program(QMLTESTRUNNER NAMES qmltestrunner HINTS ${CMAKE_PREFIX_PATH} PATH_SUFFIXES bin REQUIRED)
enable_testing()
add_test(NAME ribbon_tablechecks COMMAND "${QMLTESTRUNNER}"
    -import "${RIBBONUI_IMPORT_ROOT}" -input "${CMAKE_CURRENT_SOURCE_DIR}/tst_RibbonTableView.qml")
set_tests_properties(ribbon_tablechecks PROPERTIES TIMEOUT 45)
