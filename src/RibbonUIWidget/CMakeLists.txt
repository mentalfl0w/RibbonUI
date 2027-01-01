find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
add_library(RibbonUIWidget STATIC ribbonwidgetresources.qrc
    include/RibbonUIWidget/ribbonwidgettheme.h src/ribbonwidgettheme.cpp
    include/RibbonUIWidget/ribboncontrols.h src/ribboncontrols.cpp
    include/RibbonUIWidget/ribbonpickers.h src/ribbonpickers.cpp)
add_library(RibbonUI::Widget ALIAS RibbonUIWidget)
set_target_properties(RibbonUIWidget PROPERTIES AUTOMOC ON AUTORCC ON POSITION_INDEPENDENT_CODE ON EXPORT_NAME Widget)
target_include_directories(RibbonUIWidget PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
target_include_directories(RibbonUIWidget PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include/RibbonUIWidget")
target_link_libraries(RibbonUIWidget PUBLIC RibbonUI::Core Qt${QT_VERSION_MAJOR}::Widgets)
target_compile_definitions(RibbonUIWidget PRIVATE RIBBONUI_WIDGET_VERSION="${PROJECT_VERSION}")

# Pair the two existing public enums by name. The faces have different gaps.
file(READ "${CMAKE_CURRENT_BINARY_DIR}/../RibbonUICore/generated/RibbonUICore/ribbonicons.h" icons)
string(REGEX MATCHALL "[a-zA-Z_][a-zA-Z0-9_]*=[0-9]+" entries "${icons}")
set(mapping "")
foreach(entry IN LISTS entries)
    string(REPLACE "=" ";" pair "${entry}")
    list(GET pair 0 name)
    list(GET pair 1 glyph)
    if(DEFINED regular_${name})
        string(APPEND mapping "case ${regular_${name}}: return ${glyph};\n")
    else()
        set(regular_${name} "${glyph}")
    endif()
endforeach()
file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/filled.inc" CONTENT "@mapping@" @ONLY)
target_include_directories(RibbonUIWidget PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")

target_sources(RibbonUIWidget PRIVATE include/RibbonUIWidget/ribbonwidgets.h)
foreach(group IN ITEMS inputs shell overlays progress visuals table paper)
    target_sources(RibbonUIWidget PRIVATE include/RibbonUIWidget/ribbon${group}.h src/ribbon${group}.cpp)
endforeach()
