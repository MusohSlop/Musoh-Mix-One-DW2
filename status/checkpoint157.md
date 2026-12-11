# Checkpoint 157

The verified totals are 3,372 of 3,704 functions (91.037%) and 803,244 of 1,183,728 code bytes (67.857%).

| Routine | Mismatch score | Verified change |
| --- | --- | --- |
| `InitFeedBack` | 75 → 71 | Signed display record end comparison |
| `OpenGobjectFile` | 334 → 297 | Closer code under the preserved 991111-01 frontend |
| `CheckInFobj` | 29 → 28 | Separate coordinate guards and the full 204-byte extent |
| `CalcMcSize` | 93 → 91 | Closer branch layout under the preserved 991111a assembler |

The cumulative verifier checked all 15 units changed since the full checkpoint 152 baseline with zero invalid checks, exact regressions or unexpected matches.
