# Checkpoint 140

The verified totals are 3,364 of 3,704 functions (90.821%) and 798,860 of 1,183,728 code bytes (67.487%).

`set_player_num` newly matches all 932 original code bytes with 34 resolved relocations. The group definition copy captures the fourth source word before restoring the destination unit count. The original fallback slots and side-bank transfers are preserved.

The cumulative incremental check rebuilt all 55 isolated units changed since full checkpoint 138 (`0e2db6a9`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `LoadClut0` | 297 → 264 |

The source also recovers native CLUT tiles and transfer fields, controller snapshots, stage-clear and replay records, fire projection coordinates, and menu title and glyph records.
