# Checkpoint 127

The verified totals are 3,357 of 3,704 functions (90.632%) and 795,072 of 1,183,728 code bytes (67.167%).

`scenario_gojougen_shoku` newly matches all 4328 original bytes. The reconstruction recovers the original army scans, map-14 flag transition and flag-11 timer order. The direct checker confirmed all 150 relocations and 48 owned literal bytes.

The cumulative checker rebuilt all 150 isolated units changed since full checkpoint 114 (`a2c115e3`). The new claim and every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `load_tim_clut_to_adr` | 87 → 71 |
| `SetLine` | 96 → 76 |
| `KPutsClearL2L` | 68 → 51 |
| `KPutsStandard` | 27 → 25 |
| `KPutsStrLen` | 53 → 25 |
| `scenario_gappi_go` | 26 → 10 |
| `_EventMeteorAnim` | 79 → 58 |
| `_EventSetMeteor` | 135 → 123 |
| `stgclear2_set_go_param` | 127 → 66 |

The source also recovers native face animation, replay, minimap and option records. Remaining nonmatching work includes Gappi morale-message addressing, meteor projection, kanji fades, texture decoding and the line collision loop.
