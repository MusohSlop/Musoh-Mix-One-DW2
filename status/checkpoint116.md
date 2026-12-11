# Checkpoint 116

The verified totals are 3,353 of 3,704 functions (90.524%) and 784,404 of 1,183,728 code bytes (66.266%). This checkpoint retains source improvements in the remaining nonmatching functions.

The cumulative incremental check rebuilt all 52 isolated units changed since full checkpoint 114 (`a2c115e3`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `SetWeaponLocus` | 145 → 53 |
| `army_leader_dead_check_and_mes` | 104 → 41 |
| `SMES_StartMess` | 210 → 196 |
| `CRYSTAL_MakeCubePacket` | 579 → 574 |
| `OnHandleVSync__Fi` | 4 → 2 |
| `Init__8CScene02RC13_SOpeningInfo` | 110 → 13 |
| `Init__8CScene03RC13_SOpeningInfo` | 101 → 18 |
| `Update__8CScene03` | 108 → 64 |
| `Init__8CScene04RC13_SOpeningInfo` | 117 → 22 |
| `RenderTriangle3__2CSPUiPQ210CModelData9SPrimData` | 769 → 751 |
| `Create__8CTexturePUI80b` | 101 → 57 |

Separately verified source-only repairs recover native layouts and call signatures for Kanji font DMA, stage and briefing packets, event name offsets, and weather and crystal callbacks. These edits preserve the existing comparison result for the affected units.
