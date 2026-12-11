# Checkpoint 156

The verified totals are 3,372 of 3,704 functions (91.037%) and 803,244 of 1,183,728 code bytes (67.857%).

`CheckDispUnit` matches all 840 original code bytes with 20 resolved relocations. Computing the byte offset before reading the display buffer and keeping the detached frame separate reproduce the original register use.

`LoadClut0` improved from mismatch score 248 to 207. The signed doubleword intermediate recovers eight code bytes in the palette transfer path. All 16 relocations resolve.

The cumulative verifier checked all 12 units changed since the full checkpoint 152 baseline with zero invalid checks, exact regressions or unexpected matches.
