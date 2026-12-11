# Checkpoint 133

The verified totals are 3,360 of 3,704 functions (90.713%) and 796,496 of 1,183,728 code bytes (67.287%). This checkpoint retains source improvements in the remaining nonmatching functions.

The cumulative incremental check rebuilt all 202 isolated units changed since full checkpoint 114 (`a2c115e3`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `set_player_num` | 55 → 22 |
| `set_to_unit_group` | 1254 → 912 |
| `OBackMake` | 1990 → 1844 |
| `set_motion_evrob_obj` | 65 → 26 |
| `KCNT_DrawCount` | 721 → 694 |
| `GDISP_DrawPlayer` | 299 → 298 |
| `AddStripSpr__9CEffect2DPUiUi` | 285 → 143 |

The source recovers the original unit-group deployment argument and field widths, strip-sprite cursor, saved control and selection layouts, cinematic packet fields, gauge sprite records and event actor motion setup.
