# The feedback blur (stage intro, opening scene 06)

Native plan Step 5.2, first row of the table. Units `003_system` (`InitFeedBack`, `SetFeedBack`, `StopFeedBack`),
`077_stgtitle` (`STGTL_Main`), `164_effctlow` (`g_InitPCRTC`, `g_FeedBackPCRTC`; `g_SetBlurPCRTC` is legacy F216),
`120_Scene06` (`CScene06::Init`, `Finish` = legacy A46), `135_OpeningManager` (`InitOpening`, `RunOpening`).
Structures: [../layouts/frame_display.md](../layouts/frame_display.md) (`gDBuff`, `Config`),
[../layouts/opening.md](../layouts/opening.md) (`g_gsDBuff`).

## What the player sees

- **Stage intro** (`STGTL_Main`, after the briefing, before every battle): the stage's title and its picture
  drift in with long smeared trails behind them, every moving edge leaving a fading ghost. Each frame shows 232/255
  of the picture shown before plus 23/255 of the new one. It lasts until START/X or `TITLE_FRAME_LIMIT`.
  `MOD_INTRO_BLUR_FIX` (the PC options' "No Stage Intro Blur", cheat 11 in
  [../../cheat_inventory.md](../../cheat_inventory.md)) skips the `SetFeedBack(1, 232)` call.
- **Opening scene 06** (the tiger: `CScene06::Init` calls `g_SetBlurPCRTC(1)`, `Finish` `g_SetBlurPCRTC(0)`):
  the same trails, weight 190/255, over the whole scene, together with the scene's own zoom blur (CEffect2D
  "scale", [effect2d.md](effect2d.md)).

## What the code does

Nothing is drawn: the game programs the display circuits (privileged registers at `0x12000000`), which mix two
pictures on their way to the TV and can write the mix back into GS memory.

| Register (address) | Written by | Value and meaning |
| --- | --- | --- |
| PMODE (`gDBuff.disp[f]` word 0, sent at `sceGsSwapDBuffDc`) | `InitFeedBack`: MMOD = AMOD = 1, SLBG = 0 (`Config.mode = 3`, `flag7 = 0`); `SetFeedBack(enabled, alpha)`: EN1 = `enabled`, ALP = `alpha` for the frame `giDispFrame`; `StopFeedBack`: EN1 = ALP = 0 in both | circuit 1 on, mixed over circuit 2 with the fixed weight ALP / 255 (MMOD 1) |
| DISPFB1 / DISPLAY1 (`0x12000070` / `80`) | `SetFeedBack` (only when enabled) | circuit 1 reads `Crtc1DispEnv[FeedBackID][giDispFrame]`: one of four 32-bit 640-wide buffers `InitFeedBack` lays at `game_gulTexData[3]`'s page + (2 i + j) x 70 (US/JP; 80 in Europe), i.e. in the texture area |
| EXTBUF (`0x120000b0`) | `SetFeedBack`: `base << 5 | 0x428000` of `Crtc1DispEnv[FeedBackID ^ 1][giDispFrame]` | write-back target: that buffer, width 640 (EXBW 10), input OUT1 (FBIN 0, the mixed output), WFFMD 1 |
| EXTDATA (`0x120000c0`) | `SetFeedBack` | the rectangle written back: the display's DX + 8, DY / 2, its magnification, DW, DH (halved in Europe) |
| EXTWRITE (`0x120000d0`) | `SetFeedBack` 1, `StopFeedBack` 0 | write the next shown frame back |

`FeedBackID` flips after field 1 (`if (giDispFrame) FeedBackID = next`), so each field parity reads the buffer
the same parity wrote two fields (two ticks) earlier and writes the other: a history per field.

