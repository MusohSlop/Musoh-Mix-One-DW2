# Checkpoint 121

The verified totals are 3,354 of 3,704 functions (90.551%) and 785,248 of 1,183,728 code bytes (66.337%).

`bInitPad` newly matches all 844 original bytes. Its 432-byte controller work record separates the libpad buffer, digital and analog repeat counters, and the four 32-byte controller samples. The recovered layout restores the original initialization and address calculations. All 23 relocations resolve.

The cumulative checker rebuilt all 115 isolated units changed since full checkpoint 114 (`a2c115e3`). The new claim and every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `LoadPixel` | 329 → 294 |
| `KPutsVifTrans` | 740 → 667 |
| `OptionAnimeBackElastic` | 278 → 248 |
| `IYNMake` | 774 → 653 |

The source also recovers native target histories, event command argument widths, minimap projection inputs, weather packet extents, and a stage group lookup.
