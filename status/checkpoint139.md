# Checkpoint 139

The verified totals are 3,363 of 3,704 functions (90.794%) and 797,928 of 1,183,728 code bytes (67.408%).

`get_rand_army` newly matches all 424 original code bytes with nine resolved relocations. Both eligibility passes preserve the native leader address calculation and the original returns the selected eligible ordinal.

The cumulative incremental check rebuilt all 45 isolated units changed since full checkpoint 138 (`0e2db6a9`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `InitFeedBack` | 278 → 153 |
| `LoadClut0ToAdr` | 380 → 379 |
| `LoadPixelToAdr` | 110 → 54 |
| `LoadTim2Clt` | 54 → 15 |
| `LoadTim2ImgToAdr` | 81 → 46 |
| `get_locus_id` | 54 → 53 |
| `move_comalgo` | 383 → 362 |
| `load_start_player_data` | 217 → 269 |
| `KPutsLoop` | 98 → 88 |
| `KPutsMain` | 185 → 116 |
| `KPutsStrLen` | 25 → 12 |
| `scenario_koroukan_allies` | 170 → 149 |
| `OptionGcXYGet` | 70 → 68 |
| `_EventMeteorAnim` | 58 → 30 |
| `_SetAllStgEfctObjPos` | 56 → 51 |

The source recovers native TIM2 and GS transfers, group and enemy records, camera sampling, weather and meteor updates, card directory checks, and the original glyph paths. The CLUT upload now matches all 236 bytes of its owned jump table. The save loader covers the original 28 character records and its mismatch score rises with that bounds correction.
