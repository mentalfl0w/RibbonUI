[CmdletBinding()]
param (
    [Parameter(Mandatory)][ValidateSet('qml', 'widgets')][string]$Backend,
    [Parameter(Mandatory)][string]$QtVersion
)

$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$build = Join-Path $repo 'build'
$qt = $env:QT_ROOT_DIR
$name = if ($Backend -eq 'qml') { 'RibbonUI-APP' } else { 'RibbonUI-APP-Widgets' }
$exe = "$name.exe"
$dist = Join-Path $repo 'dist'
$runId = [guid]::NewGuid().ToString('N')
$stage = Join-Path $env:RUNNER_TEMP "$name-stage-$runId"
$install = Join-Path $env:RUNNER_TEMP "$name-install-$runId"
$archive = Join-Path $dist "$name-Windows-Qt$QtVersion.zip"
New-Item -ItemType Directory -Force -Path $dist, $stage, $install | Out-Null
Copy-Item (Join-Path $build "app/release/$exe") $stage

$deploy = @('--release', '--no-translations', '--compiler-runtime',
    '--plugindir', (Join-Path $stage 'plugins'))
if ($Backend -eq 'qml') {
    Copy-Item (Join-Path $build 'app/release/RibbonUIQML.dll') $stage
    $deploy += @('--qmldir', (Join-Path $repo 'apps/RibbonUIAPP/qml/qml/Qt6'),
        '--qmlimport', (Join-Path $build 'qml'))
}
& (Join-Path $qt 'bin/windeployqt.exe') @deploy (Join-Path $stage $exe)
if ($LASTEXITCODE) { throw "windeployqt returned $LASTEXITCODE" }
$crt = Join-Path $env:VCToolsRedistDir 'x64/Microsoft.VC143.CRT'
Copy-Item (Join-Path $crt '*.dll') $stage

if ($Backend -eq 'qml') {
    $module = Join-Path $stage 'qml/RibbonUIQML'
    New-Item -ItemType Directory -Path $module -Force | Out-Null
    Copy-Item (Join-Path $build 'qml/RibbonUIQML/qmldir') $module
    Copy-Item (Join-Path $build 'app/release/RibbonUIQML.dll') $module
}
Set-Content (Join-Path $stage 'qt.conf') -Encoding ascii -Value @('[Paths]', 'Plugins=plugins', 'QmlImports=qml')
if ($Backend -eq 'widgets' -and (Get-ChildItem $stage -Recurse -File -Filter 'Qt6Quick*.dll')) {
    throw 'Qt Quick was deployed with the Widgets package'
}

Compress-Archive -Path (Join-Path $stage '*') -DestinationPath $archive -Force
Expand-Archive -Path $archive -DestinationPath $install

# Move the SDK and build tree aside while testing a fresh extraction.
$hiddenQt = "$qt.package-check-$PID"
$hiddenBuild = "$build.package-check-$PID"
try {
    Move-Item -LiteralPath $qt -Destination $hiddenQt
    Move-Item -LiteralPath $build -Destination $hiddenBuild
    $start = [System.Diagnostics.ProcessStartInfo]::new((Join-Path $install $exe))
    $start.UseShellExecute = $false
    $start.WorkingDirectory = $install
    foreach ($argument in @("--verify-package=$QtVersion", '--no-tour', '--modern')) {
        $start.ArgumentList.Add($argument)
    }
    foreach ($key in @($start.Environment.Keys)) {
        if ($key -match '^(QT_|QML)') { $start.Environment.Remove($key) | Out-Null }
    }
    $start.Environment['Path'] = "$env:SystemRoot\System32;$env:SystemRoot"
    $process = [System.Diagnostics.Process]::Start($start)
    if (!$process.WaitForExit(30000)) {
        $process.Kill()
        $process.WaitForExit()
        throw 'Timed out launching the extracted Windows package'
    }
    if ($process.ExitCode -ne 0) { throw "Packaged app returned $($process.ExitCode)" }
} finally {
    if (Test-Path -LiteralPath $hiddenBuild) { Move-Item -LiteralPath $hiddenBuild -Destination $build }
    if (Test-Path -LiteralPath $hiddenQt) { Move-Item -LiteralPath $hiddenQt -Destination $qt }
}
Write-Host "$name opened its main window from the extracted package using Qt $QtVersion"
