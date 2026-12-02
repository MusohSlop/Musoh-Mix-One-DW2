# The attract opening: `g_gsDBuff`, `g_sprite`, the scenes' display lists, the texture transfers

Native plan Step 1 (the C++ engines: done natively), Step 5 (frame-buffer effects, grey-out, feedback) and
Step 6. Units `135_OpeningManager` (`InitOpening`, `InitGraphics`, `RunOpening`), `101_Scene00` (the loading
picture: `OnHandleVSync`, `CScene00::Update`/`RenderScene`, `SetupOpeningTexture` in legacy slot F142),
`168_SceneManager` (`RenderSceneSetup`), `182_TextureManager` (`CTexture::WriteFrameBuffer`,
`WriteFrameBufferImmediate`), `082_BaseScene` (`Create`), `164_effctlow` (`g_FeedBackPCRTC`, `g_InitPCRTC`),
`154_GrayOut` ([grayout.md](grayout.md)); the scenes `108_Scene01` .. `129_Scene10`, `131_StageRender`.

What the player sees: after the title waits, the CG opening: a loading picture fading in and out (scene 0), then
ten scenes of officers, horses, cloth, fire, a stage, with blur trails (feedback), frame-buffer effects and the
grey-out at scene ends, all in step with the music.

## The opening's own double buffer: `g_gsDBuff` (`sceGsDBuff`, 0x230 bytes)

| Offset | Field | Meaning | Written by |
| --- | --- | --- | --- |
| 0x000 | `disp[2]` (`sceGsDispEnv`, 0x28 each) | display set-up per shown frame: PMODE, SMODE2, DISPFB (FBP: `Frame348` = FBP x 32 is the frame's block address), DISPLAY (DX/DY from the opening's offsets) | `sceGsSetDefDBuff` (`InitGraphics`: PSMCT32 or PSMCT16 (`PF` 0/10 by `depth32`), 640 x `g_nScreenHeight`, depth GEQUAL, Z24/Z16), `InitGraphics` (FBP of frame 1 = after frame 0 when not field mode; DH; DX/DY), `g_InitPCRTC` / `g_FeedBackPCRTC` (feedback) |
| 0x050 | `giftag0` | | SDK |
| 0x060 | `draw0` (`sceGsDrawEnv1`, 0x80) | FRAME_1, ZBUF_1, XYOFFSET_1 (half-line offset patched by `sceGsSetHalfOffset(&g_gsDBuff + 96, ...)` every frame), SCISSOR, PRMODECONT, COLCLAMP, DTHE, TEST | SDK, `RunOpening`, `OnHandleVSync` |
| 0x0e0 | `clear0` (0x60) | TEST, PRIM SPRITE, RGBAQ (`data[4]` = 0x3f80000080000000: black, A 0x80, Q 1), XYZ2, XYZ2, TEST | `InitGraphics` |
| 0x140 | `giftag1`; 0x150 `draw1` (XYOFFSET patched at `+336`); 0x1d0 `clear1` | frame 1's copies | |

`sceGsSwapDBuff(&g_gsDBuff, g_nActiveBuff)` (each step of `RunOpening`, or `OnHandleVSync` for scene 0) sends the
drawing environment and the clear of the frame to draw: "clear to black, draw into buffer n". Census name:
`g_gsDBuff`.

## Scene 0, the loading picture: `g_displayList` (256 bytes) and `g_sprite` (`u_int[52]`, 13 qw)

`SetupOpeningTexture` (legacy F142) loads `DATA\LOAD.FTX` into a temporary `CTextureManager`, and writes
`g_displayList`:

| qw | Content |
| --- | --- |
| 0 | DMA CNT 4; VIF FLUSHA, DIRECT 4 |
| 1 | GIF tag `0x1000000000008003`, A+D |
| 2-4 | three A+D writes copied from the texture's register block (`regs[2..7]`: its TEX0 and sampling) |
| 5 | DMA REF 13 -> `g_sprite`; VIF NOP, DIRECT 13 |
| 6 | DMA END |

