param([string]$qmodName = "")

$ErrorActionPreference = "Stop"

& qpm s generate-modjson
if ($LASTEXITCode -ne 0) { exit $LASTEXITCode }

$modJsonPath = "./mod.json"
if (-not (Test-Path $modJsonPath)) {
    throw "mod.json was not generated"
}

if ([string]::IsNullOrWhiteSpace($qmodName)) {
    $qmodName = "VainSabers"
}

$fileList = @($modJsonPath)

$mod = Get-Content $modJsonPath -Raw | ConvertFrom-Json
foreach ($entry in @($mod.modFiles) + @($mod.lateModFiles)) {
    $path = "./build/$entry"
    if (-not (Test-Path $path)) { $path = "./extern/libs/$entry" }
    if (-not (Test-Path $path)) { throw "Could not find mod file: $entry" }
    $fileList += $path
}

foreach ($entry in @($mod.libraryFiles)) {
    $path = "./build/$entry"
    if (-not (Test-Path $path)) { $path = "./extern/libs/$entry" }
    if (-not (Test-Path $path)) { throw "Could not find library file: $entry" }
    $fileList += $path
}

$cover = "./cover.png"
if (Test-Path $cover) { $fileList += $cover }

$zipPath = "$qmodName.zip"
$qmodPath = "$qmodName.qmod"
Remove-Item $zipPath, $qmodPath -Force -ErrorAction SilentlyContinue
Compress-Archive -Path $fileList -DestinationPath $zipPath
Move-Item $zipPath $qmodPath -Force
