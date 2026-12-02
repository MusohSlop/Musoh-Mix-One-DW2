# Lane native-layouts: the structures of the packet builders (to shorten Step 6)

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 3 (rule 8), 9 (Step 5) and 10 (Step 6),
docs/pc_port/native/render.md.

## Goal

Step 6 rewrites every game routine that still builds drawing packets so that it calls the renderer
(`port/include/dw2_render.h`) directly. Most of those routines reach into structures by raw offset
(`M2C_FIELD(arg0, ..., 0x1C)`, `*(int *)(p + 0x40)`), so each rewrite starts by recovering the layout. This lane
recovers them ahead of time.

1. Rank the packet builders by traffic: the census (`DW2_GSCENSUS=sender`, `tools/pc_port/census_report.py`) on
   the US Free Mode run and the opening, with every native family on (the default). What still arrives as packets
   is the list: the double-buffer set-up (`gDBuff`), `Brief_stgenv`, the texture uploads (`LoadImageEnv`), the
   opening's heap packets, `g_gsDBuff`, `g_sprite`, the feedback and grey-out effects, the 2D sprite and font
   builders, and the game-side callers of `sceGsSetDef*`, `sceGsPut*`, `sceGsExec*`, `sceVif1Pk*`, `sceGifPk*`,
   `sceDma*`.
2. For each builder (most traffic first): the structures it reads and writes, each field's offset, type and
   meaning, where it is filled, which other routines use it, and the packet it produces (GIF tags, registers,
   what each register value comes from). Name the drawing intent: "a sprite at x,y with texture t", not "writes
   0x1000000000008001".
3. One note per family in `docs/pc_port/native/layouts/<family>.md`, plus an index there ranked by traffic.
4. Where a name is certain, it may also go into a header under the PC guard only if that makes no change to any
   PS2 build; otherwise notes only.

## Files

May edit: `docs/pc_port/native/layouts/**`. May run anything on the guest under its lock. Must not edit code
(game sources, port files, tools) except new read-only analysis scripts under `tools/pc_port/` if useful.

## Exit test

An index of every packet builder the census lists, each with a layout note that a Step 6 rewrite can start from
without reading the assembly again; spot-checked against the running game where a field's meaning is a guess
(say how in the note).

## Hand-back

Commits on `native-layouts`, this file's State section updated, a final message to main with the index's top
entries and anything surprising (a structure shared between families, a packet patched after it is queued).

## State

- 2026-12-01: lane opened by main.
- 2026-12-01 (lane): done. `docs/pc_port/native/layouts/index.md` ranks every builder the census names (Free Mode run
  with `2d` off, by buffer; the opening with every family on) and links one note per family: frame_display,
  texture_upload, stage_env, hud, kanji_text, effects_2d, minimap, fade_screen, briefing, menus, unit_slot,
  inline_blocks, opening, feffect2d, grayout. Spot-checks with `tools/pc_port/mem_peek.py` in the index. Tools:
  `tools/pc_port/census_run.sh` (a census run without frames), `tools/pc_port/mem_peek.py` (reads game variables of
  a running Linux build at given ticks through /proc/PID/mem; the guest has `ptrace_scope` 0). Left: notes read off
  the code only for the builders that drew nothing in the measured runs (enemy gauge, clock, combo, item pop-ups,
  stop and demo messages, stage clear, ending, yes/no, aiming marker, event effects); the opening's remaining packet
  kinds are attributed by shape, not by address; the other four releases were not run (the layouts' region
  differences are taken from the headers' region macros).

## Log

- Found (agent): a US Free Mode run of the build at 3cf39e16 with `DW2_GSCENSUS=sender` and every native family on
  shows one source only, the renderer (256.8 million kicks, 18,713 transfers, 13,015 ticks): no packet reaches the
  GS model any more in Free Mode. The ranking of the builders is therefore taken from a run with `2d` off
  (`DW2_GSCENSUS=1`, by the data's address), where each 2D packet is counted under its buffer's symbol.
- Decided (agent): `tools/pc_port/guest.sh` at the branch point split the key path; main fixed it (3e0b5a87,
  f2681c81, cherry-picked here) because ssh reads a known-hosts path with a space as two files.
- Found (agent): with `2d` off the Free Mode census names 24 builder buffers; the text printer (`kc`, 6.7 million
  kicks) and the map (`map_buff`, `group_buff`, 8.3 million) lead. The opening is the only place where packets still
  reach the GS model with every family on: `RunOpening`'s display lists, 658,743 kicks and 383,334 image transfers
  (every texture of a scene sent again each step).
- Decided (agent): the spot-checks read game memory from outside the process (`mem_peek.py`, SIGSTOP and
  /proc/PID/mem) because the port's own `DW2_PEEK` needs `dlsym`, and the Linux build exports no symbols; no code
  change was needed. Its output stays on the guest (game memory), only the conclusions are in the notes.
- Found (agent): `renew_zbuffer_mini` has no caller in the US program; `draw_briefing_stage` writes the same
  reference to `Brief_stgenv` itself (objdump of the Linux build).
