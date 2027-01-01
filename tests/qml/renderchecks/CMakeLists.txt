cmake_minimum_required(VERSION 3.21)
project(RibbonRenderChecks LANGUAGES CXX)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Quick Qml Gui)

add_executable(ribbon_renderchecks main.cpp)
target_compile_features(ribbon_renderchecks PRIVATE cxx_std_17)
target_link_libraries(ribbon_renderchecks PRIVATE
    Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Qml Qt${QT_VERSION_MAJOR}::Gui)

set(RIBBONUI_IMPORT_ROOT "" CACHE PATH "Directory containing RibbonUIQML/qmldir")
if(RIBBONUI_IMPORT_ROOT)
    enable_testing()
    add_test(NAME ribbon_renderchecks COMMAND ribbon_renderchecks "${RIBBONUI_IMPORT_ROOT}")
    set_tests_properties(ribbon_renderchecks PROPERTIES TIMEOUT 45)
endif()
