# Lane native-initwords: no VIF code or GIF tag built on the PC (section 1 item 1, the game side)

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 1 (item 1), 10 (Step 6) and 15 and its
Progress status block, AGENTS.md's last section, docs/pc_port/native/lanes/native-lists.md (its State "Left" and its
Log: the list this lane starts from, and how it decided which words nothing reads), native-libs.md (the per-frame
builders it converted), docs/pc_port/native/layouts/index.md ("how a builder records under the PC guard").

## Where things stand (main, 2026-12-03)

Section 1 item 1 of the native plan's definition of done: "No DMA chain, VIF code or GIF tag is built or read at run
time." The game no longer sends packets (native-libs, native-gpu, native-lists): its builders record renderer calls.
But on the PC many game functions still **write** the packets' VIF codes and GIF tags into memory nobody reads, because
the PS2 branch shares their code: native-lists guarded the first of them out and listed the rest (its Log: init_fade,
init_minimap, init_renew_zbuff_env, init_stbase_head, renew_frame, setup_set_REG, init_stglink_pointer, the kanji
builders, the option and menu builders, still_gtmake, the character and stage select, InitAimingTarget, the event
effects, the briefing, the stage clear, KCNT_DrawCombo, the title and game over, set_fogc_test, init_draw_model,
init_free_model_data, init_all_free_object_data, CM2TexManager::MakeRefTexture, CTexture::Create, AddTextureFromDIB,
and native-libs' per-frame builders). The port side of item 1 (render.c's `gif_scan` reading the natives' output as
GIF data, native_stage.c's `env_mark` reading VIF codes) is main's, after lane native-m64-port hands port/ back.

## Goal

1. **A census tool** (`tools/pc_port/packet_words.py`, read-only, on the guest): every store of a VIF code or GIF tag
   in the PC build's preprocessed game source (the units `pc_link.link_items` gives, five releases; reuse
   `m64_audit.preprocess` as `tools/pc_port/final_audit.py` does): VIF commands by their opcode byte in the top 8
   bits of a 32-bit word (NOP, STCYCL, OFFSET, BASE, ITOP, STMOD, MSKPATH3, MARK, FLUSHE, FLUSH, FLUSHA, MSCAL,
   MSCALF, MSCNT, STMASK, STROW, STCOL, MPG, DIRECT, DIRECTHL, UNPACK forms), GIF tags (the SCE_GIF_SET_TAG family and
   hand-built 64-bit tags: NLOOP, EOP, PRE/PRIM, FLG, NREG, the REGS word), and the macros of include/ that build them
   (`SCE_VIF1_SET_*`, `SCE_GIF_SET_TAG`, `GIF_TAG`, ...). One row per site: file, line, function, the word, whether a
   PC reader exists (search port/src and the game's PC branches for reads of the same field or buffer). Write
   docs/pc_port/native/memory/packetwords.md from it (generated), as memory_report.py does for the other reports.
   The tool must be strict enough for the final audit: section 15 will take "packet_words.py: 0 sites outside the
   documented exceptions" as item 1's game-side check.
2. **Guard the writes out, function by function**, under `#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1` (the PS2
   text in the `#else`, byte for byte), where nothing on the PC reads the word: the native-lists list, then whatever
   the census adds. Where a word IS read on the PC (native-lists found some: the trail's PRIM in InitLocusData's tag
   word, the particles' and arrows' GIF tag templates read by the natives as VU data, CTexture's GS environments),
   do not delete it: record it as a site for main's port-side step (the natives read their inputs by name) with the
   reader's file:line, in the generated doc's "read on the PC" section. Keep each function's other effects (counts,
   pointers advanced past the words: a builder that leaves room for a word still leaves the room if a later reader
   indexes past it).
3. **Tests** after every commit: the 32-bit US build's lockstep Free Mode against main's tree built beside it (both
   runs `DW2_DIGESTREL=1`, side by side: the digest every tick equal and 30/30 frames; removing writes into the
   game's static data does not move pointers, but a guarded-out store into a buffer the digest hashes changes the
   hash: then show with `DW2_DIGESTDUMP=N` on both sides that only those words differ), `verify5.sh` for every
   edited unit (and data units with tools/data_check_all.py), and the census going down. Before handing back: the
   soak and the opening (side by side against main's tree), standing5's Free Mode for jp/eu/fr/de (or side-by-side
   Free Mode builds), and the census at 0 or every remaining site explained.

## Files

**native-initwords owns** the function bodies of the game units it edits (their PC branches), the new tool and the
new generated doc. Shared: the game units with lane native-m64-types (which edits the structure views at the top of
units and pointer casts): keep hunks small and separate, and merge main often. Must not edit: port/ (lane
native-m64-port's for its run), the structure definitions and views (`typedef struct ...` at the top of units,
include/*.h layouts: native-m64-types'), tools/pc_port/pc_link.py, pc_model.py, pc_syntax.py, the data units'
pointer words. The SDK-assisted units outside the repository are changed only through `PC_SDK_PATCH` in
pc_syntax.py, which this lane does not edit: list such sites in the hand-back for main.

## Hand-back

Commits on `native-initwords` (merge main before the final A/B), this file's State, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message: the census before and after, what is guarded out, what is read on
the PC (for main), the tests item by item, every "Decided (agent)".

## State

- 2026-12-03: lane opened by main (branch `native-initwords`, worktree `..\worktrees\native-initwords`), from the
  merge of native-m64-data and native-m64-types' second runs plus the final-audit tool.

## Log
