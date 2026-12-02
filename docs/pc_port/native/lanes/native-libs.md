# Lane native-libs: Step 6's game side (the builders record renderer commands; no sceDma/sceVif1Pk/sceGifPk)

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 1, 3, 9, 10 and 15 and its Progress status
block, AGENTS.md's last section, docs/pc_port/native/lanes/native-hw.md (both runs; its item 9),
docs/pc_port/native/render.md, `port/include/dw2_render.h`, `port/src/render.c` (the list recorder: `r_list_*`,
`gif_scan`, `direct_scan`, `r_send`, the port's own `sceDmaSend`), and docs/pc_port/native/layouts/ (index.md and
the note of each family: the structures of the packet builders, written for this).

## Where things stand (main 8ffe73f5, code of 40b703d4)

The frame is a list of renderer commands played by the render thread (native-hw). But the game's 2D and effect
builders still build PS2 packets with the SDK's packet library: `sceVif1Pk*` (114 game files), `sceGifPk*` (10),
`sceDma*` (16), linked from the game's own library units (src/library: 215_libdma, 244-246_libvifpk, the GIF packet
units, 216-219 devvu/devvif). render.c reads those packets back into renderer commands (`r_list_*` notes what a
builder made; `gif_scan`/`direct_scan` turn GIF data into materials and vertices when played; `r_send` stands for
the DMA send). `nm` of the US Linux build at 40b703d4 finds 59 symbols matching the Step 6 exit test's patterns:
`sceDmaGetChan/Pause/Reset/Send`, 10 `sceGifPk*`, 17 `sceVif1Pk*`, and 28 `sceGs*` plus `g_InitPCRTC` (the
`sceGs*` ones are lane native-gpu's: the display set-up and drawing environment).

## Goal (NATIVE_PLAN Step 6, item 9: the game side)

1. Under the PC guard, each builder that calls `sceVif1Pk*` / `sceGifPk*` records what it draws as renderer calls
   (`r_draw` with `r_material`/`r_vertex`, `r_state_set`, `r_texture_game`, `r_object`; the layouts notes say what
   each packet's words mean), in the frame's order, instead of building a packet; `sceDma*` calls become the
   renderer's (`r_send` and its wait, or nothing where the list is recorded as it is built). Builders whose packet
   is kept and sent again over several frames (unit slots, inline blocks, menus) keep a recorded command list per
   slot instead (record once, replay). The PS2 branch of every unit is unchanged (verify5, five releases).
2. Work family by family (the layouts notes' families: fade, HUD, kanji text, menus, minimap, briefing, effects 2D,
   feffect2d, grey-out's packet, stage environment, unit slots, inline blocks, the opening's C++ scenes, 003_system's
   frame packet, the legacy slots A-G), each family one commit with its A/B. After the first family, write the
   pattern in docs/pc_port/native/layouts/index.md ("how a builder records under the PC guard") so a second lane can
   take half of what is left; say in the State which families are left.
3. When no game unit calls them, the packet library units and libdma leave the PC link (`tools/pc_port/pc_link.py`'s
   lists), and what in render.c only read packets (`gif_scan`, `direct_scan`, `r_list_*`, the port's `sceDmaSend`)
   is left without a caller: list it in the hand-back; main or native-gpu deletes it (render.c is native-gpu's).
4. Exit test: US Free Mode and soak against main's baselines of 40b703d4 (`~/dw2-baselines/main/40b703d4/{us_free,
   us_soak}`): every tick equal (a digest move of the game's static data by the port's size is a pointer shift:
   prove it as native-hw2 did, dumps of one tick) and 30 of 30 frames identical; the opening (`PAD=/dev/null`)
   against `~/dw2-baselines/native-hw2/91efbdaa/opening`; EU, FR, DE, JP Free Mode frames identical against builds
   of 40b703d4 (region_run.sh); every edited unit matching the PS2 in five releases (verify5; a release that failed
   before the edit may fail after it, shown at the parent); `nm`: no `sceDma`, `sceVif1`, `sceGif` symbol.
5. (Added by main, 2026-12-02.) NATIVE_PLAN section 15's final audit forbids any `nm` symbol matching
   `sce(Dma|Vif|Gif|Gs|Dev|Vu0|Vpu)`. Besides `sceDma*`/`sceGifPk*`/`sceVif1Pk*`, the US build of 40b703d4 links
   `sceDevVif0*` (Continue, GetCnd, GetErr, Pause, PutErr, PutFifo, Reset, Sync), `sceDevVif1*` (the same plus
   GetFifo), `sceDevVu0*` and `sceDevVu1*` (CheckBusy, Continue, Exec, Get/PutCnd, Get/PutDBit, Get/PutTBit, GetTpc,
   Pause, Reset, Sync): the library units 216-219. This lane takes them too: their game callers stop calling them
   under the PC guard (on the PC there is no VIF or VU to reset or wait on), and the units leave the PC link.
   `sceVu0*`/`sceVpu0Reset` are native-vu0b's; `sceGs*` are native-gpu's.

## Files

For this lane's run, **native-libs owns** the game units that call `sceVif1Pk*`, `sceGifPk*` or `sceDma*` (their
PC branches), the library units 215_libdma, 216-219, 244-246 and the GIF packet units, `tools/pc_port/pc_link.py`'s
unit lists (shared with native-gpu: small separate hunks), and a new port file for helpers the builders share if
needed (`port/src/draw2d.c`, `port/include/dw2_draw2d.h`, built on `dw2_render.h`'s calls). Must not edit
`render.c`, `dw2_render.h`, `gs.c`, `gs_gpu.h` (lane native-gpu) or `vu.c`, `native_vu0.c` (lane native-vu0b). A
needed renderer function: describe it in the Log and the hand-back, or put it in draw2d.c on top of the existing
calls. Where a unit also calls `sceGs*` (main_callback, the opening), edit only the packet-library lines; native-gpu
edits the `sceGs*` lines (hunk-separate merges).

## Hand-back

Commits on `native-libs` (merge main before the final A/B), this file's State updated, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message to main: which families record natively, the results, what is
left, what in render.c has no caller.

## State

- 2026-12-02: lane opened by main (branch `native-libs` from 8ffe73f5, worktree `..\worktrees\native-libs`).

## Log
- Done (commits on `native-libs`): `port/src/draw2d.c` + `port/include/dw2_draw2d.h` (the builders' calls, the
  check `DW2_D2CHECK`, the frame packets' begin/end, `d2_reserve`, `d2_channel`), `include/dw2_setprim_rec.h` (the
  shared shapes); the pattern in docs/pc_port/native/layouts/index.md. Families converted under the PC guard (each
  game unit's PS2 branch unchanged): fade (and its linked legacy copies D143, A292 global), HUD, kanji text, minimap,
  menus (crystals, character and stage select, options, title, game over, dialog, ending and logo, stage clear),
  briefing, effects 2D (sheets, effect lists, event effects, shadows), inline blocks (items, arrows, far scene,
  particles, weapon trails, weather, weapons, box and item shadows), stage (reserves and native refs), the frame's
  packets and sends (main_callback, set_main_callback, init_system, wait_vsync, NowLoading, movie_endingfunc), the
  GIF channel (AddTest, AddAlphaBlendingOff, AddSetGsRegster, the debug printer's helpers), the opening's sends
  (r_send, d2_channel). No game object of the US build references a `sceDma*`, `sceVif1Pk*`, `sceGifPk*` or
  `sceDev*` symbol (nm -u of every game object); the units 216-219 left the PC link and platform.c's DMA/VIF/VU stubs
  went: 74 symbols of the patterns before, 28 after (`sceDmaSend` defined in render.c; 11 `sceGifPk*` and 17
  `sceVif1Pk*` of the library units 220-246, still linked for render.c, render_pk.c, native_stage.c and
  native_model.c, which keep the frame's lists in the packets).
- Which unit is linked: per region the ledger picks either a `src/game_c` unit or a legacy slot for a function
  (`~/nl/units5.py` in the scratchpad lists them; e.g. draw_stagesel is legacy E135 in JP/US/EU and game_c in FR/DE,
  fade_set_alpha is legacy A292 `global.c` everywhere): both copies are converted.
- Left (see the Log and the hand-back): the opening's raw display lists (some 40 builders in 25 C++ units still write
  DMA records that render.c's `r_list_read_raw` reads: the "opening's C++ scenes" family, unconverted); the packets'
  other words (VIF codes, GIF tags) are still written by the games' init functions (not read; the check compares
  against them; guard them out once the check has gone); the port's own use of the packets (render.c's marks,
  render_pk.c, native_stage.c and native_model.c: native-gpu's and main's), which keeps 28 symbols of the patterns.
- Decided (agent): a builder says what its packet held as `dw2_draw2d.h` calls (state words by register number and
  value, a vertex's parts, the groups a GIF tag made), and draw2d.c turns them into exactly the `r_draw`/
  `r_state_word` stream the 2D reader made from the packet (where a draw ends, Q reset by a tag, a material field not
  given), because then a family is pixel-identical by construction and the renderer's interface (`dw2_render.h`)
  needs no change. The values are read by field from the builder's own structs (its packet structs are the game's
  record of the draw); the VIF codes and GIF tags are never read: the register lists are written out as calls.
- Decided (agent): a measurement instead of reading: `DW2_D2CHECK=1` compares every recording with the packet the
  builder also wrote (read as the reader read it) and, at each send, every recorded buffer with what it held when
  recorded. Found: `EndOfPacket` (draw_List_control references it before writing this frame's dither into it;
  recorded with `gDither[frame]`, the value the send read) and nothing else in Free Mode and the soak (over 8 million
  recordings compared). `draw_farscene` writes its sky colours and corner position after reserving their references
  (inline_blocks.md): recorded after those writes, where they stand in the frame. (`DW2_2DCHECK` of render.c could not
  find such buffers: it hashes only at r_object while recording, which the 2D reader's references never reach.)
- Decided (agent): the frame's two packets (gVif1Packet, gPacket) stay what render.c keeps the frame's command lists
  in (its marks, `r_list_code`, `r_record_mark`); the game side begins, resets and ends them with `d2_packet_init/
  reset/end` (the library's effect on the packet, so main_callback's "anything to send" test reads the same) and
  reserves the stage natives' job storage with `d2_reserve` (the library's arithmetic), because render.c and
  native_*.c are not this lane's: when they keep their lists and jobs without packets, these go too.
- Decided (agent): the fallbacks that sent a block to VU1 by reference when the natives did not take it (stage,
  model, weapon, particle, arrow) are gone under the PC guard: since native-hw there is no VU1 or VIF, so they drew
  nothing (a reference of VIF unpacks plays no draw); a block the natives decline is now simply not drawn.
- Decided (agent): `DrawFireRotateOne4` copies its flames into the frame's packet by value (sceVif1PkAddDataN); the
  frame's list never saw those copies (no entry), so the port has not drawn them since the lists (native-hw). Under
  the PC guard each copy is now recorded and drawn, as the PS2 draws them (the event fire effect; not in the test
  runs, so the A/B cannot show it either way).
- Decided (agent): the GIF channel's helpers with no caller in the game (`open_GifPk_Cnt_*`, `open_GifPk_Ref_*` but
  `_spritex`, the debug printer's) draw nothing under the PC guard; `_spritex` records the debug printer's sprites.
- Decided (agent): the opening's code keeps a "channel" pointer it sets control bits in (`g_pDmaVif`, chcr TTE, 0x40):
  `d2_channel` gives it a word nothing reads, in place of sceDmaGetChan's register page; its sends are `r_send`.
- Found: a unit that fails to compile does not fail pc_link (the old copy is linked: "compiled 2137 of 2138 units;
  1 failed"); `~/nl/build.sh` now stops on it. Two of the lane's runs lost their comparison to a sync of the
  checkout (the compare tools were read from it); the run script now keeps its own copies.
- Found: on the loaded guest the soak's lockstep run was not repeatable past about 12,000 ticks under the signal
  model of the vertical blank: the branch point's own build (no change of this lane) differed from main's baseline
  from tick 12,084 in one run, and two runs of one build of this lane from ticks 14,808 and 15,678; Free Mode and the
  first 12,000 ticks of every soak were equal, and every frame identical. Main's 50be5a61 (the vertical blank without
  a signal, merged here) is what the final runs were made with.
- Found: the weapon trails' PRIM is changed by the game after InitLocusData (set_locus_tex_on turns the texture bit
  on and off in the packet's tag word); the check found the recorded PRIM (InitLocusData's constant) differing from
  the packet's. Decided (agent): the trail's PRIM is read from that tag word, where the game keeps it (the one tag
  field read anywhere; documented in dw2_setprim_rec.h).
- Left without a caller in the port by this lane (for main or native-gpu to delete; render.c and render_pk.c are
  native-gpu's): render.c `sceDmaSend` (the game sends with `r_send`), `dw2_render_direct` and `direct_scan` (only
  render_pk.c's `sceVif1PkRef` reached them), `r_list_ref` and `r_list_gif` (render_pk.c only), the `RC_REF` kind 0
  path of `dw2_render_play` and its `DW2_2DCHECK` block (which never fired: it hashes at `r_object` while recording,
  which a reference never reached); render_pk.c whole (`sceVif1PkRef`, `sceGifPkRef`, `sceVif1PkInit/Reset/
  CloseDirectCode`, `sceGifPkInit/Reset/CloseGifTag`: no game unit calls them); the libraries' functions no one calls
  now (sceVif1PkEnd, Reserve, OpenUpkCode, AddUpkData32(N), CloseUpkCode, OpenDirectCode, AddDirectDataN, Ref;
  sceGifPkEnd, Reserve, OpenGifTag, AddGsDataN, Ref, Init, Reset). Still called: `gif_scan` (dw2_native_draw,
  gslib.c's draw environments, `play_gif` for the natives' DIRECT entries), `r_list_open` (draw2d.c),
  `r_list_direct`/`r_list_mark`/`r_list_mark_tag`/`r_list_code` (native_stage.c, native_model.c), `r_list_open_raw`/
  `r_list_read_raw`/`r_list_tag`/`ref_events` (the opening's raw lists), `r_record_mark(_gif)` (draw2d.c), and the
  packet library's Cnt/Align/AddCode/Terminate/AddDataN (render.c's marks, native_stage.c).
- The check (`DW2_D2CHECK`, draw2d.c's second half, and main_callback's `d2_check_sent` call) is kept for the
  opening's family; it goes, with the packets' init writes, when that family is done.
- Decided (agent): the retained packets (the text printer's letters and seats, the menus' glyphs, the unit slots)
  are recorded again every frame from the game's buffers (as the 2D reader read them every frame), not recorded once
  and replayed: the recording costs what the reader cost, a letter's buffer is the game's record of it, and replaying
  an old recording would need the game to say when a letter changes, which it does by rewriting the buffer.
- Hand-back tests (2026-12-02, merged with main 50be5a61, `DW2_D2CHECK=1`): US Free Mode every tick equal (12,959)
  and 30 of 30 frames identical against `~/dw2-baselines/main/40b703d4/us_free`; the soak every tick equal (31,995)
  and 30 of 30 against `us_soak`; the attract opening (no pad) every tick equal (13,677) and 55 of 55 against
  `~/dw2-baselines/native-hw2/91efbdaa/opening`; EU, FR, DE, JP Free Mode against builds of the branch point (40b703d4's
  code), lockstep to 6,100 ticks (`~/nl/region.sh` in the scratchpad): 30 of 30 frames identical in each, every tick
  equal in EU, FR, JP; DE from tick 2,552 by a move of the game's static data (+0x1000 in the DE build: the dumps of
  tick 3000 differ in 510 words, every one by +0x1000); the check found nothing but EndOfPacket in any release; every
  edited unit verify5 (wave: all match; legacy failed claims as at the parent: us 1, eu 1, fr 5, de 9); the
  Windows host builds (not run: Defender); `nm` of the US image: 28 symbols of `sce(Dma|Vif1|Gif)`, none from a game
  object (render.c's sceDmaSend, the packet libraries for render.c, render_pk.c, native_*.c), no `sceDev*`.
- 2026-12-02, second hand-back: main e4211670 (native-gpu, native-vu0b) merged (e58aff56), conflicts resolved by hand
  keeping both sides' PC branches (main_callback, movie_endingfunc, init_system, CBaseScene::Create, InitGraphics,
  InitOpening, RunOpening, slot_A92, platform.c, pc_link.py, NATIVE_PLAN.md). Against main's new baselines
  `~/dw2-baselines/main/4948e5f5`: US Free Mode every tick equal (13,947) and 30 of 30 frames identical; the soak every
  tick equal (33,713) and 30 of 30; the opening every tick equal (16,718) and 55 of 55.
- Then deleted (main's go-ahead; render.c is main's again): render.c's `sceDmaSend`, `dw2_render_direct`,
  `direct_scan`, `r_list_ref`, `r_list_gif`, `r_gif_events` and the GIF lists' entries for them, the `RC_REF` kind-0
  path and the `DW2_2DCHECK` hash; `port/src/render_pk.c` whole. pc_link.py links only the 10 packet-library
  functions port/src still calls (PC_LIBRARY_KEEP: sceVif1PkCnt, Align, AddCode, Terminate, AddDataN, OpenUpkCode,
  AddUpkData32N, CloseUpkCode; sceGifPkCnt, Terminate): `nm` of the US image now finds those 10 and nothing else of
  `sce(Dma|Vif|Gif|Gs|Dev|Vu0|Vpu)`. The port's data shrank, which moved the game's static data by -0x40 (maindata
  002bc240 -> 002bc200): the Free Mode digest differs from tick 2,555 by that move only (dumps of tick 3000: 510 words,
  every one by -0x40); 30 of 30 frames identical.
  The soak and the opening of the deletion build: 30 of 30 and 55 of 55 frames identical; their digests differ by the
  same move (dumps of soak tick 30000: 537 words, opening tick 8000: 534 words, every one by -0x40). verify5 of the
  merge's conflicted units (main_callback, movie_endingfunc, init_system, CBaseScene::Create, InitGraphics,
  InitOpening, RunOpening, slot_A92): all match in five releases.
