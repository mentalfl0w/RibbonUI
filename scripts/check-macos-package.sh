#!/usr/bin/env bash
set -euo pipefail

backend=$1
qt_version=$2
phase=$3
repo=$(cd "$(dirname "$0")/.." && pwd)
cd "$repo"
build="$repo/build"
case "$backend" in
    qml) name=RibbonUI-APP ;;
    widgets) name=RibbonUI-APP-Widgets ;;
    *) printf 'Unknown backend: %s\n' "$backend" >&2; exit 2 ;;
esac

app="$build/app/release/$name.app"
dist="$repo/dist"
archive="$dist/$name-macOS-Qt$qt_version.dmg"
case "$phase" in
    package)
        mkdir -p "$dist"
        deploy=(-dmg -verbose=1)
        if [[ "$backend" == qml ]]; then
            deploy+=("-qmldir=$repo/apps/RibbonUIAPP/qml/qml/Qt6" "-qmlimport=$build/qml")
            find "$QT_ROOT_DIR/qml" -name '*.dSYM' -prune -exec rm -r {} +
            # Avoid optional SQL drivers with external client dependencies.
            find "$QT_ROOT_DIR/plugins/sqldrivers" -type f -name '*.dylib' ! -name 'libqsqlite.dylib' \
                -exec mv {} "$RUNNER_TEMP/" \;
        fi
        "$QT_ROOT_DIR/bin/macdeployqt" "$app" "${deploy[@]}"
        mv "$build/app/release/$name.dmg" "$archive"
        exit
        ;;
    verify) ;;
    *) printf 'Unknown phase: %s\n' "$phase" >&2; exit 2 ;;
esac

install=$(mktemp -d "$RUNNER_TEMP/ribbon-install.XXXXXX")
mount=$(mktemp -d "$RUNNER_TEMP/ribbon-mount.XXXXXX")
cleanup() {
    hdiutil detach "$mount" >/dev/null 2>&1 || true
}
trap cleanup EXIT
hdiutil attach "$archive" -readonly -nobrowse -mountpoint "$mount" < /dev/null
ditto "$mount/$name.app" "$install/$name.app"
hdiutil detach "$mount"
trap - EXIT
if [[ "$backend" == widgets ]] &&
    [[ -n $(find "$install/$name.app/Contents" -name 'QtQuick*.framework' -print -quit) ]]; then
    printf 'Qt Quick was deployed with the Widgets package\n' >&2
    exit 1
fi

# Use an isolated application directory with the SDK and build tree unavailable.
hidden_qt="$QT_ROOT_DIR.package-check-$$"
hidden_build="$build.package-check-$$"
restore() {
    if [[ -d "$hidden_build" ]]; then mv "$hidden_build" "$build"; fi
    if [[ -d "$hidden_qt" ]]; then mv "$hidden_qt" "$QT_ROOT_DIR"; fi
}
trap restore EXIT
mv "$QT_ROOT_DIR" "$hidden_qt"
mv "$build" "$hidden_build"
cd "$install"
env -u QT_PLUGIN_PATH -u QML_IMPORT_PATH -u QML2_IMPORT_PATH -u QT_QPA_PLATFORM \
    -u DYLD_LIBRARY_PATH -u DYLD_FRAMEWORK_PATH -u DYLD_FALLBACK_LIBRARY_PATH \
    PATH=/usr/bin:/bin:/usr/sbin:/sbin perl -e 'alarm shift; exec @ARGV or die $!' 30 \
    "$install/$name.app/Contents/MacOS/$name" "--verify-package=$qt_version" --no-tour --modern
printf '%s opened its main window from the mounted package using Qt %s\n' "$name" "$qt_version"
