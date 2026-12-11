# Checkpoint 135

The verified totals are 3,361 of 3,704 functions (90.740%) and 797,304 of 1,183,728 code bytes (67.355%).

`_EventMoveShipUnit` newly matches all 808 original bytes. The routine takes its ship pointer after checking the slot and uses the same phase sample for the raw and normalized stores. The direct checker confirmed all seven relocations and 16 owned literal bytes.

The cumulative checker rebuilt all 214 isolated units changed since full checkpoint 114 (`a2c115e3`). The new claim and every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `_SetEvScheduler` | 1310 → 1187 |
| `GDISP_MoveEnemy` | 54 → 29 |
| `STGTL_Main` | 113 → 54 |
| `ScissorTriangle__2CSPUiUiPQ22CS13SNodeArraySet` | 199 → 175 |

The source also recovers the native enemy gauge lookup, stage-title setup, actor motion dispatcher, terrain placement interface, draw packet and shader edge records.
