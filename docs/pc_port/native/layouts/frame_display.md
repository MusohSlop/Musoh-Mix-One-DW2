# Frame and display: `gDBuff`, the frame header, the feedback blur

Native plan Step 5 (display set-up, feedback) and Step 6 item 5. Units: `003_system` (`set_main_graph`,
`SetGraphicMode`, `SetGraphicModeDefault`, `SetDisplayPosition`, `SetDisplaySizeH`, `main_callback`,
`set_main_callback`, `movie_endingfunc`, `InitFeedBack`, `SetFeedBack`, `StopFeedBack`).

What the player sees: nothing by itself. Every frame of the game (not the opening, see [opening.md](opening.md))
starts by clearing the picture to `gClearColor`, sets the drawing area and its dither, and shows the finished
frame; the feedback blur (`SetFeedBack`) blends the previous shown picture into this one.

## Structures

### `gDBuff` (`003_system/_data.c`, `u_int[204]`, 0x330 bytes): `sceGsDBuffDc`

Reached only through `gpDBuffPtr` (`set_main_graph`: `&gDBuff | 0x20000000`, the uncached view; under the PC the
same memory). The SDK's `sceGsDBuffDc` (`include/194_graphdev.h`), filled by `sceGsSetDefDBuffDc` from
`set_main_graph` / `SetGraphicMode` (frame PSMCT16, 640 x `gResV` (216 in US/JP, 256 in EU) per field, depth test GEQUAL, depth
PSMZ16 (50), clear on) and then patched by raw offset in several places:

| Offset | Field | Type | Meaning | Written by | Read by |
| --- | --- | --- | --- | --- | --- |
| 0x000 | `disp[0]` (`sceGsDispEnv`, 40 bytes) | 5 x u64 | display circuit set-up while field/frame 0 is shown: PMODE, SMODE2, DISPFB2, DISPLAY2, BGCOLOR | `sceGsSetDefDBuffDc`; `main_callback` (PMODE.EN2 = `gbCrtOnFlag`); `SetFeedBack`/`StopFeedBack`/`InitFeedBack` (PMODE bits, see below); `SetDisplayPosition` (DISPLAY2.DX/DY at +0x18); `SetDisplaySizeH`; `SetGraphicMode` (DISPFB FBP) | `sceGsSwapDBuffDc` (writes the privileged registers) |
| 0x028 | `disp[1]` | same | while frame 1 is shown | same | same |
| 0x050 | `giftag0` | GIF tag | A+D, 16 writes + the clear's 6 | SDK | GIF |
| 0x060 | `draw01` (`sceGsDrawEnv1`, 0x80) | 8 A+D pairs | context 1 drawing environment of frame 0: FRAME_1, ZBUF_1, XYOFFSET_1, SCISSOR_1, PRMODECONT, COLCLAMP, DTHE, TEST_1 | SDK; `set_main_graph` (DTHE on); `main_callback` (DTHE off, `regs[24]` = +0xc0); `sceGsSetHalfOffset` (XYOFFSET in interlace) ; `SetGraphicMode` (FBP) | GIF at swap |
| 0x0e0 | `draw02` (`sceGsDrawEnv2`, 0x80) | 8 A+D pairs | the same for context 2 (FRAME_2 ...); DTHE at +0x140 (`regs[40]`) | same, `sceGsSetHalfOffset2` | GIF at swap |
| 0x160 | `clear0` (`sceGsClear`, 0x60) | 6 A+D pairs | TEST (depth ALWAYS), PRIM = SPRITE, RGBAQ, XYZ2, XYZ2, TEST (back) | SDK; `main_callback` writes RGBAQ (+0x180) = `gClearColor` every vertical blank | GIF at swap |
| 0x1c0 | `giftag1` | | | | |
| 0x1d0 | `draw11`, 0x250 `draw12`, 0x2d0 `clear1` | | frame 1's copies; DTHE at +0x230 (`regs[70]`) and +0x2b0 (`regs[86]`); clear RGBAQ at +0x2f0 | as frame 0 | |

