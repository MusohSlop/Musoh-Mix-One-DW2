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

- 2026-12-01: lane opened by main. Nothing done yet.

## Log
