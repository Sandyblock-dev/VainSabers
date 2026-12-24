param([string]$qmodName = "")

$ErrorActionPreference = "Stop"

$templatePath = "./mod.template.json"
if (-not (Test-Path $templatePath)) {
    throw "mod.template.json was not found"
}

$template = Get-Content $templatePath -Raw | ConvertFrom-Json
$template._QPVersion = "0.1.2"
$template.name = "VainSabers"
$template.id = "vainsabers"
$template.author = "Vainstains"
$template.version = "0.1.0"
$template.packageId = "com.beatgames.beatsaber"
$template.packageVersion = "1.40.8_7379"
$template.modFiles = @("libvainsabers.so")
$template.libraryFiles = @()
$template | ConvertTo-Json -Depth 10 | Set-Content "./mod.json"

$modJsonPath = "./mod.json"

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
