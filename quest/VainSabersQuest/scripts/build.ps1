param(
    [switch]$clean
)

$ErrorActionPreference = "Stop"

if ($clean) {
    Remove-Item -Recurse -Force build -ErrorAction SilentlyContinue
}

New-Item -ItemType Directory -Force build | Out-Null

& cmake -G Ninja -DCMAKE_BUILD_TYPE="RelWithDebInfo" -B build
if ($LASTEXITCode -ne 0) { exit $LASTEXITCode }

& cmake --build build
if ($LASTEXITCode -ne 0) { exit $LASTEXITCode }
