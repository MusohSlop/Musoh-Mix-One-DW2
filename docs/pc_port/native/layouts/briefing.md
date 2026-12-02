# The briefing screen (`brbuf`)

Native plan Step 2 (its 3D map: done, [../stage_format.md](../stage_format.md)), Step 4 (its 2D: packet reader)
and Step 6. Unit `060_briefing` (`Bri_init`, `Bri_main`, `Bri_set`, `Bri_draw`, `moving_cut_disposal`,
`g_make_mode_moji_vifgt`, `g_draw_mode_moji_vifgt`, `g_init_briefing_back`, `g_set_DefMenuEnv` (legacy E139),
`sel_lr_init`, the `set_*_moji` text builders), header `include/060_briefing.h`. Stage side: `set_stage_draw_env`,
`draw_briefing_stage`, `draw_briefing_object`, `set_draw_ministage_env` ([stage_env.md](stage_env.md)).

What the player sees: before a battle, the 3D map of the field turning slowly with the generals and bases as
markers, the menu on the left (mode names), the stat bars of the chosen officer, frames and lines around the
event pictures, the help line at the bottom, a background gradient, "NOW LOADING" with a blinking backdrop.

## `brbuf` (one heap block; one layout, seen through several partial C views)

Every unit declares its own `BriefingBuf` with padding up to the fields it uses (`Bri_set.c`, `Bri_draw.c`,
`moving_cut_disposal.c`, `include/060_briefing.h`). Joined, with the region shifts (`BRI_BASE` = 0 in JP/US/EU and
0x900 in FR/DE: longer help-line and mode-name packets; `BRI_SHIFT` = 0 in JP, 0xa0 in US/EU: three event frames
instead of four; `BRI_MID`, `BRI_TAIL`: the text buffers' lengths), the packet area is:

| Offset (JP; add the shifts) | Size per frame (x 2 frames) | Content | Built by | Intent |
| --- | --- | --- | --- | --- |
| 0x0000 | `BRI_MODE_SIZE` = glyphs x 0x90 | the mode names' glyph packets (`BriGlyph`, 9 qw each: VIF qw, GIF tag, TEX0, PRIM, 4 vertices) | `g_make_mode_moji_vifgt` | "the menu words, letter by letter" |
| 0x1440 (`BRI_LOOP_OFS`) | `BRI_LOOP_SIZE` = 11/19/17 x 0x90 | the help line's glyph packets | `set_BriLoopMoji` | "the help line at the bottom" (also "NOW LOADING" while loading) |
| 0x20a0 + `BRI_BASE` | 0x90 (9 qw) | the menu environment: `g_set_DefMenuEnv` (TEST 0x5000f, TEX1 1, ALPHA/PABE/TEXA/FBA by `SetAlphaEnv(.., 2, ..)`: normal blend, CLAMP 0) | `Bri_init` | "2D state for the menu: blended, nearest filtering" |
| 0x21c0 + `BRI_BASE` | 0xd10 (JP) / 0xcc0 (US/EU): `BriPacket` | VIF qw; GIF tag; `spr[14]` (`BriSprt`/`BriInitSprt`, 0x40: GIF tag, RGBA, UV, XYZ2, UV, XYZ2) the menu frame and stat sprites; tag + `bar[18]` the stat bars (sprites 6-11: width = value x 21 / max x 6); tag + `gour[9]` Gouraud quads (black frames, the selection highlight 0x606060 to 0x200000); tag + `sel[2]` the left/right selection arrows (`sel_lr_init`); tag + `jr[BRI_EVENTS]` the event frames | `Bri_init`, `Bri_set`, `Bri_main` | "the menu panel" (`BRI_PACKET_QWC` = 209 / 204) |
| 0x3be0 - `BRI_SHIFT` + `BRI_BASE` | 0x70 | the background: VIF/GIF header (0x20) then a `BriGour` (prim, 4 x (RGBA, XYZ2)) at +0x20 | `g_init_briefing_back`; `Bri_main` (loading) writes the four RGBA words at +0x28, +0x38, +0x48, +0x58 of the frame's block (as `BRI_FIELD(p, s64*, 8/0x18/0x28/0x38)` from +0x20) with brightness `g_get_blink(...) + 0x10` | "a full-screen gradient, its corners blinking while loading" |
| 0x3cc0 - `BRI_SHIFT` + `BRI_BASE` | 0x100: `BriLine[2]` (0x80 each: VIF qw (FLUSH, DIRECT 7), GIF tag, PRIM 0x30a (LINESTRIP, Gouraud, context 2, not blended), 5 vertices) | the frames around the two event pictures, closed outlines | `Bri_init` / `Bri_set` | "a rectangle outline" |
| 0x4050 | 0x40, 0x40, 0x60 | `stage_draw`, `stage_model`, `stage_env`: the briefing map's stage packets | `g_init_briefing_stage` | the 3D map (native) |
| 0x4130 | | `object[81]`, `orientation[54]` (matrices of the markers), then the state (see the header: `alpha[54]`, `time`, `state[54]`, `kind[54]`, camera, menu, text, stats...) | | |

## Order (`Bri_draw`)

`set_stage_draw_env(packet, 0)`; `g_draw_briefing_back(packet, back[frame])`; `draw_briefing_stage` (the map);
`set_draw_ministage_env(packet, 1)`; each of the 54 markers in state 1-3 (`draw_briefing_object` with its alpha:
fixed, at most 64, or blinking 24..128 by `time`); then the menu environment (0x20a0, 9 qw), the two event-frame
outlines (0x3cc0, 8 qw each), the menu panel (0x21c0, `BRI_PACKET_QWC`), the mode-name glyphs (9 qw each). The
help line and the text (`KPutsVifTrans`) and the fade follow from `Bri_main`.

## Packets patched after they are queued

None found: every write goes to the frame's own copy (`SPR_FRAME * size`), including `Bri_main`'s loading blink
and the US build's one-frame blanking of sprites 0-2 and `gour[3]`/`[4]` (pad 0x400 with no stage text: `Bri_main`
writes `BRI_US_PACKET`, the frame's copy).

## Step 6

The packet area (0 .. 0x4130) becomes per-frame draws from the state that follows it; the state's offsets (the
header's `BriefingBuf`) stay as they are, since the code addresses them by name already. The region shifts exist
only because the packet area's size differs between releases: once the packets are gone, one layout serves all.

## Checked

- The joined map: `Bri_init` writes each block at exactly these offsets (`g_set_DefMenuEnv(+0x20a0 + j*0x90)`,
  `g_make_mode_moji_vifgt(+j*BRI_MODE_SIZE)`, `BriPacket` at `+0x21c0 + j*sizeof`, `BriLine` at `+0x3cc0`,
  `g_init_briefing_back(+0x3be0 + j*0x70)`), and `Bri_draw` references the same; `Bri_set`'s view puts `back` at
  0x3c00 (= 0x3be0 + 0x20, past the header) consistent with `Bri_main`'s `+0x3c00` blink writes at +8, +0x18, +0x28,
  +0x38 (the four RGBA words of a `BriGour`: prim at 0, vertex i's RGBA at 8 + 16 i).
- PRIM 0x30a decoded with the GS manual: type 2 (LINESTRIP), IIP (Gouraud), FST (UV), CTXT 2, no blend.
