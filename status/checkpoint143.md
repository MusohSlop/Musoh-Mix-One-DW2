# Checkpoint 143

The verified totals are 3,366 of 3,704 functions (90.875%) and 799,556 of 1,183,728 code bytes (67.546%).

`FixTexture__15CTextureManageri` newly matches all 216 original code bytes with one resolved relocation. The original VRAM range update converts signed image quadwords to bytes and then to GS blocks. The source also restores the native image header and adjacent VRAM range arrays.

The cumulative incremental check rebuilt all 88 isolated units changed since full checkpoint 138 (`0e2db6a9`). Every previously verified exact claim in those units passed. No invalid checks, exact regressions, or unexpected matches were reported.

| Function | Mismatch score |
| --- | --- |
| `STGTL_Main` | 54 → 47 |

The source also recovers the stage-title sprite and reset input, the two option message banks, the cinema-scope draw transfer length, and the moving-object and attack data for fallen-object collisions.
