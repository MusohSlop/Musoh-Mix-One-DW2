# Lane native-lists: Step 6's last part (no packet anywhere: the opening's lists, the natives' jobs)

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 1, 9, 10 and 15 and its Progress status
block, AGENTS.md's last section, the briefs and Logs of native-libs (its State: what is left), native-gpu and
native-scenes, docs/pc_port/native/layouts/ (index.md: "how a builder records under the PC guard"; opening.md),
docs/pc_port/native/render.md, `port/include/dw2_render.h`, `port/include/dw2_draw2d.h`.

## Where things stand (main 462afce0)

No game unit calls `sceDma*`, `sceVif1Pk*`, `sceGifPk*`, `sceDev*` or `sceGs*` (native-libs, native-gpu); the 2D
builders record renderer calls through `draw2d.c`. What is left of packets:

1. **The opening's raw display lists**: about 40 builders in 25 C++ units still write DMA records (tags, refs) that
   render.c's `r_list_open_raw` / `r_list_read_raw` / `r_list_tag` / `ref_events` read.
2. **Packet words written at init**: init functions still write the packets' VIF codes and GIF tags; nothing reads
   them, but `DW2_D2CHECK` compares the recordings against them. They and the check go together once (1) is done.
3. **The natives' job storage**: render.c's marks (`r_record_mark(_gif)`, `r_list_open`, `r_list_direct/mark/
   mark_tag/code`), `native_stage.c` and `native_model.c` keep the frame's lists and the natives' jobs in packets,
   built with 10 packet-library functions (`sceVif1PkCnt`, `Align`, `AddCode`, `Terminate`, `AddDataN`,
   `OpenUpkCode`, `AddUpkData32N`, `CloseUpkCode`; `sceGifPkCnt`, `Terminate`) that `pc_link.py`'s
   `PC_LIBRARY_KEEP` still links; and `gif_scan` reads the natives' output and the draw environments as GIF data.

## Goal (NATIVE_PLAN Step 6's exit test, the last items)

1. The opening's builders record renderer calls (draw2d.c's calls, or recorded command lists per builder where a
   list is built once and replayed), under the PC guard, unit by unit with verify5.
2. The natives' jobs and the frame's command list are plain C structures (a job: which native, its named inputs;
   the frame: the renderer's command list), not packets; the natives draw through `r_draw`/`r_state_set` (or the
   recorded forms they produce now) without GIF data; `gif_scan` and the draw environments as GIF data go (the
   environments by name, `r_draw_env`).
3. Delete: the init functions' packet words (under the PC guard), `DW2_D2CHECK`, the `r_list_*` reader,
   `r_record_mark(_gif)`, `PC_LIBRARY_KEEP` and the packet library units 220-246 from the PC link, and any port
   code left without a caller. Also `iop_modules` (003_system's data, with init_system's module loads under the PC
   guard: the IOP is not there).
4. Exit test (Step 6's): US Free Mode, soak and the opening against main's baselines of 68b20760
   (`~/dw2-baselines/main/68b20760/{us_free,us_soak,opening}`): every tick equal (a digest move of the game's
   static data by the port's size is a pointer shift: prove it with dumps of one tick, every differing word by the
   same amount) and 30/30, 30/30, 55/55 frames identical; EU, FR, DE, JP Free Mode frames identical against builds of
   68b20760; the Windows host builds (not run: Defender); `nm` on the US image: **no symbol matching `sceDma`,
   `sceVif`, `sceGif`, `sceGs`, `sceDev`, `sceVu0`, `sceVpu`, `dw2_gs_`, `dw2_gif_`, `dw2_dma_`, `dw2_vu` or `iop_`**;
   every edited unit matching the PS2 in five releases; CPU time per thread on the guest no worse than 68b20760's
   within the spread (real time, under the lock).

## Files

For this lane's run, **native-lists owns** `port/src/render.c`, `render_gpu.c`, `display.c`, `draw2d.c`,
`native_stage.c`, `native_model.c`, `port/include/dw2_render.h`, `dw2_draw2d.h`, `dw2_native.h`, the opening's C++
units and the init functions of item 3, and `tools/pc_port/pc_link.py`'s library lists (shared with native-map:
small hunks). Shared: `platform.c`, `runtime.c`. Must not edit `ps2mem.c`, `ps2mem.h`, the host link scripts or the
cache-call and mirror sites (lane native-map); where a unit has both, edit only your lines.

## Hand-back

Commits on `native-lists` (merge main before the final A/B), this file's State updated, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message to main: what is gone, the exit test item by item, what is left.

## State

