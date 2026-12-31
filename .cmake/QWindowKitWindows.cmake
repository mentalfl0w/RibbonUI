# Backport the registry argument change from QWindowKit 1bd18bc / 919d060
# without pulling in the later changes to Windows frame margins and painting.
# All callers in this revision pass wide string literals. Patch only the build
# copy, leaving the pinned submodule untouched (including for parallel Qt 5 builds).
function(ribbonui_add_windows_qwindowkit)
    set(source "${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/qwindowkit")
    set(staged "${CMAKE_CURRENT_BINARY_DIR}/qwk-src")
    set(header "src/core/qwindowkit_windows.h")
    file(COPY "${source}/" DESTINATION "${staged}"
        PATTERN ".git" EXCLUDE PATTERN "qwindowkit_windows.h" EXCLUDE)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${source}/${header}")
    file(READ "${source}/${header}" content)
    string(FIND "${content}" "class WindowsRegistryKey : public QWinRegistryKey" start)
    if(start LESS 0)
        message(FATAL_ERROR "Review the Windows registry backport for this QWindowKit revision")
    endif()
    string(SUBSTRING "${content}" 0 ${start} prefix)
    string(SUBSTRING "${content}" ${start} -1 wrapper)
    string(REPLACE "QStringView subKey" "const wchar_t *subKey" wrapper "${wrapper}")
    file(CONFIGURE OUTPUT "${staged}/${header}" CONTENT "${prefix}${wrapper}" @ONLY)
    add_subdirectory("${staged}" "${CMAKE_CURRENT_BINARY_DIR}/3rdparty/qwindowkit")
endfunction()
