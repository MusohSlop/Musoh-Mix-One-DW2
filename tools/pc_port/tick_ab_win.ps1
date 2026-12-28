# One isolated Windows replay. The executable, log, settings, card and all
# readbacks live in a fresh ab\TAG beside the build. Compare these folders
# with ab_compare_win.ps1. Set -Visible for an interactive desktop window.
param(
    [Parameter(Mandatory = $true)][string]$Bin,
    [Parameter(Mandatory = $true)][ValidatePattern('^[A-Za-z0-9_-][A-Za-z0-9_.-]*$')][string]$Tag,
    [ValidateRange(1, 86400)][int]$Seconds = 240,
    [ValidateSet('us', 'jp', 'eu', 'fr', 'de')][string]$Region = 'us',
    [string]$Pad = '',
    [string]$Env = '',
    [string]$GameFiles = '',
    [switch]$Visible
)
$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$Bin = (Resolve-Path -LiteralPath $Bin).Path
if (-not $Pad) { $Pad = Join-Path $PSScriptRoot "pads\$($Region)_free.txt" }
$ticks = Join-Path $PSScriptRoot 'pads\ticks.txt'
if (-not $GameFiles) {
    $options = @((Join-Path $Bin 'game files'), (Join-Path $Bin 'gamefiles'),
                 (Join-Path (Split-Path -Parent $repo) 'pc-windows\gamefiles'))
    $GameFiles = $options | Where-Object { Test-Path -LiteralPath $_ -PathType Container } | Select-Object -First 1
}
if (-not $GameFiles) { throw 'Supply -GameFiles with the directory containing the disc images.' }
$games = (Resolve-Path -LiteralPath $GameFiles).Path
# The old dw2.exe is a bootstrapper. Start the selected game directly so
# the process we wait on is the only process created by the replay.
$game = Join-Path $Bin 'dw2.exe'
$shared = (Test-Path -LiteralPath $game -PathType Leaf) -and
    [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($game)).Contains('dw2_select_region')
if (-not $shared) { $game = Join-Path $Bin "dw2-$Region.exe" }
if (-not (Test-Path -LiteralPath $game -PathType Leaf)) { throw "No game executable for $Region in $Bin" }
$out = Join-Path $Bin "ab\$Tag"
if (Test-Path -LiteralPath $out) { throw "Run already exists. Choose a new -Tag to preserve $out" }
New-Item -ItemType Directory -Path $out | Out-Null
$save = Join-Path $out 'save'
New-Item -ItemType Directory -Path $save | Out-Null
$exe = Join-Path $out (Split-Path -Leaf $game)
Copy-Item -LiteralPath $game -Destination $exe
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
$log = Join-Path $out 'dw2.log'
[IO.File]::WriteAllText((Join-Path $out 'dw2.ini'), $ini, [Text.Encoding]::Default)
$vars = @{
    DW2_NOMOVIE = '1'; DW2_RESOLUTION = '1'; DW2_FIXED_SEED = '1'; DW2_LOCKSTEP = '1';
    DW2_DIGEST = (Join-Path $out 'digest.txt'); DW2_SHOTDIR = $out;
    DW2_TICKSHOTS = (Get-Content -LiteralPath $ticks -Raw).Trim()
    DW2_PAD = (Get-Content -LiteralPath $Pad -Raw).Trim()
    DW2_SAVES = $save; DW2_GAME = $Region; DW2_GAMEFILES = $null; DW2_NOCRASHBOX = '1'
}
if (-not $Visible) { $vars.DW2_REPLAY_HIDDEN = '\\.\DISPLAY1' }
foreach ($kv in ($Env -split ';')) {
    if ($kv -match '^\s*([^=]+)=(.*)$') { $vars[$matches[1].Trim()] = $matches[2] }
}
$saved = @{}
try {
    foreach ($k in $vars.Keys) {
        $saved[$k] = [Environment]::GetEnvironmentVariable($k)
        [Environment]::SetEnvironmentVariable($k, $vars[$k])
    }
    $style = if ($Visible) { 'Normal' } else { 'Hidden' }
    $p = Start-Process -FilePath $exe -WorkingDirectory $out -WindowStyle $style -PassThru
    if (!$p.WaitForExit($Seconds * 1000)) {
        if (!$p.CloseMainWindow() -or !$p.WaitForExit(5000)) {
            if (!$p.HasExited) { $p.Kill(); $p.WaitForExit() }
        }
    } elseif ($p.ExitCode -ne 0) {
        throw "Game exited with $($p.ExitCode). See $log"
    }
} finally {
    foreach ($k in $saved.Keys) { [Environment]::SetEnvironmentVariable($k, $saved[$k]) }
}
if ($shared -and !(Select-String -LiteralPath $log -SimpleMatch "shared game: selected $Region (" -Quiet)) {
    throw "Game did not confirm release $Region. See $log"
}
if (Select-String -LiteralPath $log -Pattern 'crash:|fatal:' -Quiet) { throw "Game reported an error. See $log" }
$n = (Get-Content -LiteralPath (Join-Path $out 'digest.txt') | Measure-Object).Count
$f = (Get-ChildItem -LiteralPath $out -Filter '*.ppm' | Measure-Object).Count
if (!$n) { throw "Missing tick data. See $log" }
"$Tag finished with $n ticks and $f frames."
