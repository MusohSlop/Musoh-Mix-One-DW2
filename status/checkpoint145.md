# Checkpoint 145

The verified totals are 3,368 of 3,704 functions (90.929%) and 801,188 of 1,183,728 code bytes (67.683%).

`KPutsSPControlLeftFade` newly matches all 528 original code bytes with all nine relocations resolved. The mode-14 packet uses the original U and X positions for the right edge. Separate elapsed-time and duration values preserve the right-edge interpolation and clamp.

The cumulative incremental check rebuilt all 98 isolated units changed since full checkpoint 138 (`0e2db6a9`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `check_near_group_detour` | 191 → 161 |
| `set_camera_player` | 26 → 24 |
| `SMES_StartMess` | 196 → 178 |

The source also recovers the detour wall-bit choice, fixed event-name offsets, battle message priority and animation records, and the packed GS sprite fields.
