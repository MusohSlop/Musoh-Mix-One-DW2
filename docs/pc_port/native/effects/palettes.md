# Palettes: where they are uploaded, which textures read them, which change under a texture

Native plan Step 5.1 item 3. Units `005_texture` (`init_texture_buffer`, `LoadClut0`, `LoadClut0ToAdr`,
`LoadTim2Clt`, `load_color`, `load_color_to_adr`, `load_tim_clut_to_adr`, `load_tim`), their callers, and the
opening's `182_TextureManager` (`CTexture::WriteFrameBuffer`). Layout of the slot tables:
[../layouts/texture_upload.md](../layouts/texture_upload.md).

## Where palettes go (read off the code)

- **The palette slots** `gulClutData` (`main_gulClutData[720]`, `ending_gulClutData[296]`), laid out once by
  `init_texture_buffer`: in US/Japan first in the unused rows of the frame buffers' last pages (per 64-pixel
  column, 8 slots of 16 x 16 entries, then 16 of 8 x 2), then 320 slots of 16 x 16 after the third buffer, then 8 of
  16 x 16 and 32 of 8 x 2 in PSMCT32; all others PSMCT16 (16-bit colours). Europe: 80 + 160 + 40 + 80 + 208 slots
  after three PAL buffers. A 16 x 16 slot holds a 256-colour palette, an 8 x 2 slot a 16-colour one.
- **Uploads**: `LoadClut0` / `LoadClut0ToAdr` (from a TIM's CLUT block: each of its palettes into the next slot,
  as one 8 x 2 tile for 16 colours or sixteen 8 x 2 tiles at (i % 2) x 8, (i / 2) x 2 for 256: the GS's CSM1
  layout); `LoadTim2Clt` (TIM2); `load_color` / `load_color_to_adr` (a palette file into slot n, or into the next
  free texture memory: `gFreeTexBuff`); `load_tim_clut_to_adr` (the stage: image and palette placed one after the
  other). Every upload is a host-to-GS image transfer through `LoadImageEnv` at a screen's set-up; the result is
  the TEX0 bits CBP, CPSM, CSA, CLD that the caller ORs into the texture's TEX0.
- **Callers** (by unit, read off the code): the HUD sprite sheet's palettes from slot 80 on (`read_mainsprt`, the
  pattern `(gulClutData[80 + n] >> 6) << 37` in `GDISP_*`, `KCNT_*`, `TDSP_*`, `MKNJ_*`, `IMES_*`, `EINF_*`,
  `SMES_*`, the minimap); the font's (`KPutsTexPalInit`: slot 0x460, 280 palettes of `knjpal.clt`); the weapon
  trails' 241-245 (`InitWeaponTexture`); the effects' (`setup_loat_tex`); the models' (`init_model_texture2`,
  `load_color_to_adr` into free texture memory); the title, stage title, game over, messages (`*_ReadData`,
  `GOVER_*`, `SMES_Read*`); the stage (`load_stage_texture`, `load_tis_file*`).
- **The opening** (`CTexture::WriteFrameBuffer`): each texture's palette is sent with its image, every step, into
  one of two places in GS memory; a texture with several palettes (`clutCount > 1`) sends the one of animation
  frame `frame`.

The GS's own rule matters for "changes under a texture": a draw does not read palette memory but the GS's
**palette buffer**, loaded from memory when TEX0 is written with CLD set (the game uses CLD 4: load when CBP
changes). The port models that buffer (`gs.c` `load_clut`, `gs.clut[]`) and keys its decoded textures by a hash of
the entries the texture reads (`clut_hash`).

## Which textures read which, and what changes (seen running)

The lane's census (`fx4`/`fx9`, README "Measuring"): for every paletted texture (base, width, format, size) drawn,
the palettes it was drawn with; a change is a draw with other entries than that texture's previous draw. US, Free
Mode script (title to a battle, 13,036 ticks):

