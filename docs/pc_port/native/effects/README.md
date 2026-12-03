# Screen effects that use the picture, and the palettes: index

Native plan Step 5 preparation (docs/pc_port/NATIVE_PLAN.md section 9), lane native-effects
([../lanes/native-effects.md](../lanes/native-effects.md)). Notes only: nothing here changes how anything draws.
Each note says what the player sees, which game functions do it, which GS features it relies on, how the port does
it today (`port/src/gs_gpu.h`), and how to redo it with the renderer, pixel-identical at x1.

## Ranked by the work of the replacement (most first)

| Rank | Note | What | Work | Needs from the renderer (not in `dw2_render.h` today) |
| --- | --- | --- | --- | --- |
| 1 | [palettes.md](palettes.md) | every paletted texture: where palettes go, who reads them, which change under a texture | large | indexed textures or one texture per (pixels, palette); a palette handle in the material (`R_SET_PALETTE` names a game descriptor today) |
| 2 | [effect2d.md](effect2d.md) | the opening's frame-buffer passes: save, load, defocus (a depth of field), scale and shake (a draw reading its own target), the heat-haze strips | medium | a second target and choosing it (`r_target`), a copy of the current target at a point of the command list (`r_copy_scene_to_texture`), a target's copy as a texture in a material, the scene's depth kept during the pass |
| 3 | [display_setup.md](display_setup.md) | double buffers, fields and the half line, the picture on/off, loads into the frame | medium (mostly Step 6) | `r_present`; a 16-bit-like target (5:5:5:1, dither) as today; a filled rectangle instead of a load |
| 4 | [opening_scenes.md](opening_scenes.md) | the attract opening scene by scene; streamed textures | medium (texture handles; the effects are in the other notes) | `r_texture_update` on fixed handles (exists) |
| 5 | [feedback_blur.md](feedback_blur.md) | the stage intro's and opening scene 06's trails (display circuits) | small; **drawn since lane native-blur (2026-12-03)**, as the PS2 shows it (Daniel's decision (b) of 2026-12-02) | history textures per written-back block, mixed when a frame is finished (`display.c feedback_send`, `render_gpu.c g_feedback`; feedback_blur.md) |
| 6 | [grayout.md](grayout.md) | opening scene 07's picture draining to grey | small; **the port's shortcut differs from the game's arithmetic** | the last finished picture as a texture; a shader mode for the grey loop |
| 7 | [crystals.md](crystals.md) | the title's and mode menu's glass cubes | small | the last finished picture as a texture |
| 8 | [shadows_dest_alpha.md](shadows_dest_alpha.md) | the opening's shadows: destination alpha test | none for Step 5 (material state exists) | keeps the target's alpha with the GS's meaning |
| 9 | [fades_letterbox.md](fades_letterbox.md) | fades, flashes, letterbox, meteor, loading picture | none (ordinary blending; Step 4/6) | |

## What does not fit `dw2_render.h` as it is

`port/include/dw2_render.h` has draws (`r_draw`), materials, textures by game descriptor or RGBA, the drawing-state
words, and the record/mark bridge. The plan's section 4.1 lists passes and post-processing calls that it does not
have yet. The effects need:

1. **A copy of a target into a texture at a point of the command list** (`r_copy_scene_to_texture(handle)`):
   CEffect2D reads the picture so far, mid-frame (after the sky, after the stage, after the characters), and
   scale/shake need a fresh copy before each sprite because each sprite reads the target it draws into.
2. **The last finished picture as a texture** (crystals, grey-out): a copy at `r_present`, or the scene targets
   ping-ponged so the previous one can be sampled.
3. **Choosing the target draws go to** (`r_target`): the save buffer is a second picture-sized target. Today the
   target is chosen by the FRAME word (`r_state_word`).
4. **A material whose texture is a target's copy**, sampled in pixels of a virtual 1024 x 256 texture whose
   640 x 224 corner is the picture (the game's texel rectangles), bilinear, with the copy at the internal
   resolution.
5. **The scene's depth during a post-like pass**: the defocus is a depth of field made by the depth test of the
   copied picture's sprites against the scene's depth; it must run inside the scene pass, not after it.
6. **A post pass with a history** (`r_post`): the feedback blur's out = a x history + (1 - a) x frame, written back,
   one history per field parity in the stage intro.
7. **A shader mode for the grey loop** (n steps of the game's byte arithmetic per channel).
8. **Indexed textures and palettes** after Step 5.1 (see [palettes.md](palettes.md)).
9. Not an interface gap but a rule: `AddStripSpr` calls the game's `rand()` while building its packet; a rewrite
   keeps the calls in the same order (the tick digest).

## Measurements

US disc, 2026-12-02, scratch census build (below). **Free Mode** script, 420 s, 13,036 ticks (title, mode menu,
character select, briefing, stage intro, a battle); **attract opening**, no pad, the whole loop (3,599 steps).

| What the GS is asked to do | Free Mode | Opening | Effect |
| --- | --- | --- | --- |
| Local-to-local copies | 5,754, all `CrystalCubePkt`: frame buffer 0 or 0x500 (the shown one) to block 0x15c0, PSMCT16, at most 193 x 60 | none | [crystals.md](crystals.md) |
| A render target drawn as a texture | none | the save buffer (block 0x1a40) drawn into a frame buffer: 13,153 draw states; a frame buffer drawn into the save buffer: 1,827; **a frame buffer drawn into itself**: 2,221 (from vblank 3,170: scenes 06 and 10); 6,375 target-to-texture copies (`texture_copy`), 9 readbacks | [effect2d.md](effect2d.md) |
| StoreImage | none | one, at vblank 4,036 (scene 07): buffer 0x8c0, 640 x 224, PSMCT32 | [grayout.md](grayout.md) |
| Loads into a render target's memory | none | `ClearScreen` at the start (640 x 200 + 24, both buffers); after it `StartOpening`'s `ClearLine`: 480 one-line PSMCT16 loads into buffer 0; then the game's texture and palette uploads land in memory the opening's 32-bit targets still own (blocks 0x1180 to 0x22c0: its depth and save buffers lie over the game's texture slots) | [display_setup.md](display_setup.md), [grayout.md](grayout.md) |
| Display circuit 1 / write-back (PMODE.EN1, EXTWRITE) | the stage intro: ALP 232, EXTBUF turning through 0x15c0, 0x1e80, 0x2740, 0x3000, about 350 frames after 4 warm-up frames | scene 06: ALP 190, EXTBUF 0x1a40, 320 frames after 2 warm-up frames | [feedback_blur.md](feedback_blur.md) |
| Destination alpha (test, blend by Ad, FBA) | none | the shadows: at least 24.6 million kicks with the destination alpha test (DATM 1), no blend by Ad, no FBA (the census table filled up after the opening, so later lines are missing) | [shadows_dest_alpha.md](shadows_dest_alpha.md) |
| Paletted textures drawn with several palettes | 18 of 62, 2.2 million changes, none with a slot rewritten under it | the two streaming places | [palettes.md](palettes.md) |

`DW2_GPUSTATS` in Free Mode: 5,754 readbacks and 5,753 partial texture decodes while the title and mode menu show
(one per crystal face copy), none afterwards.

## Measuring

The census (`DW2_GSCENSUS=1`, `tools/pc_port/census_run.sh`) counts drawing kicks and transfers by kind and by the
data's source. For this lane a scratch build (on the Linux guest only; not committed) added six more kinds of line
to `gscensus.txt`, which `tools/pc_port/effects_report.py` reads:

| Line | Hook (scratch) | Counts |
| --- | --- | --- |
| `fx3` | `gs_gpu.h` `gtex_get`, when `gtex_target` finds a target | a draw's texture is a render target's picture: texture base, target, format, whether the draw goes into that same target, the draw's target |
| `fx4` / `fx9` | `gtex_get`, paletted formats | a texture (base, width, format, size) drawn with other palette entries than the last time (`fx4`: whether the same palette address was rewritten or another chosen, whether within one tick), or first drawn (`fx9`) |
| `fx5` | `gs.c` `dw2_gs_store_image` | StoreImage: base, size, format |
| `fx6` | `gs_gpu.h` `gpu_frame` | the display registers at each finished frame: PMODE, EXTWRITE, EXTBUF, EXTDATA, DISPFB1/2, SMODE2 |
| `fx7` | `gs_gpu.h` `gpu_xfer`, host to GS | a load into memory a render target owns |
| `fx8` | `gpu_xfer`, local to local | a copy: from, to, size, formats, whether the source is a target and the shown buffer |

`CENS_MAX` was raised to 65,536 for these runs (16,384 filled up in Free Mode by data address). Free Mode used
21,472 entries; the opening run filled all 65,536 (its draws are keyed by their display list's heap address), so
only lines first seen before vertical blank 7,684 are in it, which covers the whole opening (it ends near 5,110).

Runs: the US disc, Linux build of this branch at 083e1acb plus the hooks, lockstep, `DW2_NATIVE=models,stage,
clipped,effects,vu0` (2D as packets, so the census names their buffers), `DW2_TEXSURVEY=1`, `DW2_GPUSTATS=1`:
the Free Mode script `tools/pc_port/pads/us_free.txt` (title, mode menu, character select, briefing, stage intro,
a battle) and the attract opening (no pad). Run with
`sh tools/pc_port/census_run.sh TAG SECONDS "ENV"` (`PAD=none` for the opening; two runs at once need two `LIN`
folders: the game writes `gscensus.txt` into its working folder), then
`python3 tools/pc_port/effects_report.py $OUT/cen/TAG --elf $LIN/dw2-us`.

In the notes, "seen running" means a line of these runs; "read off the code" means not seen in them.
