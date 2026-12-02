# The attract opening, scene by scene: what uses the frame buffer

Native plan Step 5.2, "Opening scenes" row. Units `135_OpeningManager` (`InitOpening`, `InitGraphics`,
`RunOpening`, `ClearScreen` = legacy D296), `101_Scene00` .. `129_Scene10` (eleven scenes, `g_sceneTable[0..10]`),
`082_BaseScene`, `098_feffect`, `154_GrayOut`, `164_effctlow`, `182_TextureManager`, `131_StageRender`, `095_plane`,
`096_locus`. The opening's packets: [../layouts/opening.md](../layouts/opening.md).

The plan names `101_Scene00` to `125_Scene08`; the opening has three more (`127_Scene09`, `129_Scene10`, and scene
00 is the loading picture), all listed here.

## Shared by every scene

| What | Frame-buffer use | Note |
| --- | --- | --- |
| `InitOpening` / `RunOpening` | its own double buffer `g_gsDBuff` (32-bit 640 x 224 fields at pages 0 and 70, Z24 at 140), half line from CSR's FIELD, `sceGsSwapDBuff` | [display_setup.md](display_setup.md) |
| `ClearScreen(c)` | image loads filling both frame buffers and the save buffer (page 210) with byte c | [display_setup.md](display_setup.md) |
| `CTexture::WriteFrameBuffer` | every texture a scene draws is loaded again each step into one of two places in the texture area, image and palette (and the palette of the animation frame `frame` when a texture has several): about 106 transfers a step | [palettes.md](palettes.md); not the frame buffer |
| the depth buffer | cleared as PSMZ32, drawn as PSMZ24 (one buffer: the port's `g_state_build` makes them one target) | a format trick, kept by any renderer with one depth target |
| `CEffect2D` chunks 0-3 and masks | read the active buffer or the save buffer as a texture, mid-frame | [effect2d.md](effect2d.md) |
| `g_FeedBackPCRTC` | every step: EXTWRITE 0 unless `_bPCRTCBlur` | [feedback_blur.md](feedback_blur.md) |
| 32-bit buffers over the game's 16-bit ones | the opening's buffers lie in the memory of the game's; the port gives up the game's targets when the opening's appear (`gt_get`) and the other way round after it | [display_setup.md](display_setup.md) |
| the opening's depth and save buffers over the game's texture slots | blocks 0x1180-0x22c0: after the opening the game's uploads (fonts, the title, model pages, palettes) land in memory the opening's targets still own, which the port marks stale (seen: `fx7`, [README.md](README.md#measurements)) | with handles (Step 5.1) nothing is shared |

## Each scene

| Scene (unit) | Frame-buffer use (read off the code) | Notes |
| --- | --- | --- |
| 00 (`101_Scene00`) the loading picture | none read; the vertical-blank handler (`OnHandleVSync`) swaps the buffers and sends `g_displayList` itself; brightness by vertex colour | [fades_letterbox.md](fades_letterbox.md) |
| 01 (`108_Scene01`) | the chunks with no pass set: masks only | |
| 02 (`110_Scene02`) | chunk 2, type 6: save, then the save buffer redrawn as wobbling strips (heat haze, `rand()` per frame) | [effect2d.md](effect2d.md) |
| 03 (`112_Scene03`) | chunk 3, type 5: defocus (depth of field), switched off and on with a flash | [effect2d.md](effect2d.md) |
| 04 (`115_Scene04`) | chunk 3, type 5 | |
| 05 (`118_Scene05`) | chunk 3, type 5 | |
| 06 (`120_Scene06`) the tiger | chunk 0, type 2: zoom blur of the sky (each sprite reads the buffer it draws into); **the feedback blur** (`g_SetBlurPCRTC(1)`, ALP 190, read and written back in page 210) | [effect2d.md](effect2d.md), [feedback_blur.md](feedback_blur.md) |
| 07 (`123_Scene07`) | chunk 3: type 6 at first, type 5 from cut 3; in cut 4 save at the flash and load at 110/128 every later step; **StoreImage and the grey-out** at `SC07_GRAY_TICK` | [effect2d.md](effect2d.md), [grayout.md](grayout.md) |
| 08 (`125_Scene08`) | masks only | |
| 09 (`127_Scene09`, `RenderScene` = legacy D285) | masks only | |
| 10 (`129_Scene10`) | chunk 3, type 2 (zoom blur) with `SetFade(1)` (to white) | [effect2d.md](effect2d.md) |

Sun and lens flare (`_SetDazzleSprPacket`, `_SetFlareScreenPacket`, `095_plane`): textured sprites over the screen
with ordinary textures (the flare sheet), additive: no frame-buffer read. Sword trails (`CLocus`): additive strips
without depth writes. The stage (`131_StageRender`): fogged fans. None of them reads the picture.

## Destination alpha

The plan's table says the opening is "built on ... destination alpha". Measured: the only use is the shadows'
destination alpha test ([shadows_dest_alpha.md](shadows_dest_alpha.md)); no draw blends by the destination alpha
and none uses FBA. So the opening needs a target that keeps the GS's alpha, not an offscreen target with a
separate alpha channel.

## How the port does it today

As the per-effect notes say: the opening's buffers, the save buffer and the depth buffer are host targets
(`gt_get`), textures that are a target's picture are host copies (`gtex_target`, `texture_copy`), the grey-out a
host copy and a shader mode (`g_gray`), the streamed textures known by content so the forty-odd that come back
every step are not decoded again (`gcc_take`, `tex_content`). The feedback blur is not shown.

## Replacement with the renderer

Per effect, in the notes. For the opening as a whole, beyond them: texture handles for the scenes' textures created
once (`r_texture_create` when the scene's texture manager loads them), `WriteFrameBuffer` reduced to choosing the
handle (and the palette frame of an animated one), `RunOpening`'s swap -> `r_present`. Its own timing
(`dw2_pc_opening_step`, the owed blanks) stays.
