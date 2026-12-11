# Checkpoint 147 — PC handoff

The verified totals are 3,369 of 3,704 functions (90.956%) and 802,144 of 1,183,728 code bytes (67.764%).

`InitSnd` matches all 956 original code bytes with 62 resolved relocations. The original menu sound-file records have read-only sector and size fields. The function preserves the menu bank size and address loading order.

The cumulative check rebuilt all 125 affected isolated units since full checkpoint 138 (`0e2db6a9`). Every prior exact claim in those units passed. The report records zero invalid checks, regressions, or unexpected matches.

| Function | Mismatch score |
| --- | --- |
| `LoadPixel` | 203 → 202 |
| `PadFlush` | 11 → 2 |
| `StartActuator` | 41 → 27 |
| `calc_block_cnt` | 124 → 89 |
| `get_target_unit` | 189 → 180 |
| `set_to_unit_group` | 912 → 767 |
| `set_j_bu` | 114 → 74 |
| `set_menu_VS` | 233 → 228 |
| `__14CEulerClothObjRC10CClothDataPC13CBaseModelObjRC15SEulerClothDefs` | 29 → 6 |

Use [the PC handoff guide](../docs/LOCAL_HANDOFF.md) for restoration and local verification. Continue matching and recording checkpoints in the local checkout.
