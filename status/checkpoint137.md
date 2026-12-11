# Checkpoint 137

The verified totals are 3,361 of 3,704 functions (90.740%) and 797,304 of 1,183,728 code bytes (67.355%). This checkpoint retains source improvements in the remaining nonmatching functions.

The cumulative incremental check rebuilt all 227 isolated units changed since full checkpoint 114 (`a2c115e3`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `init_fade` | 130 → 121 |
| `calc_block_cnt` | 127 → 124 |
| `set_camera_player` | 42 → 26 |
| `set_vu1_part_obj` | 68 → 4 |
| `scenario_gappi_gi` | 126 → 123 |
| `pad_stagesel` | 89 → 75 |

The source recovers terrain capacity indexing, camera geometry, character and stage selection, fade packet setup, two army scenario and combat records, plane metadata, and particle packet writes. The current camera source was rechecked at score 26 and its sidecar now has one score entry.