`g_sprite` (`Sprite`): GIF tag + register list (PACKED: UV, RGBAQ, XYZ2 per vertex), then 4 vertices of three
quadwords each (`u, v`; `color[4]` as ints; `x, y, z, w`). `InitColor` sets every vertex to (0, 0, 0, 127).
`OnHandleVSync` (the vertical-blank handler) swaps the double buffer, adds `g_nFadeStep` to each vertex's R, G, B
while `g_nFadeIn` (subtracts while `g_nFadeOut`), sets the half-line offset, and sends `g_displayList` by DMA
**from the interrupt**; `CScene00::Update` (the main loop) also adds `g_nFadeStep` and counts `g_nFadeIn` /
`g_nFadeOut` down; `CScene00::RenderScene` copies `g_displayList` into the frame's display list.
Intent: "the loading picture over the whole screen, its brightness stepping up (fade in) or down (fade out)".

Patched after queued: `g_sprite` is one copy, written by both the main loop and the interrupt handler while the
display list that references it is sent every vertical blank: the brightness the DMA reads is whatever both have
added by then. A rewrite: one brightness value, advanced once per step (by both sources, as now), read when
drawing.

## The scenes' display lists (`_16_GLOBAL_$N$g_pad$g_pDisplayList[2]`, heap)

`RunOpening` gives the scene the frame's list; `Scene::Render(list)` fills it and returns its end; `RunOpening`
writes DMA END there and sends it by `sceDmaSend(g_pDmaVif, list)` (VIF1 channel, tag mode). In the census these
are `heap` addresses. A list starts with `CSceneManager::RenderSceneSetup`: DMA CNT 15, UNPACK V4-32 15 quadwords
to VU address 0: the camera's chunk (`CCamera::AddChunk`: its matrices) and the light chunk (parallel or point
light, 12 words, then the colours, 16 words); it resets the texture manager's per-frame state (`m_bFlush`,
`m_nLastTexture`, flips `m_nBuffer`). The models' batches follow (the five engines: native, Step 1). Textures are
put into the list as they are needed by `CTexture::WriteFrameBuffer(p, context, base, clut, frame)`:

| Words | Content | Intent |
| --- | --- | --- |
| REF `TransferQwc` -> `env[context].transfer`; NOP, DIRECT | the texture's transfer set-up (`Transfer`: GIF tag, BITBLTBUF with DBP = `base`, TRXPOS, TRXREG, TRXDIR) | "upload the texture to block `base`" |
| REF n -> `header->images[0]`; DIRECT n | the image (its own GIF IMAGE tag) | the pixels |
| per extra mip level i: REF -> `transfer[i + 1]` (DBP = base + `mip.tbp[i]`), REF -> `images[i + 1]` | | mip levels |
| if a palette: REF -> `clut[frame]` (DBP = `clut`), REF -> `images[mips + 1 + frame]` | | the palette (animated palettes: one per frame) |

and sets the texture's register block (`RegEnv`, per context: TEXFLUSH, TEX1, TEX0 with TBP0 = `base`, CBP = `clut`,
MIPTBP1/2 from the mip table) that its draws then use. `WriteFrameBufferImmediate` builds the same into a stack
buffer and sends it at once. Intent for Step 5: "texture t's pixels (and palette frame f)": `r_texture_create` once
per texture, and per frame only the palette frame for animated ones; `base` / `clut` addresses vanish.

## Feedback in the opening: `g_FeedBackPCRTC(frame)` (164_effctlow)