The opening does the same through its own double buffer (`g_gsDBuff`): `g_InitPCRTC` sets ALP = 190 and clears EN1
in both `disp[]` PMODE words and points `sSysDisp1[0..1]` at page 210 (US/JP; DX 240 in Europe);
`g_FeedBackPCRTC(frame)`, called by `RunOpening` before every `sceGsSwapDBuff`, does nothing but EXTWRITE = 0 while
`_bPCRTCBlur` is 0; when it is 1 it sets EN1 in both PMODE words from the third frame on (`_uiFrameNum == 2`), writes
DISPFB1/DISPLAY1 from `sSysDisp1[frame]` and EXTBUF = `PCRTC_FEEDBACK_DISP` (0x01429a40 US/JP: base 0x1a40 =
page 210, width 640, FBIN 0 OUT1, WFFMD 1, EMODA 2; 0x01429e00 Europe), EXTDATA from DX and the screen size,
EXTWRITE = 1. Read and write-back are the **same** buffer here (page 210 for both frames), so the history is the
last shown frame whatever its field. In Europe `InitOpening` calls `g_SetBlurPCRTC(0)` first (scene 06 still turns
it on).

The intent: **shown(t) = a x shown(t - k) + (1 - a) x drawn(t)**, a = ALP / 255 (232 in the stage intro, 190 in
the opening), k = 2 ticks in the stage intro (one history per field), 1 tick in the opening.

GS features relied on: privileged registers (PMODE EN1/MMOD/ALP, DISPFB1/DISPLAY1, EXTBUF/EXTDATA/EXTWRITE), the
display merge circuit, the write-back circuit (the output picture written into GS memory), buffers in the texture
area. No StoreImage, no draw.

## How the port does it today

**Since lane native-blur (2026-12-03), as the PS2 shows it** (Daniel's decision (b) of 2026-12-02, below). No game
unit changed: the game's own PC branches already gave the renderer everything (`SetFeedBack`, `StopFeedBack` and
`g_FeedBackPCRTC` write screen 0 and the write-back with `r_display_word`; the mode word with EN1 and ALP comes with
each display record `r_dbuff_swap` / `r_dbuff1_swap` puts).

- `display.c` `feedback_send`: at each turn of a double buffer, when they changed since the last turn, the mix
  (EN1, MMOD, ALP), the block screen 0 reads and whether and where the write-back writes go to the drawing as a
  piece of their own among the game's sends (`render.c` `r_display_feedback`, command `RC_FEEDBACK`), so they reach
  the drawing thread just before the drawing set-up that ends the frame they are shown with. Nothing is sent before
  the first feedback (the queue elsewhere is as it was).
