# tick_ab_win.ps1 -Bin DIR -Tag T [-Seconds S] [-Region us] [-Pad FILE] [-Env "K=V;K=V"]: one lockstep run of the
# Windows program in DIR (dw2.exe, dw2-REGION.exe: tools/pc_port/win_fetch.sh) on this PC's GPU, the
# frames taken by tick (DW2_TICKSHOTS) and the tick digest written, as tools/pc_port/tick_ab.sh does on the Linux
# guest. Writes DIR\ab\T: frame-N.ppm, digest.txt, dw2.log. A window opens on the desktop for the run.
# Compare two runs with tools/pc_port/ab_compare_win.ps1. Daniel agreed to test windows on his desktop (2026-12-02).
param(
    [Parameter(Mandatory = $true)][string]$Bin,
    [Parameter(Mandatory = $true)][string]$Tag,
    [int]$Seconds = 240,
    [string]$Region = 'us',
    [string]$Pad = '',
    [string]$Env = ''
)
$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
if (-not $Pad) { $Pad = Join-Path $repo "tools\pc_port\pads\$($Region)_free.txt" }
$ticks = Join-Path $repo 'tools\pc_port\pads\ticks.txt'
$games = 'F:\Claude Decomps\DW2\pc-windows\gamefiles'
$out = Join-Path $Bin "ab\$Tag"
if (Test-Path $out) { Remove-Item -Recurse -Force $out }
New-Item -ItemType Directory -Force $out | Out-Null
# the run folder: the program's settings (a window, x1, the release) and nothing of the user's own
$ini = @"
renderer=vulkan
resolution=1
fps=60
vsync=0
antialiasing=off
window=window
aspect=4:3
voice=disc
movies=original
volume=0
gamefiles=$($games -replace '\\','/')
game=$Region
"@
Set-Content -Encoding ascii (Join-Path $Bin 'dw2.ini') $ini
Remove-Item (Join-Path $Bin 'dw2.log') -ErrorAction SilentlyContinue
$vars = @{
    DW2_NOMOVIE = '1'; DW2_RESOLUTION = '1'; DW2_FIXED_SEED = '1'; DW2_LOCKSTEP = '1';
    DW2_DIGEST = (Join-Path $out 'digest.txt'); DW2_SHOTDIR = $out;
    DW2_TICKSHOTS = (Get-Content $ticks -Raw).Trim(); DW2_PAD = (Get-Content $Pad -Raw).Trim()
}
foreach ($kv in ($Env -split ';')) { if ($kv -match '^\s*([^=]+)=(.*)$') { $vars[$matches[1].Trim()] = $matches[2] } }
$saved = @{}
foreach ($k in $vars.Keys) { $saved[$k] = [Environment]::GetEnvironmentVariable($k); [Environment]::SetEnvironmentVariable($k, $vars[$k]) }
try {
    $p = Start-Process -FilePath (Join-Path $Bin 'dw2.exe') -WorkingDirectory $Bin -PassThru
    if (-not $p.WaitForExit($Seconds * 1000)) { Stop-Process -Id $p.Id -Force; Start-Sleep -Seconds 2 }
} finally {
    foreach ($k in $vars.Keys) { [Environment]::SetEnvironmentVariable($k, $saved[$k]) }
}
Copy-Item (Join-Path $Bin 'dw2.log') $out -ErrorAction SilentlyContinue
$n = if (Test-Path (Join-Path $out 'digest.txt')) { (Get-Content (Join-Path $out 'digest.txt')).Count } else { 0 }
$f = (Get-ChildItem $out -Filter '*.ppm' -ErrorAction SilentlyContinue).Count
$c = if (Test-Path (Join-Path $out 'dw2.log')) { (Select-String -Path (Join-Path $out 'dw2.log') -Pattern 'crash|fatal').Count } else { 0 }
"$($Tag): $n ticks, $f frames; $c crash lines"
