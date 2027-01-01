add_executable(ribbon_core_test core.cpp)
target_link_libraries(ribbon_core_test PRIVATE RibbonUI::Core)
add_test(NAME ribbon_core_test COMMAND ribbon_core_test)
