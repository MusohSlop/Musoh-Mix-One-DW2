# Checkpoint 119

The verified totals are 3,353 of 3,704 functions (90.524%) and 784,404 of 1,183,728 code bytes (66.266%). This checkpoint retains source improvements in the remaining nonmatching functions.

The cumulative incremental check rebuilt all 85 isolated units changed since full checkpoint 114 (`a2c115e3`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `draw_model_vu1` | 226 → 222 |
| `set_stage_light` | 79 → 48 |
| `still_gtmake` | 193 → 165 |
| `set_leader_name` | 92 → 81 |
| `AddTextureFromDIB__15CTextureManagerPCc` | 777 → 763 |
| `WriteFrameBuffer__8CTexturePUiisss` | 213 → 206 |

Source corrections recover native horse inputs, display poses, selection motion records, and the Gobject clipping layout. Canonical checks preserved the previous mismatch scores for those units.
