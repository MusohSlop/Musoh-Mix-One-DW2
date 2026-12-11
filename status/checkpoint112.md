# Checkpoint 112

3,343/3,704 functions (90.254%) and 775,584/1,183,728 function bytes (65.520%) are byte-identical. Four new matches add 1,848 code bytes since checkpoint 111.

- `CalcLineMinMax` (276 B, C) follows the exact sibling's min/max access order with separate cursors.
- `calc_army_morale_for_dead_unit` (212 B, C) uses a pointer to the indexed record in the established army layout.
- `g_EventRunArc` (392 B, reviewed macros) uses a single assignment for the parent-dependent speed. Both owned literals also match.
- `AddChunkFixObj` (968 B, C++) const-qualifies its read-only count parameter. The compiler can move the existing stack reload ahead of unrelated packet stores. The call ABI stays the same.

`Bri_init` improved from 3747 to 3624 by using allocation-relative model fields and computing the fallback height before the loop. The 28 B literal block still matches. The 24 B switch table and function still mismatch. `SetGraphicMode` improved from 234 to 209 after recovering the SDK ZBUF field and width. The scenario-field, sprite alpha, and isolated SDK prototype repairs preserved existing scores.

The incremental verifier freshly rebuilt all 30 wave units changed since full checkpoint 108 (`968a3b13`). Four returned MATCH. No invalid checks, exact regressions, or unexpected matches. Unchanged units retain full checkpoint 108 verification. Reproduce with `python tools/check_changed.py --base 968a3b13 --out EMPTY_SCRATCH_DIR`. The report is in `status/checkpoint112_incremental.json`.

The archive keeps the current worker branches. Further verified partial improvements on those branches remain outside the checkpoint totals until integration.