| Texture (block, format, width) | Seen from | Palettes | Changes | Of them within one tick | What (by source and time) |
| --- | --- | ---: | ---: | ---: | --- |
| 0x16c0, 8-bit, 256 | char. select on | 28 | 689,778 | 686,219 | model texture pages: the same pixels with each officer's palette (character select's 28 models, then the battle's units) |
| 0x18c0, 8-bit, 256 | char. select on | 28 | 544,765 | 541,662 | the same |
| 0x15c0, 8-bit, 256 | char. select on | 4 | 258,543 | 254,458 | the same (slot 3) |
| 0x11c0, 4-bit, 1024 | title on | 33 | 193,566 | 184,080 | the HUD sprite sheet, palette 80 + n per gauge, digit, name plate, map marker (`MKNJ_NamePkt`, `GdPlPkt`, `GdMrPkt`, `KCntPkt`, `compass`, `group_buff`) |
| 0x17c0, 0x1cc0, 0x1bc0, 0x19c0, 0x1ac0, 8-bit, 256 | char. select on | 20, 8, 12, 4, 4 | 150,925 ... 21,137 | nearly all | model pages |
| 0x13c0, 4-bit, 1024 | title on | 2 | 57,096 | 57,096 | the text printer's font page (`kc`): two colours |
| 0x28c0, 0x21c0, 0x2e40, 0x2dc0, 8-bit, 256 | battle | 4, 4, 3, 2 | 27,570 ... 422 | most | battle unit pages |
| 0x22c0, 8-bit, 256 | mode menu | 5 | 24,390 | 23,848 | the crystals' mode-name plates (`CrystalPlatePkt`) |
| 0x3f00, 4-bit, 512; 0x3d00, 0x1340, 4-bit | stage intro, battle | 2, 2, 3 | 703, 112, 2 | half | stage title, item messages (`pt.93`), the map |
| 44 others | | 1 | 0 | | title picture, PRESS START, stage, items, effects |

62 paletted textures, 18 drawn with more than one palette, about 2.2 million changes in 13,000 ticks, 98.7% of them
between two draws of the same tick. **In no case did a palette slot's contents change while a texture used it**
(every change is a draw choosing another slot: another CBP), so in the game proper nothing is "re-uploaded under
a texture". The palette slots are written only at a screen's set-up.

The attract opening (whole loop): 10 paletted textures; the two streaming places (8-bit at blocks 0x3900 and
0x3c72, palettes at 0x3fe4 and 0x3fe8) get another texture's image **and** palette every few draws (about 129,000
changes in the 3,600 steps): that is the streaming of [opening_scenes.md](opening_scenes.md), not a palette
animation of one texture. Whether any of the opening's textures has several palette frames (`clutCount > 1`)
cannot be told from GS addresses (the same places serve every texture); it needs a count by texture identity
(the `CTexture` pointer) in a scratch build: not done.

`DW2_TEXSURVEY=1` in the same run: 88 textures drawn where an upload of their format and width started, 137 inside
an upload (the sprite sheets' sub-images and the model pages), none read in another format than written;
palettes: 82 at an upload's base, 142 inside one (the 8 x 2 pieces of a shared upload, named by the block they lie
in).

## Re-upload on change, or 8-bit texture plus palette lookup

| Case | Fits |
| --- | --- |
| Model pages (one 8-bit page, up to 28 palettes, switched many times a tick) | **8-bit texture + palette lookup in the shader**: one index texture per page and one palette row per slot; switching a palette is a material field. One RGBA texture per (page, palette) pair also works (at most 28 x 256 x 256 x 4 = 7 MB per page) and is what the port's cache does today; re-uploading on change would mean 50,000 uploads a tick. |
| HUD sheet (4-bit 1024 x 256, 33 palettes) and font (2) | either; the lookup keeps one texture; pairs cost 33 x 1 MB |
| Single-palette textures (44) | decode to RGBA at load (`r_texture_create`), no palette left |
| Opening streamed textures | decode each `CTexture` once with its palette (and each palette frame if animated) to RGBA handles; `WriteFrameBuffer` chooses the handle |

**Decided (agent):** recommend the palette lookup for paletted textures drawn with several palettes (the model
pages, the HUD sheet, the font), RGBA at load for the rest, because the switching happens tens of thousands of
times a tick and the lookup needs no per-pair textures; it also keeps the GS's index-to-colour rule (CSM1's swapped
index bits 3 and 4 for 256 colours, CSA for 16) in one place, the palette row's upload.

Pixel identity: the lookup must reproduce the port's decode exactly: 16-bit palette entries expanded as
`c16to32` with TEXA (TA0, TA1, AEM) applied when the texel is read (the port keeps 16-bit entries raw, `clut16`),
CSA for 4-bit textures, and bilinear filtering on the looked-up colours (not on the indices), which a shader must
do by hand (four lookups).

## How the port does it today

`gs.c` `load_clut` fills the palette buffer `gs.clut[512]` from GS memory at each TEX0 with a load bit (skipping a
load identical to the last with no transfer between); `clut_hash` hashes the entries a format reads;
`gs_gpu.h` `gtex_get` keys a host texture by TEX0 (without CBP when paletted), TEXA and that hash, so each
(pixels, palette) pair is decoded once to RGBA and kept (`gtc`, 256 entries, and `gcc` by content for the
opening's streaming).

Work: large: every paletted draw (models, HUD, text, menus, the opening) changes its texture reference, and the
renderer needs indexed textures and palettes (`dw2_render.h` has `R_SET_PALETTE` naming a game descriptor only).
