# Checkpoint 154

The verified totals are 3,371 of 3,704 functions (91.010%) and 802,404 of 1,183,728 code bytes (67.786%).

- `InitFeedBack` improved from mismatch score 153 to 87. The two bank rows and framebuffer page offsets advance independently. The page addition preserves the low nine bits used by the GS field.
- `GetRootTrans` improved from 16 to 13. The per-unit compiler setting preserves the original prior-key reload, with one extra register copy remaining.

The cumulative verifier checked all four units changed since the full checkpoint 152 baseline. It recorded zero invalid checks, exact regressions or unexpected matches.
