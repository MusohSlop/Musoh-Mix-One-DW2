# Checkpoint 126

The verified totals are 3,356 of 3,704 functions (90.605%) and 790,744 of 1,183,728 code bytes (66.801%). This checkpoint retains source improvements in the remaining nonmatching functions.

The cumulative incremental check rebuilt all 140 isolated units changed since full checkpoint 114 (`a2c115e3`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `init_texture_buffer` | 273 → 248 |
| `scenario_gojougen_shoku` | 527 → 27 |
| `set_complement_rot` | 135 → 119 |

The Gojougen scenario now follows the original map-14 flag-9 transition, fixed army scan and retreat guards. Its 4328 code bytes still have a mismatch in the flag-11 timer and message setup. All 150 relocations resolved and all 48 owned literal bytes matched in the direct check.

The source also recovers the texture buffer bank bounds, replay rotation cursors, sprite and kanji packet fields, and the coordinate row used to draw the names.
