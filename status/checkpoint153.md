# Checkpoint 153

The verified totals are 3,371 of 3,704 functions (91.010%) and 802,404 of 1,183,728 code bytes (67.786%).

| Routine | Mismatch score | Recovered behavior |
| --- | --- | --- |
| `LoadTim2Clt` | 15 → 2 | Signed CLUT transfer width before the SDK halfword conversion |
| `CheckInCobj` | 22 → 10 | Separate coordinate inputs for the lower and upper bounds checks |

The cumulative verifier rebuilt and checked both changed units against the full checkpoint 152 baseline. It recorded zero invalid checks, exact regressions or unexpected matches.