`main_callback` reads `regs` as `u64[]`: index 24, 40, 70 and 86 are the DTHE data words of the four drawing
environments (it clears their bit 0 every blank: the frame's dither is sent separately, below). The half-line
offsets (`gInterraceMode == 1`) patch `draw01`/`draw11` (+0x60/+0x1d0) and `draw02`/`draw12` (+0xe0/+0x250).

The first 40-byte block (`disp[i]`) is also seen as `Config` by the feedback functions: its first word is PMODE,
bit 0 EN1 (`enabled`), bits 8-15 ALP (`alpha`, the blend weight of circuit 1), and `InitFeedBack` sets the MMOD /
AMOD bits (`mode = 3`) and clears SLBG (`flag7`). `SetDisplayPosition` sees it as `struct Display` with DISPLAY2's
DX/DY at word 6.

### `gClearColor` (u64), `gDither[4]` (u64; [0],[1] used: the dither matrix of each frame)

`gClearColor` is an RGBAQ word: `set_main_graph` 0x3f80000080000000 (black, A 0x80, Q 1.0); `SetClearColor`
(`002_main`) changes it. `gDither[frame]` is the DIMX value (the 4 x 4 dither matrix) for the frame; the 2D
builders that switch dither off and on again (`KPutsVifTrans`, `draw_sheet`, `draw_List_control`) send it back.

### The frame's own packets

`set_main_callback` places the two GIF packets (`gPacket[2]`, `sceGifPacket`) at 0x100000 and 0x110000 and the two
VIF1 packets (`gVif1Packet[2]`, `sceVif1Packet`) at 0x120000 and 0x190000: fixed main-memory addresses, which the
census shows as `heap` (they have no symbol). The word at 0x70003ffc (scratchpad; `SPR_FRAME`,
`*(int *)0x70003ffc` in every builder) is the index of the frame being built.

`main_callback` (the vertical-blank handler) sends the other frame's GIF packet (channel 2) and VIF1 packet
(channel 1), flips 0x70003ffc, resets both packets and starts the new VIF1 packet with a DIRECT block of two
A+D writes behind the GIF tag 0x1000000000008002 (2 loops, EOP, one register: A+D):

| Register | Value | Intent |
| --- | --- | --- |
| DTHE (0x45) | 1 | dither on for this frame's drawing |
| DIMX (0x44) | `gDither[frame]` | the frame's dither matrix |

`movie_endingfunc` (the ending's movie callback) does the same for the ending's 2D over the movie: resets the
frame's VIF1 packet, `ending_funccall` fills it, sends it at once.

## Drawing intent

- Per frame: "clear the whole drawing area to `gClearColor`, depth to the far value; dither on with matrix
  `gDither[frame]`; show the other buffer". The display circuits' settings (`disp`) say where the picture sits on
  the TV (`SetDisplayPosition`), its height (`SetDisplaySizeH`), and whether the TV output is on
  (`gbCrtOnFlag`).
- Feedback blur (`SetFeedBack(enabled, alpha)`): circuit 1 shows a copy of the previous picture
  (`Crtc1DispEnv[FeedBackID][giDispFrame]`, written back by the GS's write-back registers EXTBUF/EXTDATA/EXTWRITE
  at 0x120000b0-d0) blended with weight `alpha`/255 over circuit 2's new picture. Step 5's `r_post` pass: blend
  last frame's result over this one with that weight. `StopFeedBack` sets both `enabled` and `alpha` to 0.

## Step 6

`r_present` replaces the swap; the clear becomes the renderer's clear with `gClearColor`'s RGB; the dither pair
(DTHE/DIMX) becomes a renderer state (or is dropped if the renderer does not dither; the pixel-identical decision
keeps it). Nothing in `gDBuff` needs to survive except: `gClearColor`, the display position (for the window
placement, if kept), `gbCrtOnFlag` (picture on/off), and the feedback pair (`enabled`, `alpha`).

## Checked

- Offsets: computed from the SDK structure in `include/194_graphdev.h` (sizes 0x28, 0x10, 0x80, 0x80, 0x60) and
  matched against every raw offset the units use (0x180, 0x2f0, `regs[24/40/70/86]`, 0x60/0xe0/0x1d0/0x250,
  `Config` = PMODE, `Display` word 6 = DISPLAY2). The four DTHE indexes land exactly on the DTHE data words, the
  two clear offsets exactly on the clears' RGBAQ data: the reading is not a guess.
- Census: see [index.md](index.md) (`gDBuff` is the double-buffer set-up's source).
