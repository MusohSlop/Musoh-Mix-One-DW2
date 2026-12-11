# Checkpoint 120

The verified totals are 3,353 of 3,704 functions (90.524%) and 784,404 of 1,183,728 code bytes (66.266%). This checkpoint retains source improvements in the remaining nonmatching functions.

The cumulative incremental check rebuilt all 102 isolated units changed since full checkpoint 114 (`a2c115e3`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `LoadPixelToAdr` | 155 → 111 |
| `LoadTim2ImgToAdr` | 95 → 94 |
| `close_io_field` | 165 → 158 |
| `get_rand_army` | 53 → 42 |
| `init_army_data` | 22 → 18 |
| `scenario_iryou_shoku` | 41 → 29 |
| `set_stagesel` | 172 → 166 |

Verified source corrections recover native texture headers, menu and particle packet layouts, and the argument types used by exact callees. The main verify pass preserved the existing exact count.
