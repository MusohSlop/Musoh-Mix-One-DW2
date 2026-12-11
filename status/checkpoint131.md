# Checkpoint 131

The verified totals are 3,359 of 3,704 functions (90.686%) and 796,052 of 1,183,728 code bytes (67.250%).

`OnHandleVSync__Fi` newly matches all 412 original bytes. The handler reads the active draw buffer before updating the fade colors and retains the original GS register sampling. The direct checker confirmed all 27 relocations.

The cumulative checker rebuilt all 182 isolated units changed since full checkpoint 114 (`a2c115e3`). The new claim and every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `SetLightWithLocal` | 20 → 18 |
| `stage_eff_light_anim` | 24 → 8 |
| `Ls5MakeRGB` | 341 → 285 |
| `DrawFogSheet` | 36 → 29 |

The source also recovers the native stage-light phase step and snapshot, motion-effect vectors, line palette records, and the memory-card checksum input.
