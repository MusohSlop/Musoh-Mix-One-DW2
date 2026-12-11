# Checkpoint 146

The verified totals are 3,368 of 3,704 functions (90.929%) and 801,188 of 1,183,728 code bytes (67.683%).

This checkpoint records verified source recoveries in units that are still nonmatching.

The cumulative incremental check rebuilt all 111 isolated units changed since full checkpoint 138 (`0e2db6a9`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `get_shortest_root` | 248 → 246 |
| `anim_move_vertex_main` | 145 → 140 |
| `KPutsR2L` | 28 → 27 |
| `KCNT_DrawCount` | 694 → 645 |
| `CRYSTAL_MakeCubePacket` | 574 → 361 |

The recovered source includes native waypoint and packed field coordinates, field-object and cylinder collision records, KO and combo display packets, stage vertex and sprite transfers, and the original crystal texture copy setup.
