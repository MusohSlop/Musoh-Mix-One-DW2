# Textures by the game's names: the texture table (Step 5, game side)

Native plan section 9.1 and the Step 5 decisions in its Progress (lane native-textures,
[lanes/native-textures.md](lanes/native-textures.md)). Code: `port/src/texstore.c` (the table), `port/src/gs_gpu.h`
(`tn_*`: where a decode takes its texels), `include/dw2_texload.h` (what the loaders call), `port/src/render.c`
(`r_texture_create` and its versions).

## What the player sees

Nothing new: every texture is the same pixels as before. What changed is where they come from: from what the
game's loaders handed over when they loaded, not from the GS model's 4 MB of memory.

## The loaders (under the PC guard)

Every texture and palette the game draws with is put in place by one of these, which now also hand their texels to
the table (`DW2_TEXTURE_LOAD`, `DW2_TEXTURE_SOURCE`), with the same base, width, format, place and size they give
the GS:

| Loader | Unit | What |
| --- | --- | --- |
| `LoadPixel`, `LoadTim2Img` | `005_texture`, legacy slot C311 | a TIM / TIM2 image into texture slot n at x, y (`load_tim`, `load_tim2`, the HUD sheet, menus, title, stage title, the effects) |
| `LoadPixelToAdr`, `LoadTim2ImgToAdr` | `005_texture` | an image at an address the caller took (`init_model_texture*`, `load_stage_texture`, `load_tis_file*`, `gFreeTexBuff`) |
| `LoadClut0`, `LoadClut0ToAdr`, `LoadTim2Clt` | `005_texture` | palettes, in 8 x 2 tiles (the GS's CSM1 layout for 256 colours) or whole, into palette slot n or an address (`load_color*`, `load_tim_clut_to_adr`) |
| `KanjiLoadUV` (Japan), `PutKanji` (Japan) | `044_kanji` | a glyph into its 24 x 24 cell of the font page, while text is on screen |
| `CTexture::WriteFrameBuffer` (also through `WriteFrameBufferImmediate`) | `182_TextureManager` | the opening's textures, each with its mip levels and palette frame, streamed into two places of GS memory every step, as display-list transfers |

The other loaders (`load_tim`, `load_color`, `load_color_to_adr`, `init_model_texture`, `init_model_texture2`,
`load_stage_texture`, `load_tis_file*`, `read_mainsprt`, `KPutsTexPalInit`, `setup_loat_tex`, `InitWeaponTexture`, the
screens' `*_ReadData`) all load through those, so they need no change. The loaders still send the transfer to the GS:
it is what says where, in the order of a frame's stream, the new texels take effect, and the GS model's memory
still serves the pictures of render targets until the effects work (`r_copy_scene_to_texture`).

## The table: from the TEX0 the game computes to the texels (the documented exception)

The game names a texture by a TEX0 word, in its packets and in its data files (model, stage and effect files keep
TEX0 words; the 2D builders compute them: the HUD's `(sprt_tex0 & 0xfff8001fffffffff) | ((gulClutData[80 + n] >> 6)
<< 37)`). Those words and their arithmetic stay: changing them to handles would change the layout of the game's
files and of some 76 units' packets for no pixel. Instead the table answers the names:

- **Texels by block, per format.** A load is written into the table under the block address it was sent to and its
  format, each texel in the block the GS's block order puts it in (`block_of`: page, then the block's place in the
  page, the tables `block32` / `block16`; the texel's place inside its block). A draw's texture (TBP0, TBW, PSM) is
  read by the same rule: so a texture named at a block inside a slot (a model page, a piece of a sprite sheet, a
  font cell) finds exactly the texels the game counted on, whatever width it is read with.
- **Palettes the same way.** A palette (CBP, CPSM) is read where the GS reads it: 16 entries as 8 x 2, 256 as
  16 x 16 with index bits 3 and 4 swapped, the 4-bit ones' CSA placing them in the palette buffer, 16-bit entries
  kept raw (TEXA applies when a texel is read): `tn_palette`.
- **Nothing across formats.** A block keeps the format it was loaded in (`owner`). A block that held another
  format becomes this one's once loads of this format have written all its texels (a mask per block: a 256-colour
  palette comes in sixteen 8 x 2 tiles); until then the texels this format's loads wrote are read, and only those.
  A texel of a texture that lies under another format's load (the stage title keeps its font's palettes in the
  first rows of the font's own slot; a rectangle that reaches past its image into the next slot) is not the
  texture's: it reads 0, counted (`with texels under another format's load`) and logged once per TEX0. A block
  something else than a loader wrote (a copy of the picture into a texture: the crystals; a target's picture read
  back into GS memory: `gt_download`; a frame buffer's lines, the grey picture) is a picture's: a texture or palette
  that reads one is a target's picture and comes from the GS model, counted and logged once per TEX0
  (`textures: from the GS model (...)`).
- **In the stream's order.** A load is written into the table when the stream reaches the transfer the game sends
  with it (`tn_xfer`, from `gpu_xfer`): draws still queued from before keep what the slot held then (the opening
  streams forty textures through two places a step, the font page changes while text is shown). A loader that
  waits for its transfer is matched to the next transfer of its place, format, position and size. A display list's
  load (the opening's `CTexture::WriteFrameBuffer`) names its texels in its own transfer instead: the source's
  number in TRXREG bits 12-31, which the GS does not read (`DW2_TEXTURE_SOURCE`, `dw2_texture_source`); matched
  by order those went astray (lists built and not all sent, a texture's transfer set-up written again before the
  stream read it).
- **Content.** Each block knows which load wrote it (`bid`); a texture made from the same loads in the same blocks is
  known again (`tn_content`): the opening's streamed textures are decoded once, as the GS model's content hash did.

## Textures made from pixels

`r_texture_create(w, h, rgba)`, `r_texture_update`, `r_texture_free` (render.c): a handle whose pixels are versions;
a draw names the version current when it is recorded. During the packet period a version plays through the GS
thread with a TEX0 word no game texture has (TBP0 0x3fff with CSM 1, the version in CBP and CSA:
`dw2_render_texture_word`), and gs_gpu.h decodes it from the version (`r_pixels_get`). No game code makes one yet.

## Measuring

`DW2_TEXNATIVE=check` decodes every texture both ways (the table, and the GS model's memory and palette buffer) and
logs the TEX0s whose texels or palette differ; `=0` takes every texture from the GS model as before; on by default.
Every 1800 frames the log has a line `textures: decodes from the table ..., from the GS model: target pictures ...`.

## What still comes from the GS model (the target pictures), and the exceptions

Seen in the five releases' Free Mode runs and the opening (log lines `textures: from the GS model ...`):

| TEX0 (base, format) | What | Why |
| --- | --- | --- |
| 0x15c0, 16-bit, width 10 | the title's and mode menu's crystals: the screen copied into a texture before each face | a local copy (a target's picture): effects/crystals.md |
| 0x1ac0, 0x1fc0, 8-bit (the opening's demo) | textures in blocks a render target's picture was read back into | a target's picture |

CEffect2D's frame-buffer passes and the grey-out never decode from GS memory: the host copies a target into a
texture (`gtex_target`, `texture_copy`), and the grey-out draws its own copy (`g_gray`). These go with the effects
work (`r_copy_scene_to_texture`, effects/README.md).

Texels read as 0 because they lie under another format's load (the pictures identical with them):

| TEX0 (base, format) | Release | What |
| --- | --- | --- |
| 0x3f00, 4-bit, width 8, palettes 0x3f00 / 0x3f01 | all | the stage title's font: its palettes are loaded into the first rows of its own slot (`STGTL_ReadData`) |
| 0x3c80, 0x3d00, 4-bit, width 4; 0x3e80, 8-bit | all | item messages and the map: rectangles that reach into the next slot |
| 0x2f40, 0x2f7c, 4-bit, width 1 | US | small effect textures reaching past their image |
| 0x12c0, 4-bit, width 12 | EU, FR, DE | the HUD sheet (PAL layout) reaching into its palettes |

## Results (2026-12-02, Linux build, lockstep)

- US Free Mode against main's baseline c0d440c8: every tick equal, 30 of 30 frames identical, the table on.
- `DW2_TEXNATIVE=check`: Free Mode 20.2 million texels and 22.1 million palette entries, the opening 4.1 million and
  10.8 million: none differ from the GS model.
- EU, FR, DE, JP Free Mode: the same simulation and 30 of 30 frames identical with the table on and off.
- The opening by tick: not repeatable when the GS thread's timing differs (RunOpening's catch-up counts real-time
  blanks, docs/pc_port/native/lanes/native-textures.md); with that catch-up off in a measurement build, see the
  lane's Log.
