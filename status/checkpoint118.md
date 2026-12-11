# Checkpoint 118

The verified totals are 3,353 of 3,704 functions (90.524%) and 784,404 of 1,183,728 code bytes (66.266%). This checkpoint retains source improvements in the remaining nonmatching functions.

The cumulative incremental check rebuilt all 75 isolated units changed since full checkpoint 114 (`a2c115e3`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `SetULine` | 184 → 183 |
| `KPutsSeatSub` | 162 → 139 |
| `InpYNPutAnimeShinpuku` | 211 → 176 |
| `_EventMeteorAnim` | 91 → 79 |
| `g_EventInitCinemaScope` | 170 → 54 |
| `g_EventSetCinemaScope` | 174 → 126 |
| `CreateFlagData__10CClothDataiiffib` | 683 → 652 |

Source corrections recover the native line-loader pointer types, target histories, and obstacle group arguments. Canonical checks preserve the previous mismatch scores for these units.
