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

- 2026-12-02: lane opened by main. Nothing done yet.

## Log