- 2026-12-02: lane opened by main (branch `native-lists` from 462afce0, worktree `..\worktrees\native-lists`).
- Done (commits on `native-lists`): the frame's command lists keep entries only (render.c: pieces, the natives' jobs,
  the opening's scene jobs, by place; nothing written into the game's packets; main_callback sends a list with
  entries); the packet libraries out of the PC link (`PC_LIBRARY_KEEP` empty); the opening's builders record with
  draw2d.c's calls (the effects' register blocks, sprites, masks, strips, the trail, the dazzle and flare, the fans and
  strips of the core shader, the textures' transfers and register blocks, the PacketUtils environments, the loading
  picture, the sprites of the sprite manager) and write nothing into their display lists; the raw reader
  (`r_list_open_raw`/`read_raw`/`tag`, `ref_events`, the list's DIRECT/REF entries, `dw2_draw_source`) and
  `DW2_D2CHECK` are gone; draw environments, image loads and the stage's register writes are read as pairs
  (`r_state_pairs`); the model natives emit draws; `iop_modules` and init_system's IOP start-up under the PC guard;
  init words guarded: the setprim packets' GIF tags, GSPRM_InitVif1Code, the PacketUtils packets' VIF/GIF words, the
  sprite packet's tag, the particles' VIF codes. `nm` of the US image: no symbol of the exit test's patterns.
- Left: `gif_scan` for the VU programs' kicks (stage cells and briefing map, arrows, battle particles, the scenes'
  engines and ParticleVu1: `dw2_native_draw`): converting them means emitting draws from each translated program's
  output stage (THIRD and the other stage programs, DRAW_ARROW, the particles' program, the five engines, ParticleVu1);
  the other init functions' packet words and native-libs' per-frame builders' VIF/GIF words (list in the Log).
- 2026-12-02, hand-back: commits f44df58b (DW2_SENDHASH), 92504ecd (the lists, the opening, the readers),
  3d69a5cd (d2_packet_end, docs); main has not moved since the branch point (nothing to merge). Tests: the Log's last
  entries and the Progress entry in NATIVE_PLAN.md. Guest helpers: `~/nlist/` (copies in the scratchpad's
  `native-lists` folder).

## Log
- Decided (agent): a measurement for every step of this lane, `DW2_SENDHASH=1` (render_gpu.c's queue): one log line
  per lockstep tick with a hash of every command the drawing thread is given (what a draw is of hashed by its size
  only, since the game's data moves with the port's). Two builds that give the drawing the same commands log the same
  lines, so a change of how the frame is recorded is compared command by command, not only by its 30 or 55 pictures
  (`~/nlist/shcmp.sh A B` on the guest: the first differing ticks). Base runs of the branch point: `$OUT/ab/base-op`.
- Decided (agent): the frame's command lists stay keyed by place (native-hw's decision: the game reserves room and
  fills it later), but nothing is written into the game's packets any more: a recorded piece (r_record_mark,
  r_record_at), a native's job (r_list_job, r_list_mark) and a scene job (r_list_scene) are entries at the place the
  packet or list was written up to; consecutive pieces join while the list's last entry is theirs (not by the
  packet's write pointer, which no longer moves for them). main_callback sends a list that has entries
  (r_list_entries) in place of reading the first DMA tag's count. The natives' VIF fallbacks (the uploads when a
  family is not native: no VU1 has read them since native-hw) are gone. The packet libraries leave the PC link.
- Decided (agent): the opening's builders record with the 2D calls (draw2d.c: d2_list_begin, d2_ref for a block the
  list referenced, d2_direct for one in the list itself, d2_image for a transfer's texels, d2_list_end at the place
  the list was written up to) and write nothing into the list; data recorded at build time, a referenced texel block
  read when played (as before). Where a list is played is unchanged (the step's send).
- Found: a list on the game's stack (WriteFrameBufferImmediate) is begun where an older one lay; the list lookup by
  place found the stale one first (the textures' uploads went into a list never sent again: most of the opening's
  pictures wrong). Lists now remember when they were begun and the latest that holds the place is taken.
- Found: the opening's lockstep run is not repeatable on the loaded guest (load 15): two runs of the branch point's
  own build differ at frames 2700 and 2800 (one each) and in their command hashes from tick ~2690 with the same
  command counts (values, not structure).
- Found: recording a referenced block when the builder runs changed the pictures: the loading picture's sprite
  (g_sprite: the vertical-blank handler and the main loop both step its colours) and the textures' register blocks
  and transfer set-ups are read by the old list at play, after the game went on. Decided (agent): a block the list
  referenced is said by a function of the builder's unit when the list is played (`d2_late(fn, arg)` after
  `d2_ref`: render.c's kind-4 reference; fn uses the same 2D calls on the render thread, which has its own call
  state in draw2d.c), so the data is read when it was read before; blocks written into the list itself are recorded
  when built (nothing changes them before the send).
- Decided (agent): the drawing set-up records (the double buffers' set-ups, set_dimx's DIMX), an image load's set-up and
  the stage's register writes are read as (value, address) pairs, counted by the record's first word or by the
  builder (`r_state_pairs`, dw2_render.h), not as GIF data; the model natives (native_model.c) give the renderer their
  batches as draws (emit: each vertex's S, T, Q, colour, position, depth, fog and "no triangle ends here" as the
  drawing chip took them) instead of a GIF packet.
