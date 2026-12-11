# Checkpoint 124

The verified totals are 3,355 of 3,704 functions (90.578%) and 785,920 of 1,183,728 code bytes (66.394%).

`CheckPadData` newly matches all 672 original bytes. The verified 432-byte controller work record and a scoped unsigned neutral stick value reproduce the original output-clearing setup. The same source layout brings PadFlush to the original 500-byte size and lowers its mismatch score to 11.

The cumulative checker rebuilt all 132 isolated units changed since full checkpoint 114 (`a2c115e3`). The new claim and every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `LoadClut0` | 332 → 297 |
| `PadFlush` | 46 → 11 |
| `scenario_gappi_go` | 71 → 26 |
| `OptionAnimeCommandTSMove` | 107 → 97 |

The source also recovers stage-title packet records, a native battle group definition, and Gappi message-data lifetimes.
