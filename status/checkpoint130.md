# Checkpoint 130

The verified totals are 3,358 of 3,704 functions (90.659%) and 795,640 of 1,183,728 code bytes (67.215%).

`_InitThunder` newly matches all 568 original bytes. The reconstruction restores the original near and far distance ranges and azimuth sample order. The direct checker confirmed all 15 relocations and 32 owned literal bytes.

The cumulative checker rebuilt all 174 isolated units changed since full checkpoint 114 (`a2c115e3`). The new claim and every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `CollisionDetectLine` | 247 → 244 |
| `army_data_calc` | 90 → 64 |
| `load_start_player_data` | 295 → 217 |
| `KPutsVifTrans` | 667 → 627 |
| `OCommandMsgOnOff` | 179 → 165 |
| `OptionAnimeCommandMove` | 152 → 121 |
| `still_load` | 24 → 16 |
| `_SetAllStgEfctObjPos` | 73 → 56 |
| `_SetDispPosAll` | 90 → 61 |
| `AddTextureFromDIB__15CTextureManagerPCc` | 763 → 758 |

The source also recovers native weather draw packets, saved player clock carry, ending sector lookups, collision ray records, option message dispatch, kanji transfers, DIB color channels and the army snapshot stride.
