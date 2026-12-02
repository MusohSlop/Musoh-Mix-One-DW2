# The display set-up: double buffers, fields, the half line, the picture on/off, loads into the frame

Native plan Step 5.2, the "Display set-up" row. Units `003_system` (`set_main_graph`, `SetGraphicMode`,
`SetGraphicModeDefault`, `SetDisplayPosition`, `SetDisplaySizeH`, `main_callback`, `set_main_callback`),
`002_main` (`StartOpening`'s `ClearLine`, `FillFB16Extra`), `135_OpeningManager` (`InitGraphics`, `RunOpening`,
`ClearScreen` = legacy D296), `101_Scene00` (`OnHandleVSync`), the SDK's `sceGsSetDefDBuffDc`, `sceGsSwapDBuffDc`,
`sceGsSetDefDBuff`, `sceGsSwapDBuff`, `sceGsSetHalfOffset(2)`, `sceGsSyncV`, `sceGsResetGraph`. Structures:
[../layouts/frame_display.md](../layouts/frame_display.md) (`gDBuff`), [../layouts/opening.md](../layouts/opening.md)
(`g_gsDBuff`).

## What the player sees

Nothing by itself: every picture appears through it. The parts with a visible effect: the picture's place on the
screen (`SetDisplayPosition`, the options' screen position), the picture switched off and on around the opening
and loading (`gbCrtOnFlag` -> PMODE.EN2), the white or black screen the title starts from after the opening
(`StartOpening`: `ClearLine` x `DW2_CLEAR_H`, `SetClearColor`), and the interlace (the PS2 draws a 640 x 224 field
each tick, every second one half a line lower).

## What the code does

- **The game** (`set_main_graph`, `SetGraphicMode(640, gResV, PSMCT16, ffmode)`): `sceGsSetDefDBuffDc` makes two
  16-bit frame buffers (block 0 and 0x500 in field mode, the crystals' `CrystalAlternateFrameBase`), depth Z16,
  two drawing contexts each. `main_callback` (the vertical blank) reads the field from CSR (`0x12001000` bit 13)
  into `giDispFrame`, patches both contexts' XYOFFSET with `sceGsSetHalfOffset` / `sceGsSetHalfOffset2` (the half
  line on field 1), writes the clear colour and the dither words, sets PMODE.EN2 = `gbCrtOnFlag`, and
  `sceGsSwapDBuffDc` writes PMODE, SMODE2, DISPFB2, DISPLAY2, BGCOLOR (privileged registers) and sends the drawing
  environment and the clear of the other buffer. The feedback blur writes circuit 1 and the write-back registers
  on top ([feedback_blur.md](feedback_blur.md)).
- **The opening** (`InitGraphics(0, 1, 1)`): its own `g_gsDBuff` (`sceGsSetDefDBuff`): two 32-bit 640 x 224 field
  buffers (page 0 and 70), Z24 (page 140), the display at DX 636, DY 50 (Europe 656, 72) plus the options'
  offset. `RunOpening` reads the field from CSR, `sceGsSetHalfOffset(draw0 or draw1, ..., field)`, then
  `g_FeedBackPCRTC`, `sceGsSwapDBuff(&g_gsDBuff, g_nActiveBuff)`. Scene 00's vertical-blank handler swaps the
  buffers itself while the loading picture shows.
- **Loads into the frame buffer** (host-to-GS image transfers into a buffer that is drawn to; none reads it):
  `ClearScreen(c)` (the opening's start and an aborted opening's end: both frame buffers and the buffer at page
  `h x 30 / 32` (the save buffer) filled with byte c, 640 x h in two loads), `ClearLine(y)` (`StartOpening`: line
  y of the game's buffer 0 made white, PSMCT16, `DW2_CLEAR_H` lines one by one), `FillFB16Extra(x, y, w, h)`
  (white lines in the 16-bit buffer 0, one load a line), and the grey-out's loads ([grayout.md](grayout.md)).

GS features relied on: privileged registers PMODE, SMODE2 (interlace, field mode), DISPFB1/2, DISPLAY1/2, BGCOLOR,
CSR's FIELD bit; double buffering by swapping the display and drawing addresses; the half-line offset of field 1;
the game's 16-bit and the opening's 32-bit buffers over the same memory; image loads into a frame buffer.

## How the port does it today

- `gs_gpu.h` `gpu_frame` (at each finished frame): takes circuit 2's DISPFB/DISPLAY (circuit 1's when EN2 is
  clear), sets `g_ymul` = 2 when SMODE2 says field mode (each target has twice the rows and is drawn **without**
  the half-line offset: `g_state_build` takes 8 off XYOFFSET's Y when it is a half line, so each tick is a whole
  448-line picture), finds the target at the shown buffer and shows its DBX/DBY rectangle (`gpu->show`). DISPLAY's
  DX/DY (the screen position), BGCOLOR and EN1 are not used. With EN2 clear (`gbCrtOnFlag` 0: the PS2's
  screen is black) it takes circuit 1's DISPFB, which names no drawn target, so nothing new is shown and the
  window keeps the last picture (`gpu_frame` shows only a target drawn to since its memory was written: `live`).
- `gt_get`: a buffer in another format over the same memory (the opening's 32-bit ones over the game's 16-bit
  ones and back) gives up the targets it overlaps after reading them back into GS memory.
- `g_state_build` caps a target's rows at the display's (`disp_rows`): the rows after the picture in the last
  pages hold textures.
- The loads into a frame buffer: `gpu_xfer` marks the target's rectangle `stale`, and `gt_upload` sends GS memory
  to the target before the next draw into it (`ClearLine`'s 1-line loads are one upload each, merged per frame).
- `gpu_frame` also drives the 120 fps in-between pictures and the frame shots; `frame_out` (`gs.c`) the software
  frame dumps.

## Seen running

The display circuits' registers at every finished frame (`fx6`) and the loads into a target's memory (`fx7`):
[README.md](README.md#measurements).

## Replacement with the renderer

`r_present` at the end of each frame, nothing else, as the plan's table says. Under the PC switch:

1. `set_main_graph` / `SetGraphicMode`: the renderer's picture size (640 x 448 for the game in field mode, 640 x
   224 x 2 rows), clear colour and dither; no buffer addresses. The 16-bit frame buffer format is a pixel-identity
   matter (the PS2 stores 5:5:5 + 1 and dithers), kept as the port keeps it today (its targets and the dither
   state through `r_state_word`).
2. `main_callback`: no swap, no half offset, no register writes; the clear and dither as renderer state;
   `gbCrtOnFlag` -> `r_present` shows black (or keeps the last picture) while it is 0. `giDispFrame` still
   alternates (the crystals, the feedback blur and `SetFeedBack` index by it), from the port's blank counter
   instead of CSR.
3. `SetDisplayPosition` / `SetDisplaySizeH`: kept as data (the window placement the port ignores today).
4. The opening: `InitGraphics` sets the renderer's 32-bit picture; `RunOpening`'s half offset and swap become
   `r_present`.
5. `ClearScreen`, `ClearLine`, `FillFB16Extra`: a filled rectangle drawn into the picture (`r_draw`, untextured,
   opaque), not a transfer; `ClearScreen`'s fill of the save buffer clears that target.

Pixel identity: today the port shows whole 448-line pictures without the half line; the native renderer does the
same, so identical. Removing `sceGsSetHalfOffset` removes the half-line T correction the port applies to screen
copies (`thalf`): the crystals and the CEffect2D passes then sample without it, which matches the port only once
the game's own `y -= 0.5` (crystals) and `_nHalfOffset` (CEffect2D) are taken out under the PC switch too.

Work: medium, mostly Step 6 (removing `gDBuff` and the register writes); for Step 5 only the picture's identity
(16-bit, dither) and the half line need care.
