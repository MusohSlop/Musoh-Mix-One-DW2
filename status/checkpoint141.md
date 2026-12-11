# Checkpoint 141

The verified totals are 3,364 of 3,704 functions (90.821%) and 798,860 of 1,183,728 code bytes (67.487%).

This checkpoint records verified source recoveries in units that are still nonmatching.

The cumulative incremental check rebuilt all 76 isolated units changed since full checkpoint 138 (`0e2db6a9`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `LoadPixel` | 272 → 203 |
| `LoadTim2ImgToAdr` | 46 → 16 |
| `init_comalgo` | 186 → 176 |
| `SetLine` | 76 → 46 |
| `SetULine` | 183 → 155 |
| `scenario_kanto_enemy` | 97 → 94 |
| `set_complement_rot` | 119 → 61 |
| `stgclear0_init` | 199 → 117 |
| `stgclear3_init` | 314 → 294 |
| `InitEnvelope__14CLightModelObj` | 79 → 64 |

The recovered source includes the original Kanto enemy leader-completion branch, line geometry records, TIM texture uploads, replay facing and ranking fields, and the original ending and motion scenarios.
