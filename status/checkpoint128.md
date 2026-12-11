# Checkpoint 128

The verified totals are 3,357 of 3,704 functions (90.632%) and 795,072 of 1,183,728 code bytes (67.167%). This checkpoint retains source improvements in the remaining nonmatching functions.

The cumulative incremental check rebuilt all 157 isolated units changed since full checkpoint 114 (`a2c115e3`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `LoadPixel` | 294 → 272 |
| `LoadPixelToAdr` | 111 → 110 |
| `LoadTim2Clt` | 75 → 54 |
| `check_can_action` | 50 → 35 |
| `CheckInCobj` | 33 → 22 |
| `KPutsLoop` | 104 → 98 |
| `KPutsSeatSub` | 139 → 128 |
| `OptionOpEdExtKaoFade` | 114 → 107 |
| `stgclear3_init` | 358 → 314 |

The source follows the original battle toughness read, containment probe vector, stage-clear rank rectangles, TIM texture transfer arithmetic, and kanji loop handle return. It also recovers native option and replay records and keeps army appearance addresses within the roster object.
