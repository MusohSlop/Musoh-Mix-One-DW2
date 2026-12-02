# Lane native-effects: Step 5 preparation (screen effects and palettes)

Read first: docs/pc_port/native/lanes/README.md (rules, the build guest, its lock and load cap), NATIVE_PLAN.md
sections 3 and 9 (Step 5), docs/pc_port/native/render.md, the layouts lane's notes in
docs/pc_port/native/layouts/ (index.md, frame_display.md, feffect2d.md, grayout.md, fade_screen.md, menus.md,
opening.md, texture_upload.md).

## Goal

Notes only: no change to how anything draws.

1. **One note per screen effect that uses the picture as an input**, in `docs/pc_port/native/effects/<effect>.md`:
   what the player sees (with when and where it appears), which game functions do it, which GS features it relies on
   (local-to-local copies, a frame buffer read as a texture, privileged registers such as PMODE/DISPFB/EXTBUF,
   StoreImage, destination alpha, a palette changed under a texture, the half-line offset), and how to redo it with
   the renderer: `r_copy_scene_to_texture`, a post pass, an offscreen target, at the internal resolution and
   pixel-identical at x1. At least: the feedback blur (`SetFeedBack`, `StopFeedBack`, `g_FeedBackPCRTC`,
   `g_SetBlurPCRTC`), the title and mode-menu crystals, every `CEffect2D` pass (save, load, defocus, scale, shake,
   after-images), the grey-out (`154_GrayOut`), the fades and the letterbox, the display set-up (double buffer,
   `sceGsSetHalfOffset`, `SetGraphicMode`), and every opening scene's use of the frame buffer (`101_Scene00` to
   `125_Scene08`, `RunOpening`).
2. **How the port does each today** (`port/src/gs_gpu.h`: targets, `gtex_target`, `texture_copy`, the grey-out path,
   feedback): read it, describe it in the note, so the native version can be checked against it. Do not edit it.
3. **Palettes**: where each is uploaded (`LoadClut0*`, `load_tim_clut_to_adr`, the 8x2 pieces into the shared area),
   which textures read it, and which change under a texture already drawn in the same frame or tick
   (`DW2_TEXSURVEY=1`, and a count added in a scratch build if needed). Note per case whether "re-upload on change"
   or "8-bit texture plus palette lookup in the shader" fits.
4. Use the census (`DW2_GSCENSUS=sender`, `tools/pc_port/census_report.py`, `tools/pc_port/census_run.sh`) and the
   opening (attract loop, no pad) as the measurements; mark in each note what was seen running and what was read
   off the code only.
5. An index `docs/pc_port/native/effects/README.md` ranked by how much work each replacement is.

## Files

May edit: `docs/pc_port/native/effects/**`, new read-only analysis tools under `tools/pc_port/`. A scratch build with
extra logging is fine on the guest, but no code change is committed. Must not edit any code, and in particular not
`port/src/gs.c`, `gs_gpu.h`, `render.c`, `render_pk.c`, `dmac.c`, `vu.c`, `native_*.c`, `port/include/dw2_render.h`.

## Exit test

A note for every effect listed in 1 plus any the census finds, each with its replacement; the palette list of 3;
the index.

## Hand-back

Commits on `native-effects`, this file's State updated, a short entry in NATIVE_PLAN.md Progress (on the branch;
main merges), and a final message to main: the index's top entries and anything that does not fit the renderer
interface as it is (`port/include/dw2_render.h`).

## State

- 2026-12-02: lane opened by main. Nothing done yet.

## Log
