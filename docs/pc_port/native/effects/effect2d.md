# The opening's frame-buffer passes (`CEffect2D`)

Native plan Step 5.2, third row. Unit `098_feffect`; the building blocks' words are in
[../layouts/feffect2d.md](../layouts/feffect2d.md). This note adds what each pass reads and writes, which scene uses
it, the depth test that makes "defocus" a depth of field, and how the port draws it.

## The frame's buffers (US/JP; Europe's are 640 x 256, `FEFFECT_SAVEBUFF` 0x1e0000, depth page 0xa0)

| Page (8 KB) | Block | What | Format |
| --- | --- | --- | --- |
| 0 | 0 | opening frame buffer 0 (`g_gsDBuff`) | PSMCT32, 640 x 224 (a field) |
| 70 | 0x8c0 | opening frame buffer 1 | PSMCT32 |
| 140 (0x8c) | 0x1180 | depth (`FEFFECT_ZBP`) | PSMZ24 |
| 210 | 0x1a40 | the save buffer `FEFFECT_SAVEBUFF` = 0x1a4000; also scene 06's feedback buffer (`PCRTC_FEEDBACK_DISP`, [feedback_blur.md](feedback_blur.md)) | PSMCT32 |

## The chunk and where it sits in the frame

A scene's `RenderScene` (`CBaseScene::RenderScene`, legacy A171; scenes 06, 07, 09 have their own with the same
order) places `AddChunkFrameBuffSpr(p, tex, no)` four times:

| `no` | After | Before |
| --- | --- | --- |
| 0 | the sky / back sprites (`RenderBack`), the floor | the stage |
| 1 | the stage | shadows, stage objects, characters |
| 2 | the characters (horses, soldiers, leaders) | particles (`CEffect3D::RenderAlpha`), sword trails (`CLocus`) |
| 3 | everything but the front sprites | `RenderFront` |

So a pass reads **the picture so far at that point of the frame**, not the finished frame. Each chunk:
`SetFrameBuffGSReg` (ALPHA_1 0x44: (Cs - Cd) x As / 128 + Cd; TEST_1 0x50042: depth GEQUAL, no alpha test; TEX1_1
96: bilinear; ZBUF_1 the depth page, Z24, **depth writes masked**), the pass of type `m_aFBType[no]`, on chunk 3 the
flash and the fade (below), `ResetFrameBuffGSReg` (TEST_1 0x5004b, ZBUF unmasked), the two mask sprites.

A frame-buffer sprite (`SetFrameBuffSpr(addr, x0, y0, x1, y1, z, alpha)`): TEX0_1 = the buffer at `addr` as a 1024 x
256 PSMCT32 texture, TCC 0 (texel alpha ignored); a SPRITE from `uiBordPos` (the screen, 640 x 224 around 2048)
grown by (x0, y0) / (x1, y1) pixels, texels `uiUV` (0, 0, 640, 224), colour `vcRgba` (128 grey) with `alpha`,
unblended when alpha is 128, blended otherwise; z as given, tested GEQUAL against the scene's depth, not written.

## The passes (`m_aFBType`)

| Type | Pass | Reads | Writes | What the player sees |
| --- | --- | --- | --- | --- |
| 1 | Shake (`AddFrameBuffEffectShake`) | the active buffer | **the same buffer** | the picture over itself 4 px narrower / 2 lines shorter at alpha 32, then 4 px wider / 2 lines taller at alpha 64: a double image. No scene sets type 1 (read off the code). |
| 2 | Scale (`AddFrameBuffEffectScale`) | the active buffer | **the same buffer** | `m_nScaleNum` copies, the i-th grown by i pixels on every side, each alpha 32 over the result of the ones before: a zoom blur |
| 3 | Save (`AddFrameBuffEffectSave`) | the active buffer | the save buffer (FRAME_1 switched by `ChangeFrameBuff`), then back | nothing yet: the picture so far is kept |
| 4 | Load (`AddFrameBuffEffectLoad`) | the save buffer | the active buffer | the kept picture over this one at alpha `m_LoadColor[3]` |
| 5 | Defocus (`AddFrameBuffEffectDefocus`) | the active buffer, then the save buffer | the save buffer (the picture shrunk to 480 x 168 in its corner), then the active buffer: that corner stretched back over the whole screen twice, z 8192 alpha 128, z 24576 alpha 96 | **a depth of field**: the stretched copy is bilinear-blurred, and the depth test GEQUAL against the scene's depth (not written) lets it replace only what lies beyond z 8192 and blend 3/4 over what lies beyond 24576: far things soft, near things sharp |
| 6 | Save + strips (`AddStripSpr`) | the save buffer (just saved) | the active buffer | the picture redrawn as 16 vertical strips (32 in Japan) on a 17-row grid whose inner points wander (`m_aDefocus`, advanced by `rand()` every frame) with alpha rising from 0 at the top to 128 from row 5 down: a heat haze over the lower picture |

On chunk 3 also: the **flash** (`m_Flash`, from `SetFlash`): texture 4 of the scene's texture manager as a full
sprite, ALPHA 0x48 (additive); the **fade** (`m_nFade >= 0`): an untextured full sprite in white, black or grey by
`m_nFadeType`, TEST 0x6004b (depth GREATER, alpha GEQUAL 4). Those blend with the destination but read no buffer as
a texture: [fades_letterbox.md](fades_letterbox.md).

## Which scene uses which (read off the code)

