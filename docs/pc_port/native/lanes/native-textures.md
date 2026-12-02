# Lane native-textures: Step 5's game side (textures decoded at load, named by handle)

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 3 and 9 and its Progress status block
(the Step 5 decisions: "how Step 5 takes textures off GS memory", the measurement, and "Tried 2026-12-02, and why
the store is not the way"), docs/pc_port/native/render.md, port/include/dw2_render.h,
docs/pc_port/native/layouts/texture_upload.md, hud.md, kanji_text.md, unit_slot.md, opening.md,
docs/pc_port/native/effects/palettes.md and README.md.

## Goal

Today a texture is bytes the game uploads into the GS memory model (`port/src/gs.c`'s `vram`), and a draw names it
by a TEX0 word (base, width, format, palette base); `gs_gpu.h` decodes it from that memory with the palette the GS
model loaded. The GS memory model goes when:

1. **The renderer's side** (`render.c`, `dw2_render.h`, `gs_gpu.h`'s texture cache): `r_texture_create` /
   `r_texture_update` / `r_texture_free` really make host textures from decoded RGBA, and a material can name such a
   handle (with a palette handle where a texture is drawn with several palettes: effects/palettes.md; decoding per
   texture and palette on the CPU, as the port does now, keeps the pixels; a shader lookup would not: see the
   decision in the plan).
2. **The game's side** (under the PC guard): the loaders (`005_texture`'s LoadPixel*, LoadClut0*, LoadTim2*,
   load_tim, load_color*, init_model_texture*, the stage's load_stage_texture/load_tis_file*, the font's
   KanjiLoadUV/PutKanji, the opening's CTexture::WriteFrameBuffer) decode each texture and palette at load into
   handles; every user that composes a TEX0 (the model and stage TEX0s, the HUD's `(gulClutData[80 + n] >> 6) <<
   37`, the font, the effects, the opening) gets the handle instead, through a table from the TEX0 the game computes
   to the handle where the arithmetic cannot change (record that table as a documented exception, as the plan says).
3. Measure with `DW2_TEXSTORE=check` (port/src/texstore.c, its texel comparison) or a new check that holds each new
   decode to the GS model's texels; the textures that are a target's picture (crystals, CEffect2D, the grey-out) stay
   on the model until the effects work (`r_copy_scene_to_texture`), listed.
4. Exit test: US Free Mode against main's stored baseline: every tick equal and 30 of 30 frames identical, with the
   new path on; the opening's frames identical against the base; EU, FR, DE, JP Free Mode frames identical; no
   texture or palette read from `vram` but the listed target pictures (a counter); every edited game unit matching
   the PS2 in five releases.

## Files

For this lane's run, **native-textures owns** `port/src/render.c`, `port/include/dw2_render.h`, `port/src/gs_gpu.h`,
`port/src/texstore.c`, the host's texture code in `port/host_windows/vk.c` if needed, and the game's texture loaders
and TEX0 users of item 2 (AGENTS.md says so). Must not edit: `port/src/gs.c`, `dmac.c`, `vu.c`, `render_pk.c`,
`platform.c` (main's), `native_stage.c`, `native_model.c` and the C++ scene units (lane native-scenes's for its run).
Need a change in gs.c (where `vram` lives)? Say exactly what in the brief's Log and the hand-back; prefer hooks in
gs_gpu.h, which gs.c includes.

## Hand-back

Commits on `native-textures` (merge main before the final A/B), this file's State updated, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message to main: what no longer reads `vram`, the results, what gs.c can
lose.

## State

- 2026-12-02: lane opened by main.
- 2026-12-02: handed back. Done: the texture table (`port/src/texstore.c`) and its use in `gs_gpu.h` (`tn_*`), the
  loaders' hand-over under the PC guard (`include/dw2_texload.h`: LoadPixel, LoadPixelToAdr, LoadTim2ImgToAdr,
  LoadTim2Img (legacy C311), LoadClut0, LoadClut0ToAdr, LoadTim2Clt, KanjiLoadUV and PutKanji (Japan),
  CTexture::WriteFrameBuffer), `r_texture_create/update/free` with versions (render.c), `DW2_TEXNATIVE` (on by
  default; `=check`, `=0`). Notes: docs/pc_port/native/textures.md. Not done (later work, not this lane's exit):
  the target pictures (crystals, CEffect2D, grey-out) still read GS memory (effects work, `r_copy_scene_to_texture`);
  gs.c's palette buffer (`load_clut`) still runs at every TEX0 (main's file); `r_texture_create` has no caller in
  the game yet (compiled for Linux and Windows, not exercised); the opening by tick follows real time (proposal
  below).

## Log

- Decided (agent): the game's TEX0 users keep their arithmetic, and the table answers the TEX0 they compute, because
  the game names textures by TEX0 in its data files (models, stages, effects) and in some 76 units' packets; handles
  there would change file and packet layouts for no pixel, while the table gives every draw the loader's texels
  under the name the game already computes (the documented exception of the brief, for all users). Main's Step 6
  command list can turn a TEX0 into a handle at the one place it reads it (`r_texture_game`).
- Decided (agent): the table keeps texels per format by GS block (`block_of`: page, block order, place in the block)
  because the game names textures inside its slots by block (model pages, sprite-sheet pieces, palettes at
  `80 + n`, font cells): reading them by the game's block arithmetic is exact for any width, where the earlier store
  of surfaces by width placed them by translation (15,000 texels off). Nothing is translated across formats: a block
  loaded in one format and read in another, or written by anything but a loader, makes that texture the GS model's
  (logged once per TEX0).
- Decided (agent): the loaders keep sending their transfers to the GS. The transfer is what places a load in the
  frame's order (the font page changes while text is on screen, the opening streams forty textures through two
  places a step), and the GS model's memory still serves the target pictures (crystals, CEffect2D, grey-out) until
  the effects work. A waiting loader's load is matched to the next transfer of its place and size; the opening's
  display-list loads name their texels in their own transfer (TRXREG bits 12-31, unused by the GS), because matched
  by order they went astray (first check run: lists built and not all sent, transfer set-ups written again before
  the stream read them: 57 million of 59 million checked texels wrong in the opening).
- Decided (agent): palettes stay decoded with the texture on the CPU (Daniel's pixel-identical decision and the
  plan's Step 5 decision); a material can name a texture made from pixels (`r_texture_create`) but not a palette
  handle: the game's paletted textures come through their TEX0 (CBP), and no code makes indexed textures by handle.
- 2026-12-02, first check run (US, Free Mode, lockstep, `DW2_TEXNATIVE=check`): 15.2 million texels and 4.4 million
  palette entries checked, none different. Found: palettes the table could not answer: 16 x 16 palettes loaded in
  sixteen 8 x 2 tiles into blocks that had held another format (the models' palettes in free texture memory):
  each tile alone fills no block. Fixed: a block becomes a format's when loads of that format have written all its
  texels (a mask per block).
- verify5 (the 10 wave units and legacy C311): all match in all five releases but KanjiLoadUV in EU, FR, DE, which
  fails the same at the base (checked: the PAL releases have the US version there; the edit is in the Japanese one).
- 2026-12-02, second and third check runs: the opening's list loads now name their texels in their transfer:
  nothing differs (4.1 million texels, 10.8 million palette entries). Free Mode: palettes in blocks another format
  held (the stage title's font palettes in the font's own slot) read texel by texel (what this format's loads wrote
  since); 20.2 million texels and 22.1 million palette entries, none differ.
- Decided (agent): a texel of a texture that lies under another format's load reads 0 ("not the texture's"),
  counted and logged per TEX0, instead of reading GS memory, because translating it would mean the GS's byte layout
  across formats (the model again), and those texels are not the texture's: the stage title's font slot keeps its
  palettes in its first rows, and a few TEX0s (3c80, 3d00, 3e80, 2f40, 2f7c in US Free Mode) reach into the next
  slot. Checked by the pictures: Free Mode 30 of 30 frames identical with them (US), the other releases below.
- Decided (agent): a block a render target's picture was read back into (`gt_download`) or a copy wrote is a
  picture's (`pic`): a texture or palette reading one comes from the GS model as a target's picture; otherwise a
  texture lying in a target's blocks (the opening's targets lie over the game's texture slots) is the table's.
- Found: the table's palette was looked up at every drawing state with a paletted texture (256 entries each); with
  the guest loaded (load 22-27) the GS thread then fell behind and `dw2_dma_settle`'s one-second limit fired in an
  EU run, whose simulation then differed from tick 7,190 (the run with the table off had the same message; frames 30
  of 30 identical). Fixed: palettes kept until the table changes (`tn_clut_hash`'s cache).
- US Free Mode, the table on (no check) against main's baseline c0d440c8: every tick equal (12,232 compared, the run
  slower under load), 30 of 30 frames identical; from the GS model only the crystals' copied texture.
- EU, FR, DE, JP Free Mode (lockstep, region_run.sh, 9,000 ticks), the table on against the same build with
  `DW2_TEXNATIVE=0` (a13b4109): all four the same simulation and 30 of 30 frames identical. From the GS model only
  the crystals' copied texture; texels under another format's load (read 0) in the HUD sheet at 12c0 (EU) and the
  TEX0s listed for the US.
- Found: the opening is not repeatable by tick when the GS thread's timing differs. `RunOpening` (PC guard) takes
  a step without its picture for each vertical blank a picture overran, and in lockstep the blanks of its first step
  (0.58 s: the scene's loads) are real time: 48 such steps with the table off, 50 with it on (DW2_OPENINGLOG), the
  random seed differs from tick 979 and the scenes follow it. Two runs with the table off matched (similar timing).
  Written texel by texel the table had also made the GS thread slower in the opening (a hundred loads a step);
  now block by block, and a load already in place is skipped. Proposal for main or native-scenes: no catch-up under
  `DW2_LOCKSTEP` (the steps then follow the ticks), which a measurement build here does (below).
- The opening, measured in a build with RunOpening's catch-up off (`pcBlanksOwed` not counted; a scratch change on
  the guest, not committed): with the table on and off run side by side, the same simulation (8,785 ticks) and 30
  of 30 frames identical. Two runs with the table off at different times differed (8 of 30), two with it on too (13
  of 30): beyond the catch-up the opening by tick still follows real time somewhere (the grey-out's extra blank,
  the first step's loads); comparisons of the opening must run side by side. With the catch-up (the committed
  code), side by side the table on and off differ from tick 979 (48 and 50 steps without picture).
- US Free Mode at 0def2e7e (loads block by block) against main's baseline c0d440c8: every tick equal (all 12,826),
  30 of 30 frames identical.
- Final (0def2e7e's code; Linux builds of all five releases): US Free Mode against main's baseline c0d440c8 every
  tick equal (all 12,826) and 30 of 30 frames identical; EU, FR, DE, JP Free Mode (9,000 ticks), the table on
  against `DW2_TEXNATIVE=0` side by side: the same simulation and 30 of 30 frames identical in all four; in all
  five, from the GS model only the crystals' copied texture (0x15c0). The Windows host builds (not run: Defender).
