# Checkpoint 114

3,347/3,704 functions (90.362%) and 778,716/1,183,728 function bytes (65.785%) are byte-identical. Three newly exact functions add 2,904 code bytes since checkpoint 113.

- `get_jh_id` (352 B, C) shares the original scan entry between the initialization and continuation paths.
- `_getAllRefs` (1,640 B, C) evaluates the picture selector after writing the reference pointers. All 94 owned read-only data bytes match.
- `SearchPoly2` (912 B, reviewed macros) matches its original second plane guard and branch delay slot. The VU helper exposes both 16-byte reads through alias-safe inputs.

All 2,658 units were freshly rebuilt from source at `2ca04be0` in 1171.4 seconds. Zero failed builds, failed claims, unexpected matches, or loss of previously exact functions. This full checkpoint supplies the baseline for subsequent incremental checks.

`Bri_init` improved from 3624 to 3410 using native packet header fields and selection cursors. The candidate is 7,496 B versus 7,480 B and its stack frame is larger. Its switch table still mismatches. `set_menu_VS` improved from 373 to 306 through the typed selected-general lookup. The other retained native layout changes preserved their prior scores.

The section-range regression fixture now reads set_sh_moji’s current named-section bindings. Its 32 checks pass, and the game unit and reference input are unchanged.

Later changes on codex/115-integration remain outside these totals until the next verification.
