# Checkpoint 129

The verified totals are 3,357 of 3,704 functions (90.632%) and 795,072 of 1,183,728 code bytes (67.167%). This checkpoint retains source improvements in the remaining nonmatching functions.

The cumulative incremental check rebuilt all 165 isolated units changed since full checkpoint 114 (`a2c115e3`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `LoadClut0ToAdr` | 389 → 380 |
| `LoadTim2ImgToAdr` | 94 → 81 |
| `get_rand_army` | 42 → 17 |
| `KMakeSp` | 639 → 612 |
| `KPutsMain` | 271 → 185 |
| `player_isolation_check_and_mes` | 186 → 81 |
| `OCommandMsgSetPosMcps2` | 91 → 65 |
| `stgclear0_init` | 273 → 199 |

The source recovers the original player-isolation queue access, random army addressing, kanji occupancy and sprite formats, option message guards and TIM width handling. The stage-clear initializer now uses the original replay label through a measured per-unit literal binding, which passed the owned-data comparison.