| Scene (unit) | Chunk, type | When |
| --- | --- | --- |
| 02 (`110_Scene02`, `Init`) | 2, 6 (save + strips) | the whole scene: the haze over the characters, under the particles |
| 03 (`112_Scene03`, `Init`, `Update`) | 3, 5 (defocus) | on, switched off and on again by `Update` with a flash |
| 04 (`115_Scene04`, `Init`) | 3, 5 | the whole scene |
| 05 (`118_Scene05`, `Init`) | 3, 5 | the whole scene |
| 06 (`120_Scene06`, `Init`; `Update` = legacy D245) | 0, 2 (scale) with `SetScaleNum(_nTigerScaleNum)` | the tiger: a zoom blur of the sky behind it, with the feedback blur on |
| 07 (`123_Scene07`: constructor legacy D258, `SetupCut3`, `Update`) | 3, 6 at first; 3, 5 from cut 3; in cut 4 at `SC07_FLASH_TICK` 3, 3 (save) with a flash, after it 3, 4 (load, colour 128,128,128,110) | the last cut: the picture is kept at the flash and laid over every later frame at 110/128, while the grey-out ([grayout.md](grayout.md)) starts at `SC07_GRAY_TICK` |
| 10 (`129_Scene10`, `Update` = legacy D287) | 3, 2 (scale) with `SetScaleNum(_nScaleNum)`, `SetFade(1)` | the end: a zoom blur fading to white |
| 00, 01, 08, 09 | none (09 places the chunks: masks only) | |

`ClearFrameBuffEffect` (each scene's `Finish`) resets the types and refills `m_aDefocus` with `rand() % 8`.

GS features relied on: a frame buffer read as a texture (the active one, mid-frame), a draw that reads the buffer
it writes (scale, shake), a third buffer switched in by FRAME_1, bilinear sampling of a 1024 x 256 texture whose
640 x 224 corner is the picture, the depth test against the scene's depth with depth writes off, the field's
half-line offset (`_nHalfOffset`, taken off every Y).

## How the port does it today (`port/src/gs_gpu.h`)

- **The save buffer is a target**: `ChangeFrameBuff` makes the GS's FRAME_1 point at page 210, so `g_state_build`
  calls `gt_get` and the host gets a third colour target the size of the picture.
- **A buffer as a texture** (`gtex_target`): when TEX0's base, width and format (PSMCT32) are those of a target the
  GPU drew to (`dirty` or `live`), `gtex_get` gives a host texture that is a copy of that target made by
  `texture_copy` (the whole 640 x 224, at the internal resolution, no readback), again **only when the target
  changed since the last copy** (`tgen != gen`). Every draw into a target counts as a change, so in Scale each of
  the `m_nScaleNum` sprites gets a new copy that includes the sprites before it: the port's answer to "a draw
  that reads the buffer it writes" is "each primitive sees the picture as it was before it", which the GS only
  approximates (its texture cache and page order decide).
- A texture that is a copy of the screen is drawn linear above x1 (`fromfb`), and with `thalf` on a field drawn
  half a line lower (as for the crystals).
- `g_emit` (wide pictures): while the opening runs nothing is widened: the passes copy the 640 and stay in the
  middle.
- `g_over` is set when a texture changes after it was drawn with in the same tick: no picture between two ticks
  is made for that tick (120 fps).

## Seen running

The whole US attract opening (this lane's census, `fx3`, counted per draw state that names a target as its
texture): the save buffer (block 0x1a40) read while drawing into frame buffer 0 or 0x8c0, 13,153; a frame buffer
read while drawing into the save buffer, 1,827 (the saves and the defocus's shrink); **a frame buffer read while
drawing into itself**, 2,221, from vertical blank 3,170 on (scene 06's and scene 10's zoom blur). The port made
6,375 target-to-texture copies for them (`texture_copy`) and 9 readbacks in the whole opening. No local-to-local
copy, and the passes are the only draws in the opening that read a target. Which scene drew which pass is read off
the code (the census names the display list, not the scene).

## Replacement with the renderer

1. Two extra colour targets of the picture's size at the internal resolution: `save` and a scratch copy.
2. `ChangeFrameBuff(addr)` under the PC switch: `r_target(save)` or `r_target(scene)`, in order with the draws.
3. `SetFrameBuffSpr(addr, ...)`: if `addr` is the save buffer, a sprite sampling `save`; if it is the active buffer,
   `r_copy_scene_to_texture(scratch)` first, **at that point of the command list**, then the sprite samples
   `scratch`. Scale and shake copy before each sprite (as the port does), so each sprite sees the ones before.
4. Same material as today: bilinear, texel rectangle in pixels of the source (`R_TEXELS`), colour 128 grey,
   alpha, blend 0x44, depth GEQUAL with depth writes off against the scene's depth target. The depth test is what
   makes the defocus a depth of field: the post pass must run inside the scene pass with its depth, not as an
   after-frame post pass.
5. The half-line offset goes (whole pictures).
6. `AddStripSpr` keeps calling `rand()` in the same order: it is the game's random sequence (the tick digest).

Pixel identity at x1: as the port (copy before every sprite that reads the target it draws into). Above x1 the
copies are at the internal resolution, as today.

Work: medium. Two targets, a mid-pass copy, a target switch, and about ten game functions under the PC switch
(the six passes, `ChangeFrameBuff`, `SetFrameBuffTexReg`, `SetFrameBuffSpr`, `AddStripSpr`).

Needs in the renderer interface: choosing the target draws go to (`r_target`), a copy of the current target into a
texture at a point of the command list (`r_copy_scene_to_texture`), a texture handle that names a target's copy
in a material. None exists in `dw2_render.h` (it has `r_draw`, textures by game descriptor, and the drawing state
words; the target is today chosen by the FRAME word passed through `r_state_word`).