- Decided (agent): the init functions' packet words are guarded out only where nothing on the PC reads them, function by
  function (the recorders read the (value, address) pairs and data words by field; some tags are read: the trail's PRIM
  in InitLocusData's tag word, the particles' and arrows' GIF tag templates, which the natives' programs read as VU
  data). Done: GSPRM_Init{Gour,GourTex,GourTex_EXT,Sprt,Tile}Packet's tags, GSPRM_InitVif1Code (slot_D03), the
  PacketUtils packets (_GLOBAL_$I$_2PU$g_enableAlphaEnv), CSprite::SSpritePacket's tag, set_vu1_part_data's and
  set_vu1_part_obj's VIF codes and environment tag. Left (each needs its own reading; the PS2 branch shares the code):
  init_fade, init_minimap, init_renew_zbuff_env, init_stbase_head, renew_frame, setup_set_REG, init_stglink_pointer,
  the kanji builders (KMakeSp, KPutsSeat*, KPutsPlRGBSet, KPutsSPControlCaution, KPutsInitSub, KPutsSetRGBAll),
  the option and menu builders (Ls5Make, OBackMake, OMakeMsgVifgt(2), OptionAnimeBackElastic, IYNMake, g_set_DefMenuEnv,
  set_env_4fs, g_set_vifcode4), still_gtmake, the character and stage select (cs_set_rgb0, init_charsel, set_charsel,
  set_stagesel), InitAimingTarget, the event effects (_EventMeteorAnim, _EventSetMeteor, g_EventInitCinemaScope), the
  briefing (Bri_init, Bri_main, Bri_set, g_init_briefing_back, moving_cut_disposal, init_briefing_object), the stage
  clear (stgclear0_init, stgclear0_set), KCNT_DrawCombo, the title and game over (TITLE_LoadDraw, TITLE_BgDraw,
  TITLE_FadeDraw, GOVER_Draw), set_fogc_test, init_draw_model, init_free_model_data, init_all_free_object_data,
  CM2TexManager::MakeRefTexture, CTexture::Create, AddTextureFromDIB, and the per-frame builders converted by
  native-libs, which still write their packets' VIF codes and tags for the PS2 branch.
- Found: the weapons' TEX0 (draw_weapon's DIRECT, kept in the weapon job) is a GIF tag whose register is TEX0_2 itself,
  not A+D; read as a pair it became a PRIM (Free Mode frames 1600-2000 differed). Fixed: the register's word by its
  number.
- Found: SetGsRegster's set-up record carries a primitive in its tag (PRE, PRIM 0), which the GIF reader turned into
  an empty draw before its word; r_draw_env keeps it (the record's second word, bits 14 and 15-25).
- Tests of 92504ecd (US, lockstep; base = f44df58b, the branch point with DW2_SENDHASH): Free Mode against the base
  every command of every tick the same (14,546 ticks), 30 of 30 frames identical, and 30 of 30 against main's
  us_free; the digest differs from tick 2555 by the static data's move: dumps of tick 3000, 510 words differ, every
  one by -0x1040 (the port's data and iop_modules: the game's static data 0x1040 lower). The soak against main's
  us_soak: 30 of 30 frames identical, the digest from tick 1657 (dumps: below). The opening against main's opening
  (build of the late reads, before the weapon fix and the init guards): 55 of 55 frames identical. verify5 of the 33
  edited wave units and 15 legacy units: every wave function matches in five releases; legacy as at the parent (EU,
  FR, DE: 34 exact, 6 failed claims at both). The Windows host builds (not run: Defender). `nm`: clean.
- EU, FR, DE, JP Free Mode (region builds of the branch point and of 92504ecd + the weapon fix, lockstep to 6,100
  ticks, `~/nlist/region.sh`): 30 of 30 frames identical in each; the digests differ from ticks 2555, 2510, 2552 and
  4944 by the static data's move (the same move as US; frames are the regions' test).
- Removed after: d2_packet_end and its calls (wait_vsync, NowLoading, movie_endingfunc: nothing to end); verify5 of
  those three units: all match in five releases.
- The soak's digest move proved: dumps of soak tick 20,000 (base f44df58b, mine): 537 words differ, every one by
  -0x1040. The final build (d2_packet_end gone): Free Mode every command of every tick as the base (13,757 ticks), 30
  of 30 frames identical against main's us_free; `nm` of the US image: 0 symbols of the exit test's patterns.
- The final build's opening (3d69a5cd, no pad, lockstep, no other run of this lane beside it): 55 of 55 frames
  identical against main's opening; the digest differs from tick 5573 (the static data's move).
- CPU time on the guest (real time, US Free Mode 180 s, under the lock, base and mine alternated twice, CPU seconds
  from /proc by thread name): the game's threads (unnamed: game, render, drawing) base 123.4 and 116.2 s, mine 113.6
  and 115.7 s; the whole process base 417.5 and 413.9, mine 413.0 and 395.4 (llvmpipe's threads most of it): no worse
  within the spread.
- The opening's digest move proved: dumps of opening tick 8000 (base f44df58b, the final build): 534 words differ,
  every one by -0x1040.
