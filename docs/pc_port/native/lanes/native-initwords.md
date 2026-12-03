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
- 2026-12-03, first run, done (goals 1 and 2; goal 3's tests in the Log's last entry). Commits: ede05b37 (the census
  tool), 7848363b (the 2D builders' init words), 67366e72 (the rest, the exceptions, packetwords.md), main merged
  (fe2941d2, final_audit.py only). Census, five releases: at the branch point 363 run-time sites outside the
  exceptions in 91 functions; now 0 (VERDICT PASS); 102 sites in 44 functions are read on the PC (documented, with
  their readers, for main's port-side step: docs/pc_port/native/memory/packetwords.md "Read on the PC"), 39 numbers
  of a packet word's shape, 38 data words in initialisers.
- Regenerate: `sh tools/pc_port/guest.sh LANE 'python3 tools/pc_port/packet_words.py scan --out $OUT/pw && python3
  tools/pc_port/packet_words.py report --scan $OUT/pw --doc $OUT/packetwords.md'`, then copy the doc back.
- Left (main's, port side): each "read" row: the natives (native_stage.c env_mark, the cells' programs, drawenv,
  direct/gs pairs counted by a tag, draw_arrow, the particles' environment, sc_decode, dw2_scene_image/block),
  native_model.c's draw_batch/emit, render.c's r_draw_env / dw2_render_play / r_image_load_init, the trail's recorder
  (PRIM from the tag word) take their inputs by name; then those words can be guarded out and their exceptions
  dropped. InitLocusData's VIF quadword is not read (only its tag word is) and can go with the trail's PRIM.
- 2026-12-03: first run merged into main (737290f9). Main's checks: a lockstep A/B of its own (US, main's tree beside,
  `DW2_DIGESTREL=1`: Free Mode 8,679 ticks equal, 30/30; the opening 6,825 equal, 53/55, the blur frames 2700/2800);
  a read-only review (guards and PS2 text, words still read on untested paths, the census): the game changes correct;
  two confirmed findings about the census, this lane's **second run's goal**, in this order:
  1. **GIF tags written as 32-bit words are not seen.** `scan_gimple` pairs 32-bit words only inside a 4-element
     vector constant; `word_name` tests a GIF tag only for a constant above 0xffffffff; each other 32-bit store goes
     to `vif_name` alone, which rejects a tag's low word (top byte 0) and a high word with NREG >= 8 or PRE set.
     Missed sites: set_vu1_part_obj.c:57 (`gifTag[0..3]` = 0x8028, 0x912a4000, 0x24242421, 4: NLOOP 40, EOP, PRE,
     PRIM 0x254, PACKED, NREG 9 and its register list; read on the PC by native_stage.c:2265's memcpy into
     part_env) and draw_one_cell.c:101 (`((unsigned int *)Pinf.last)[20] |= 0x8000`, a batch tag's EOP). Pair
     consecutive 32-bit stores into one base (same array or base + 4) into a 64-bit tag, and see `|=`/`&=` of the
     tag bits (EOP 0x8000, NLOOP) on words a census row already names; add the rows and their readers.
  2. **Whole-file exceptions without a function or value filter** (packet_words.py's EXCEPTIONS rows with
     `function None, value None`: slot_A92.c, 185_PacketUtils/, slot_A176.cpp, slot_E33.cpp, set_vu1_part_obj.c,
     InitArrow.c, ...) pass every word of the file as "read", read or not. Found: SetGsRegster (slot_A92.c:37, run at
     start-up by set_main_graph.c:52-53) writes `tags[0].l[0] = 0x70000002` (a DMA END word) and passes `&tags[1]`
     to r_draw_env, which never reads tags[0]: an unread packet word filed as read. Give every exception a function
     and a value (or word) filter, so a new or unread word in such a file shows; guard out the unread ones found.
  Then the census again (VERDICT, read rows), verify5 of edited units, the A/B as in the first run.
- 2026-12-03, second run, done (both gaps, in order). Commits: 4fff7648 (the census: 32-bit tag pairs, tag-bit
  read-modify-writes, every exception by function and word, faults of the table in the VERDICT), da6a1cee (main
  b7c663dd merged: native-m64-port's port), 5bf644cd (the unread words found guarded out, packetwords.md).
  Census, five releases: with the first run's table PASS (102 read, 39 numbers); with the strict table at the
  first run's sources FAIL, 68 run-time sites outside the exceptions in 31 functions; now 0 (VERDICT PASS, 0 faults
  in the table). Read on the PC: 42 sites in 23 functions (each word with its reader); 42 numbers of a packet word's
  shape (34 functions); 38 data words. Tests: the Log's last entry.
- Left (main's, port side): the 42 "read" rows of packetwords.md, now each a word the reader takes: init_env_packet's
  and the briefing's MSCAL/MSCNT (env_mark, brief_mark), the cells' two tags per cell and their EOP
  (draw_one_cell_image, FlushCells/flush_blocks/close_stage_base_data: lay_out, third, base_code), the vertices' tag
  of the 10 drawenv quadwords (drawenv_mark's denv.gif), the arrows' tags and register lists (draw_arrow, vm_kick),
  the particles' draw tag and register list (dw2_native_particle_env) and MakeParticleDataPS2's (dw2_scene_block,
  sh_end), the trail's strip tag word for its PRIM (InitLocusData, set_locus_tex_on: d2s_ref_locus), the scenes'
  frame packets (CClothPrim, CreateEnvelope, CreateFlagData: sc_decode and the program's kick), the plane's tag
  (dw2_scene_image), the texture images' IMAGE tags (dw2_list_xfer's NLOOP), gSetDIMX's and SetGsRegster's tags
  (r_draw_env's NLOOP, dw2_render_play's PRE/PRIM).

## Log
- Decided (agent): the census reads GIMPLE, not the source text. Each unit pc_link.link_items compiles (five
  releases, 10,217 units, 3,205 distinct preprocessed texts) is preprocessed as the PC build compiles it
  (m64_audit.preprocess, -m32) and compiled by the guest's gcc with `-O0 -fdump-tree-gimple-lineno`: every macro
  (SCE_VIF1_SET_*, the units' own), enumerator (`VIF_FLUSH = 0x11000000`) and constant expression is folded, and
  each statement keeps its file, line and function. A text search would miss the enumerators and the macros' folded
  values; a search of the objects would lose the lines. 1.5 minutes on the guest.
- Decided (agent): what a site is. A 32-bit word whose top byte is a VIF command and whose other fields fit that
  command (FLUSH* exactly, DIRECT and the like with NUM 0, UNPACK with bits 10-13 clear and a real format, STCYCL with
  CL and WL both set); a 64-bit GIF tag (bits 16-45 clear, PRE/PRIM/FLG/NREG not all zero, FLG not 3); a store into a
  bit-field structure laid out as a GIF tag (15 and 1 bits first); the constant stored after a tag into the same
  object (its register list); a read of a template table whose name says it holds packet words (GT_TAG, VGT_TAG,
  REGSET_TAG, gSetDIMX ...) in a function (a copy). Not sites: a store of 0 (a NOP, an empty tag: shape alone cannot
  tell it from any zero), words with bit 31 set (masks and negative numbers far more often than a VIF interrupt bit,
  which the game never sets), words in file-scope initialisers (listed apart as data: in the image, not built at run
  time). Numbers of the same shape are documented exceptions by file and function (the EE float model's exponent
  mask, the sound driver's command words, unit flags, texture descriptors, an RGBAQ, a BITBLTBUF value).
- Decided (agent): the verdict counts run-time sites outside the documented exceptions; a word the PC still reads (the
  natives' inputs, the renderer's records) is a documented exception of class `read` with its reader, for main's
  port-side step, not guarded out. Section 15's check: `packet_words.py: 0 sites outside the documented exceptions`.
- Decided (agent): the scenes' packet paths that ran when the scene natives were off (`DW2_NATIVE` without `models`)
  are PS2-only now (the PC block returns, the PS2 text in the `#else`): since Step 6 there is no VU1 to read those
  packets, so they drew nothing (native-libs did the same with its fallbacks). Helpers left without a PC caller by it
  (PresetChunk, PostsetChunk) and ones with none at all (getSheetGiftag, send_matrix_setup, set_env_4fs) keep PC
  bodies without the words.
- Decided (agent): the tag helpers (init_flat3/gour/square/tile_tag, init_spritex_with_tag, init_spritex_tag,
  init_gourtex*_tag) write only the words after the tag on the PC; the 2D recorders read those by field and say the
  tags as calls (layouts/index.md), and nothing in the game's PC text or port/ reads a 2D tag's NLOOP.
- Found: native-lists' list named functions that write no VIF code or GIF tag on the PC today (cs_set_rgb0, renew_frame,
  the title and game over, KCNT_DrawCombo: their packets' words are colours and positions the recorders read, their
  tags written elsewhere, by the helpers above or GSPRM_Init*), so they are not in the census.
- Left as `read` (main's port side): the stage's environment (init_env_packet's MSCAL/MSCNT, env_mark), the cells'
  batches (draw_one_cell, FlushCells, close_stage_base_data, stage_base_head, init_stbase_head, flush_blocks), the
  stage's register writes counted by their tag (draw_general_object_one, set_mipmap_off, set_alphatest_on(2),
  set_draw_ministage_env, set_fogc_test, draw_stage_by_link_object(_main)), the 13 quadwords for VU qw 98-107
  (set_stage_draw_env, set_world_env, draw_stage_transparent), the briefing map's MSCAL, the model packets
  (draw_model_vu1, init_draw_model, InitDrawVU1, disp_shadows' head), the arrows (InitArrow), the particles
  (PARTENVSET_TAG, MakeParticleDataPS2's tag), the trail (InitLocusData, set_locus_tex_on), the scenes' frame vertex
  packets (CreateEnvelope, CClothPrim, CreateFlagData) and the plane's image, the textures' and PacketUtils' GS
  records (CTexture::Create, SLoadPacket, AddTextureFromDIB, MakeRefTexture, g_enableAlphaEnv, g_sprite,
  SetGsRegster, set_dimx). The doc's "Read on the PC" table names each reader (file:line).
- Hand-back tests (guest; my tree = 67366e72's game sources, main merged (final_audit.py only); beside the branch
  point's build, both `DW2_DIGESTREL=1`, side by side, loaded guest): US Free Mode 9,967 ticks compared, every tick
  equal, 30 of 30 frames identical; soak 28,864 ticks equal, 30 of 30; opening 14,074 ticks equal, 54 of 55 (frame
  2700, the blur's, 146 pixels by 1: the frame that differs between two runs of one program); JP, EU, FR, DE Free Mode
  (region builds of both trees, 2010/2055 of 2010/2055 units each, `standing5.sh record ... free` side by side):
  9,013, 9,092, 9,040, 9,000 ticks every tick equal, 30 of 30 frames each, no float trap. verify5: the 46 wave
  units match in five releases; the 23 legacy units as at the parent (jp, us 32 exact; eu, fr, de 31 exact and 1
  failed claim, the same before the edit). The guards change no word the digest hashes (maindata, group_info,
  gPlayerData, unit_group, the seed), so no dump comparison was needed.
- Main moved during the hand-back (native-m64-types' third run, 9fb8131b): merged (198cd54b; NATIVE_PLAN.md's
  Progress kept both entries). Five units both changed (CModelObj/CLightModelObj/CBaseModelObj::AddChunk,
  CLightModelObj::AddChunkShadowPacket, CClothObj::AddChunk) merged without a conflict: that lane's 64-bit hunks in
  their packet paths (`__UINTPTR_TYPE__` for the DMA words) now sit inside this lane's PS2-only `#else`, dead on the
  PC; main may drop them. Decided (agent): after the merge, the US build of the merged tree is compared with main's
  tree (9fb8131b) built beside it (Free Mode lockstep side by side, census, verify5 of the five co-edited units);
  the soak, opening and regions are those of the pre-merge tree above, since native-m64-types' run left the 32-bit
  objects of all five releases identical to main's (its hand-back) and the merge adds nothing else to the game.
  Results: both trees 2042 of 2042 units, 0 failed; Free Mode 11,275 ticks compared, every tick equal, 30 of 30
  frames identical; census VERDICT PASS (packetwords.md regenerated from the merged tree: line numbers of five rows
  moved); verify5 of the five co-edited units: 5 of 5 functions match in jp, us, eu, fr, de.
- Second run (the review's two gaps). Decided (agent): a GIF tag built 32 bits at a time is two stores into one
  object's words 2n and 2n + 1 (an array index, or MEM[(int *)p + NB] with a 32-bit type), each a constant or a
  value with a constant part (`x | C`, `x + C`, through conversions and `iftmp` temporaries); the pair counts when
  the 64-bit word has a GIF tag's shape (gif_name: bits 16-45 clear, so the high word's low 14 bits are zero), and
  the pair after a tag is its register list. A pointer reassigned between the stores starts a new object. Where a
  temporary takes a different constant in each arm (CreateFlagData's `vertical ? 0x302e4000 : 0x300e4000`), the
  last arm's value is the row's word (PRIM 0x1c; the other arm's 0x5c is the same site).
- Decided (agent): a read-modify-write of a tag word is a site when it sets or clears EOP (`| 0x8000`, `& ~0x8000`)
  or replaces NLOOP (`& ~0x7fff`) on a word loaded from the same place, reached by its address or an index (or a
  member whose name says tag/gif); a member named otherwise is a flag word (the first scan's 4 such rows:
  draw_event_flag's and vertex_anim_object_clip2's `object->flags |= 0x8000`, unit_algo_one's `unit->action`,
  FlushBgmReq's `gBgmReq.volume`). A count added to a tag word (`*Cbp += Sp_cnt`) is an addition like any other and
  is not a site; flush_dprint's was found beside init_dprint's NLOOP clear and guarded by hand.
- Decided (agent): every exception row has a function and a value filter (the census's description of the word);
  a row without one is not applied and counts as a fault of the table, and so does a row that matches no site (a
  stale row would hide a future word): both make the VERDICT FAIL. The read rows were rebuilt by reading each
  reader: gs_mark (the stage's register writes) takes the n pairs from quadword 3 by its caller's count and never
  the A+D tag in quadword 2; d2s_ref_env, slot_F57's RegEnvLate and dw2_xfer_late read pairs only; draw_arrow lays
  out the model and the list from their quadword 1; native_model.c reads the unit's quadwords 2-3, 5 and 9 on;
  d2s_ref_locus reads the strip tag's PRIM; r_draw_env reads the tag's NLOOP, PRE and PRIM, not the register list
  nor the quadword before it. Of the first run's 102 read rows, 42 are read; the rest were unread words.
- Decided (agent): a word only a development dump lists (native_dev.c's DW2_MODELDUMP listing of a model's unit
  packet, quadwords 0-13) is not read: the dump prints memory, nothing acts on it.
- Decided (agent): the copy rows of gDispShadowHead and gInitVU1Packet (disp_shadows, InitDrawVU1 hand the table's
  address to d2s_ref_env, which reads its pairs from quadword 2) are documented numbers: no packet word of them is
  written or read at run time; the tables' words stay listed as data.
- Decided (agent): as the first run did for the scenes, the stage cells' packet path for the stage natives off is
  PS2-only: draw_one_cell writes nothing then (no VU1 since Step 6: it drew nothing), stage_base_head is PS2-only,
  FlushCells closes only draw_one_cell_image's batch; close_stage_base_data and flush_blocks keep their native close
  and, natives off, only reset the count; helpers with no caller (init_stbase_head, set_fogc_test) keep PC bodies
  with the room and the pairs, without the VIF codes and tags.
- Decided (agent): main moved during the run (b7c663dd: native-m64-port's port, no game source): merged before the
  guards' tests, the exceptions' reader lines updated to it (dw2_scene_block 3638, dw2_scene_batch 3670,
  dw2_scene_image 3696, r_draw_env 1148, dw2_render_play 503), and every test compares my tree with b7c663dd built
  beside it from the same commands.
- Second run's tests (guest; my tree = 5bf644cd, main b7c663dd merged; main's b7c663dd built beside; both
  `DW2_DIGESTREL=1`, side by side under the guest's lock): pc_link US 2042 of 2042, 0 failed, both; US Free Mode
  14,468 ticks compared, every tick equal, 30 of 30 frames; soak 37,069 ticks equal, 30 of 30; opening 17,262 ticks
  equal, 54 of 55 (frame 2800, the blur's, 3 pixels by 1: the frame that differs between two runs of one program);
  JP, EU, FR, DE Free Mode (region builds of both trees, 2010/2055 of 2010/2055 units, 0 failed): 15,543, 15,911,
  16,314, 16,142 ticks compared, every tick equal, 30 of 30 frames each, no float trap. No digested word changed, so
  no dump comparison. verify5: the 11 wave units (12 functions) match in jp, us, eu, fr, de; the 15 legacy ids (17
  units): jp 22 exact, 0 failed; us, eu, fr, de 21 exact, 1 failed claim each, the same at b7c663dd. Census VERDICT
  PASS (packetwords.md regenerated from the merged tree). A wait loop of this lane's first run (started 12:33,
  waiting on a v2.log that never came) was still on the guest: stopped by its PID.
