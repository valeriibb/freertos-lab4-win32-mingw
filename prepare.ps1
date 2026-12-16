param([Parameter(Mandatory=$true)][string]$FreeRTOSRoot)
$demo = Join-Path $FreeRTOSRoot 'FreeRTOS\Demo\WIN32-MingW'
if (-not (Test-Path -LiteralPath (Join-Path $demo 'main.c'))) { throw "WIN32-MingW demo not found: $demo" }
$mainPath = Join-Path $demo 'main.c'
$main = Get-Content -LiteralPath $mainPath -Raw
$main = $main -replace '(?m)^(\s*#define\s+mainCREATE_SIMPLE_BLINKY_DEMO_ONLY\s+)\d+', '${1}1'
Set-Content -LiteralPath $mainPath -Value $main -Encoding ascii
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'main_blinky.c') -Destination (Join-Path $demo 'main_blinky.c') -Force
