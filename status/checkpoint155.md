# Checkpoint 155

The verified totals are 3,371 of 3,704 functions (91.010%) and 802,404 of 1,183,728 code bytes (67.786%).

Rechecking per-unit compiler settings recovered closer machine code for nine routines.

| Routine | Mismatch score |
| --- | --- |
| `InitFeedBack` | 87 → 75 |
| `SetGraphicMode` | 209 → 192 |
| `LoadClut0` | 264 → 248 |
| `CheckInvolve` | 172 → 145 |
| `calc_unit_matrix` | 466 → 455 |
| `CheckDispUnit` | 60 → 26 |
| `CollisionDetectLine` | 244 → 241 |
| `CEffect3D::AddPlanePacket` | 81 → 78 |
| `CLightModelObj::InitEnvelope` | 64 → 60 |

The cumulative verifier checked all 12 units changed since the full checkpoint 152 baseline with zero invalid checks, exact regressions or unexpected matches.
