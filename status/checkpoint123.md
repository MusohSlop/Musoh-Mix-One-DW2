# Checkpoint 123

The verified totals are 3,354 of 3,704 functions (90.551%) and 785,248 of 1,183,728 code bytes (66.337%). This checkpoint retains source improvements in the remaining nonmatching functions.

The cumulative incremental check rebuilt all 126 isolated units changed since full checkpoint 114 (`a2c115e3`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `get_height2` | 72 → 59 |
| `set_vu1_part_data` | 144 → 93 |
| `scenario_kanto_enemy` | 129 → 97 |
| `DMES_InitFont` | 169 → 110 |

The source also recovers native model-motion and stage reference types, the display clip arguments, and directly indexes the original Kanto ally records.
