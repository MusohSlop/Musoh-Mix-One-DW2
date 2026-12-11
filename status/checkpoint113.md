# Checkpoint 113

3,344/3,704 functions (90.281%) and 775,812/1,183,728 function bytes (65.540%) are byte-identical. `check_start_battle` is newly exact at 228 B with seven grounded relocations. The original direct call passes its third argument through to `check_around_field`. Forwarding that argument restores the original caller prologue.

Retained partial improvements, with scores before and after:

| Function | Score |
|---|---:|
| GetRootTrans | 19 → 16 |
| _EventMoveShipUnit | 54 → 17 |
| _EventCatapultExec | 65 → 38 |
| g_SelLR_init | 73 → 58 |
| g_kPutNum | 117 → 51 |
| sceSifRebootIop | 29 → 5 |
| kpmViBufAddDMA | 54 → 44 |
| CBaseModelObj::Update | 3 → 2 |

The shared coordinate type and the actual terrain-object output in `set_draw_model` were code-neutral. `OpenCobjectFile` remains at score 4: read-only snapshots and a typed record view did not improve the number spill and subtype load order.

The incremental verifier freshly rebuilt all 40 units changed since the last full checkpoint (108, commit `968a3b13`). Five returned MATCH, including the four already counted in checkpoint 112. No invalid checks, exact regressions, or unexpected matches. See `status/checkpoint113_incremental.json`. Unchanged units retain the full checkpoint 108 rebuild result.

Later work on the saved worker branches remains outside these totals until integration and verification.
