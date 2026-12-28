# Compare two isolated replay folders. Use -Mode Frames for different
# executable layouts when matching address maps are unavailable.
param(
    [Parameter(Mandatory = $true)][string]$A,
    [Parameter(Mandatory = $true)][string]$B,
    [ValidateSet('Both', 'Frames', 'Ticks')][string]$Mode = 'Both'
)
$ErrorActionPreference = 'Stop'

function Compare-Dw2Frames([string]$First, [string]$Second) {
    $frames = @(Get-ChildItem -LiteralPath $First -File -Filter 'frame-*.ppm')
    $others = @(Get-ChildItem -LiteralPath $Second -File -Filter 'frame-*.ppm')
    if (!$frames.Count -or !$others.Count) { throw 'Expected frame captures in both folders.' }
    $matched = 0
    foreach ($file in $frames) {
        $path = Join-Path $Second $file.Name
        if (!$file.Length -or !(Test-Path -LiteralPath $path -PathType Leaf)) {
            Write-Warning "Missing or empty frame $($file.Name)"
        } elseif ((Get-FileHash -LiteralPath $file.FullName).Hash -ne (Get-FileHash -LiteralPath $path).Hash) {
            Write-Warning "Different frame $($file.Name)"
        } else {
            $matched++
        }
    }
    if ($matched -ne $frames.Count -or $matched -ne $others.Count) {
        throw "$matched identical frames in sets of $($frames.Count) and $($others.Count)."
    }
    "$matched identical frames."
}

function Read-Dw2Digest([string]$Folder) {
    $path = Join-Path $Folder 'digest.txt'
    $tick = 0
    foreach ($row in [IO.File]::ReadAllLines((Resolve-Path -LiteralPath $path).Path)) {
        $tick++
        if ($row -notmatch '^(\d+)\s+([0-9a-f]{8})$' -or [long]$Matches[1] -ne $tick) {
            throw "Invalid digest at tick $tick in $path"
        }
        $Matches[2]
    }
    if (!$tick) { throw "Empty digest in $path" }
}

function Compare-Dw2Ticks([string]$First, [string]$Second) {
    $left = @(Read-Dw2Digest $First)
    $right = @(Read-Dw2Digest $Second)
    $count = [Math]::Min($left.Count, $right.Count)
    # Runs end on a wall clock. Compare the common ticks, allowing isolated
    # one-tick screen changes just as digest_compare.py does.
    $isolated = 0
    $runs = 0
    $i = 0
    while ($i -lt $count) {
        if ($left[$i] -eq $right[$i]) {
            $i++
            continue
        }
        $start = $i
        do { $i++ } while ($i -lt $count -and $left[$i] -ne $right[$i])
        if ($i - $start -eq 1) {
            $isolated++
        } else {
            $runs++
            if ($runs -le 4) { Write-Warning "Ticks $($start + 1) through $i differ." }
        }
    }
    "$count common ticks out of $($left.Count) and $($right.Count), $isolated isolated differences."
    if ($runs) { throw "$runs runs of consecutive differing ticks." }
}

if ($Mode -ne 'Ticks') { Compare-Dw2Frames $A $B }
if ($Mode -ne 'Frames') { Compare-Dw2Ticks $A $B }