When `_bPCRTCBlur`: from the third frame on, sets bit 0 (EN1) of both `disp[]` PMODE words (`_pgsDBuff`), writes
DISPFB1/DISPLAY1 from `sSysDisp1[frame]` and programs the write-back (EXTBUF = `PCRTC_FEEDBACK_DISP`, EXTDATA from
the display's DX/DY and the screen size, EXTWRITE = 1); else EXTWRITE = 0. The same blur as the game's
`SetFeedBack` ([frame_display.md](frame_display.md)): "blend the previous picture over this one".

## What the census still sees in the opening (the only packets left with every family on)

The opening run (no pad, 240 s: 3,601 steps, the whole opening; `DW2_GSCENSUS=sender`, every family native):
82.8 million kicks through the renderer, and from `RunOpening`'s display lists **658,743 kicks and 383,334
transfers** still as packets (`WriteFrameBufferImmediate` 10 transfers). By kind:

| Kicks / transfers | GS kind (census) | Producer (from the packet shapes) |
| ---: | --- | --- |
| 345,984 | TRISTRIP, textured (UV), blended (ALPHA 0x44) | `CEffect3D` particles and planes (`095_plane`: `AddPlanePacket`, `g_MakeParticlePacketCNT`; `CEffect3D` at `+0xc890` `nextPlane`, `planeInfo[20]`, `planes[20]` (`Plane`: position, velocity, scale, rotation, alpha)) |
| 183,759 | TRISTRIP, Gouraud, untextured, ALPHA 0x48 (additive) | `CLocus::MakeLocusPacket` (sword trails: 10 key matrices x 2 end points expanded to a Catmull-Rom strip of up to 27 x 2 vertices; ST, RGBAQ, XYZF2 packed; alpha falling along the trail; the ADC bit when any of the last three vertices is clipped); `_SetLocusGSReg`: ZBUF with ZMSK (no depth write), ALPHA_1 0x48 |
| 54,656 + 2,858 | SPRITE, untextured | `CEffect2D` fades and flashes |
| 12,746 + 6,896 + 6,844 | SPRITE, textured (UV) | `CEffect2D::SetFrameBuffSpr` (frame-buffer effects, [feffect2d.md](feffect2d.md)), the sun and lens flare (`_SetDazzleSprPacket`, `_SetFlareScreenPacket`) |
| 44,740 | TRIFAN, textured (STQ), fogged | the stage render's fans (`131_StageRender`) |
| 192,081 + 191,253 transfers | image transfers PSMT8 and PSMCT32 | `CTexture::WriteFrameBuffer`: every texture a scene uses is sent again each step (8-bit image + its 32-bit palette), about 106 transfers a step |

(The producer column is read from the packet shapes each builder writes: the PRIM bits and register lists in
`MakeLocusPacket` (`0xc099`/`0xc0b9 << 46`: TRISTRIP, Gouraud, blended, textured or not, regs ST RGBAQ XYZF2),
`_SetLocusGSReg`, `SetFrameBuffSpr` (0x116/0x156), the plane and flare builders; the census gives kinds, not
functions. Pinning each row to its function needs a census by the data's address, which for the opening is heap
memory: not done.)

`CLocus` (legacy and `096_locus`): `tagLocasData` (key matrices `[10][4][4]` at 0, end points `[2][4]` at 0x280,
`blend` at 0x2b4, colours `[2][4]` (u8 RGBA) at 0x2bc; 720 bytes a trail); `SetLocusColor(i, a, b)` writes the colours of trail i at
`this + i * 720 + 128 + 0x2bc`; the basis matrix of the spline at `this + 0x1160` (`MakeBasisMatrix`: the
Catmull-Rom coefficients).

## Step 6

The opening keeps its own loop (`RunOpening`) and its music timing; its packets become: a clear (from `clear0`'s
RGBAQ), the scene's draws (engines: already native), texture handles instead of `WriteFrameBuffer`'s transfers,
the loading picture as one textured quad with a brightness, the feedback as the post pass.

## Checked

- `g_gsDBuff` offsets from the SDK's `sceGsDBuff` (0x28 x 2, 0x10, 0x80, 0x60, 0x10, 0x80, 0x60) against the raw
  offsets in use: `+96` and `+336` (`RunOpening`'s half offsets: `draw0`, `draw1`), `OnHandleVSync`'s own view
  (`disp[0x60]`, `draw0[0xf0]`, `draw1[0xf0]`: draw0 at 0x60, draw1 at 0x150), `RunOpening`'s `DBuff348`
  (`disp[2]` of 40 bytes with `frame` at +16: DISPFB).
- `g_displayList`'s words and `g_sprite`'s 13 quadwords: read from `SetupOpeningTexture` (legacy F142) and the
  `Sprite` struct (16 + 4 x 48 = 208 bytes = 13 qw; `g_sprite` is 52 words).

## Step 6 done (lane native-lists, 2026-12-02)

Under the PC guard the opening's builders write nothing into the display lists: each says its blocks with draw2d.c's
calls (index.md, "The opening's display lists"), the scenes' jobs are list entries (`r_list_scene`), RunOpening,
InitGraphics, the loading picture and WriteFrameBufferImmediate begin and send their lists by name (`r_list_begin`,
`r_send`). `g_displayList` keeps the loading picture's three drawing-state words (SetupOpeningTexture); `g_sprite`
is read when its list is played, as the DMA read it (the main loop and the vertical-blank handler both step it).
