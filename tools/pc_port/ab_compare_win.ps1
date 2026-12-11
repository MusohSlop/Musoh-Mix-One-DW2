# ab_compare_win.ps1 A B: two runs of tick_ab_win.ps1 (their ab\TAG folders) compared without Python: the frames
# taken at the same tick byte for byte, and the tick digests line by line (the places where they differ, one-tick
# shifts at screen changes counted apart, as tools/pc_port/digest_compare.py does). For the pixels of a frame that
# differs, copy both to the guest and use shot_compare.py.
param([Parameter(Mandatory = $true)][string]$A, [Parameter(Mandatory = $true)][string]$B)
$same = 0; $diff = @()
foreach ($fa in Get-ChildItem $A -Filter '*.ppm' | Sort-Object { [int]($_.BaseName -replace '\D', '') }) {
    $fb = Join-Path $B $fa.Name
    if (-not (Test-Path $fb)) { $diff += "$($fa.Name): missing in B"; continue }
    if ((Get-FileHash $fa.FullName).Hash -eq (Get-FileHash $fb).Hash) { $same++ } else { $diff += "$($fa.Name): differs" }
}
$diff | Select-Object -First 8
"$same of $($same + $diff.Count) frames identical"
$da = @(Get-Content (Join-Path $A 'digest.txt')); $db = @(Get-Content (Join-Path $B 'digest.txt'))
$n = [Math]::Min($da.Count, $db.Count)
$bad = @(); for ($i = 0; $i -lt $n; $i++) { if ($da[$i] -ne $db[$i]) { $bad += $i } }
$runs = @(); $start = -1; $prev = -2
foreach ($i in $bad) { if ($i -ne $prev + 1) { if ($start -ge 0) { $runs += ,@($start, $prev) }; $start = $i }; $prev = $i }
if ($start -ge 0) { $runs += ,@($start, $prev) }
$long = @($runs | Where-Object { $_[1] - $_[0] -ge 1 })
"ticks: $($da.Count) and $($db.Count), compared $n; differing ticks $($bad.Count) in $($runs.Count) places"
foreach ($r in $long | Select-Object -First 4) { "  ticks $($r[0] + 1) to $($r[1] + 1) differ" }
if ($long.Count -eq 0) { 'PASS: the same simulation (lone one-tick shifts at screen changes only)' } else { 'FAIL: the simulation differs' }
