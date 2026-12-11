# Checkpoint 132

The verified totals are 3,360 of 3,704 functions (90.713%) and 796,496 of 1,183,728 code bytes (67.287%).

`stage_eff_light_anim` newly matches all 444 original bytes. The source reproduces the original phase calculation. The verified branch-swapping assembler places the positive clamp load in its original delay slot. The direct checker confirmed all 18 relocations and two 16-byte owned tables.

The cumulative checker rebuilt all 189 isolated units changed since full checkpoint 114 (`a2c115e3`). The new claim and every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `battle_algo` | 153 → 130 |
| `OptionAnimeBackElastic` | 248 → 234 |
| `OptionCsr23Put` | 283 → 281 |
| `set_menu_VS` | 306 → 233 |
| `AddChunk__13CBaseModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager` | 65 → 59 |
| `AddChunk__14CLightModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager` | 54 → 48 |
| `AddChunk__9CModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager` | 61 → 55 |

The source also recovers native GS and selector records, DMA world matrix addresses, briefing packets, battle morale lookups, collider file headers, fire packet fields and cursor list writes.