- `render_gpu.c` `g_feedback`, when a frame is finished: each block written back is a history texture at the
  internal resolution (`texture_copy`), kept by that block, four at most (the stage intro turns through four, a
  pair per field; the opening uses one). With EN1 and MMOD 1, the frame is copied into a target of its own
  (`ID_FB` = 12; the game's frame buffer stays as drawn, as on the PS2) and the history of screen 0's block drawn
  over it: frame - [frame x F / 128] + [history x F / 128]. With the write-back on, the picture
  shown (the mix, or the plain frame in the warm-up frames) goes into the history of the write-back's block. With
  both off the histories are given back. The frame shot (`DW2_TICKSHOTS`) and the window show the mix; no pictures
  between two ticks are made while the feedback runs (DW2_OPT_FPS 120 shows the tick's own then).
- Rounding: F = round(ALP x 128 / 255): 116 for 232 (0.906 against 0.910), 95 for 190 (0.742 against 0.745).
  Each product is truncated, as the GS truncates its own arithmetic (three draws: the frame as it is, then the two
  products by the texture function's modulate, taken off and added exactly by the blend). A still picture stays
  exact and a trail fades out to the frame. (The host's fixed blend in one pass rounds to the nearest: tried
  first, it left trails over black stuck at 5 / 255, round(0.906 x 5) = 5, a grey ghost over the whole frame
  after the intro's fade-out.)
- `MOD_INTRO_BLUR_FIX` skips `SetFeedBack(1, 232)` as before: EN1 never comes on, the frames are shown as drawn
  (the warm-up's write-back still fills the histories, which nothing reads).

Until then (kept for the record): `port/src/gs_gpu.h` `gpu_frame` (and `gs.c` `frame_out` for a frame dump) show the buffer of
circuit 2 when PMODE.EN2 is set (circuit 1 only when EN2 is clear) and never read PMODE.EN1, ALP or the EXT
registers; the game's register writes land in the privileged-register page and nothing looks at them. So the
stage intro and opening scene 06 show on the PC without trails, as with `MOD_INTRO_BLUR_FIX`. (The software GS
deleted on 2026-12-01 did not mix the circuits either: `git log -S0x120000d0 -- port/` finds nothing.)

Consequence for the plan: the Step 5 exit test's "picture diff passes on ... the stage intro blur" compares two
pictures without the blur. Restoring it is a new picture, not a conversion: there is nothing in the port to be
pixel-identical with, and the GS manual does not give the merge circuit's rounding.

## Seen running

US, scratch census build (README, "Measuring"), the display registers at each finished frame:

- **Stage intro** (Free Mode script, about vertical blank 2,420): 4 frames with EXTWRITE 1 and EN1 0 (the warm-up
  `SetFeedBack(0, 0)` calls: the write-back still runs, so each of the four history buffers first receives a plain
  picture), then about 350 frames with EN1 1, MMOD 1, AMOD 1, SLBG 0, ALP 232, EXTBUF width 640, FBIN 0, WFFMD 1,
  EXTDATA 0x01819284, the base turning through **0x15c0, 0x1e80, 0x2740, 0x3000** (one per field and buffer ID,
  70 pages apart) with DISPFB1 reading the one written two fields before; then EXTWRITE 0. Block 0x15c0 is texture
  slot 3 (`game_gulTexData[3]`), the same area the crystals use as their work texture ([crystals.md](crystals.md)):
  the four 32-bit buffers lie over the texture area.
- **Opening scene 06** (whole attract opening): 2 frames with EXTWRITE 1 and EN1 0 (`_uiFrameNum` 0 and 1), then
  320 frames with EN1 1, ALP 190, EXTBUF base 0x1a40 (page 210) and DISPFB1 page 210 for both fields.
- Everywhere else: EN1 0, EXTWRITE 0; PMODE MMOD 1, AMOD 1 (the SDK's default), SMODE2 3 (interlace, field mode).

Read off the code only: the EXTDATA rectangle and WFFMD semantics.

## Replacement with the renderer

A post pass after the frame, before `r_present`:

1. Keep a history target per field parity for the stage intro (`hist[tick & 1]`), one for the opening, the size of
   the internal picture. While the write-back is on and EN1 is off (the warm-up frames), the history gets the
   plain frame, as on the PS2, so the blur starts from real pictures.
2. On each frame with EN1 set: out = round((a x hist + (255 - a) x frame) / 255) per channel, shown, and written to
   the history the next frame of that parity reads. With EN1 clear: show the frame, leave the histories.
3. The game side: `SetFeedBack` / `StopFeedBack` / `g_FeedBackPCRTC` under the PC switch call a renderer function
   (`r_feedback(enabled, alpha, per_field)`) instead of writing the registers. `InitFeedBack` / `g_InitPCRTC`
   become the history's reset.

Pixel identity: none to keep (the port shows no blur), so the first step is Daniel's choice (below). If restored,
it stays at the internal resolution (the PS2 reads and writes it at 640 x 224 per field, a whole picture here).

Work: small in code (one post pass, two history targets, three game functions), but it needs a renderer call the
interface does not have (`r_post` with a history) and a decision.

## Decision for Daniel

The port has never shown this blur. Options: (a) keep it absent (today's pictures; `MOD_INTRO_BLUR_FIX` becomes
meaningless), (b) restore it as the PS2 shows it, behind the mod switch (on by default as on the PS2), with the
merge rounding chosen as above. Until then the native renderer keeps (a), which is what pixel-identical with the
current port means.

**Daniel chose (b) on 2026-12-02**: added as the PS2 shows it, as its own change, compared by eye (lane native-blur;
"How the port does it today" above). The game's functions needed no renderer call of their own (step 3 of the
replacement): they already reported the registers by name.
