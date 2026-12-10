# DW2 PC port: moving from emulated hardware to fully native

As of 2026-11-30. Written from the repository at `main` `3c6c4801`. The working copy of this plan is a Claude doc; this file is the copy agents read.

## 1. Goal and definition of done

The port is fully native when the game's own code asks the PC for pictures, sound and memory directly, and no file in `port/` models a PlayStation 2 chip. Today the game code is native x86, but it still talks to a modelled PS2: it builds DMA/VIF/GIF packets, runs VU microcode, writes to PS2 addresses and loads sound banks into a modelled SPU.

This instruction replaces those layers one at a time, in an order that keeps the game playable after every step.

**Done means all of these are true:**

1. No DMA chain, VIF code or GIF tag is built or read at run time. The game calls a renderer API with meshes, matrices, textures and materials.
2. No VU microprogram is interpreted, pre-compiled or matched by hash. Each one exists as a shader or a C function written from its meaning.
3. No Graphics Synthesizer state exists: no 4 MB GS memory, no swizzles, no GS registers, no privileged-register window.
4. No VU0 register file is replayed instruction by instruction. Vector maths is plain C or SSE.
5. No IOP or SPU2 memory image exists. Sound is a mixer over samples the port loaded itself.
6. No PS2 address is mapped. No RAM window at `0x00100000`, no uncached mirrors, no scratchpad at `0x70000000`, no hardware register pages.
7. No CPU trap rewrites float results to imitate the Emotion Engine.
8. `dmac.c`, `gs.c`, `gs_gpu.h`, `gslib.c`, `vu.c`, `ps2mem.c`, `eefpu.c`, `nanstep.c` and `ee_macros_pc.h` are deleted, and the build no longer runs `vu_compile.py`.

**What stays, because it is file format and not hardware:**

| Stays | Why it is not emulation |
| --- | --- |
| Reading the disc image (`cdvd.c`) | An ISO 9660 reader. The game's files stay on the user's own disc. |
| MPEG-2 decoder (`mpeg2.c`, `movie.c`) | A codec for the movie files. |
| PS2 ADPCM (VAG) decoding | A codec for the sound samples. |
| TIM2/CLUT texture decoding | A one-time conversion of a texture file to RGBA at load. |
| Memory card file layout (`memcard.c`) | A save file format. |
| The game's `rand` | Game behaviour, kept bit-identical. |

The test for any leftover is simple: if the code describes how a PS2 chip behaves, it goes. If it describes how a file is laid out or how the game plays, it stays.

## Progress (kept up to date)

**Decided by Daniel (2026-12-03): the build guest gets Wine and the 64-bit MinGW compiler** (Debian's `wine`,
`wine32:i386`, `gcc-mingw-w64-x86-64-posix`, `g++-mingw-w64-x86-64-posix`). Step 14.4's native Windows executables
run headless under Wine on the guest in lockstep and are compared tick for tick with the Linux build (this PC's
Defender stops them outside Downloads); the 64-bit compiler builds the 64-bit Windows executables.

**Handoff (2026-12-02): a fresh session starts at docs/pc_port/native/HANDOFF.md.**

**Main, 2026-12-10 (latest): Daniel: "Framerates are still choppy and slow"; a handoff for the next session.**
- His log of 4405247fa's build: 160 models, 434k primitives, 21 pictures a second (226 models were 16 before);
  computing the models 0.4 ms (was 7.6), but the game 14.3 ms, waiting for its drawing 24.6, the render thread 23.3,
  the drawing thread 22.6 (10,069 draws), showing 0.5. The game waits for the render thread every picture
  (r_send_settle), so a picture costs game plus render, about 38 ms, three refreshes at vsync 60, and alternating
  refresh counts make it choppy. Directions and tests: docs/pc_port/native/PERF_HANDOFF.md.

**Main, 2026-12-10: Downloads refreshed with the build of 4405247fa (Daniel's word).**
- On Daniel's "Yes, refresh it": five releases, both widths, Windows and Linux, built on the guest (/tmp/rel1210,
  every link 0 failed); a 240 s battle with both mods from the 64-bit Linux release: nothing dropped, no crash,
  51 models in 0.3 ms a picture (skinned on the GPU). All 16 files are the new build's (SHA-256 checked). Replaced
  files and Daniel's last log in `Downloads\Dynasty Warriors 2 - old build 2026-12-10`. Next: his battle log from
  this build says whether the GPU skinning is fast enough on his PC.

**Main, 2026-12-10: standing5's US records at 745d31a37.**
- `~/dw2-baselines/native-745d31a37`: a copy of native-eb0f4774b with us/free and us/soak recorded by 745d31a37's
  build (9086 and 42117 ticks, 30 frames, no float trap; the page shift proved in the entry below). A second run
  checked against them: free and soak PASS, 30 of 30 frames the same. jp/eu/fr/de keep eb0f4774b's records and will
  show the same kind of shift until `tools/pc_port/baselines.sh` records them again.

**Main, 2026-12-10: the battle's models skinned on the GPU with EVERY UNIT DRAWN or NO FOG.**
- Daniel asked "Is the graphics being processed by the GPU or the CPU?" and, told that his crowded battle was
  bound by the CPU's work (his log: 226 models, 513k primitives, 16 pictures a second; 852 models, 1.94M, 5), chose
  "Move it to the GPU".
- Decided (agent): the GPU computes the models' vertices only with EVERY UNIT DRAWN or NO FOG on, and only while
  the drawing thread puts no pictures between two ticks (fps below 120: those need every vertex's place, and the
  CPU path keeps them). With both mods off nothing changes, so the mod-off tests stay pixel-identical. A model with
  a batch that goes on with the strip before it (no PRIM of its own) stays on the CPU. `DW2_SKIN=0` turns the GPU
  path off (tests).
- How: INIT_POLY stays on the CPU (native_model.c init_poly: the bones' screen and light rows, the fog, the near
  cuts). The model thread sends the unit's block (skin_ready: fog, alpha, near cuts, light colours, rows; render.c
  r_skin_unit) and, per batch, its state words, its PRIM and a reference to the batch's quadwords in the model file
  (r_skin). The drawing thread builds the state as for any draw and collects the batches that follow each other
  with one state (render_gpu.c g_skin: a crowd is a few hundred batches a model, ten-odd triangles each); they go
  to the host as one call, dw2_host.h version 12 skin_draw, before any other call into the host (its table is
  wrapped: g_api). vk.c keeps each batch once in a device-local buffer (by address, size and a look at its words)
  and draws a call's batches as one draw with port/host_windows/skin.vert: a table of the batches in the ring,
  searched by the triangle; the shader reads the batch and the unit's block as storage buffers and gives each
  vertex DRAW_POLY's or DRAW_POLY_NW's arithmetic, then the drawing thread's (origin, depth scale, flat colour, the
  "no triangle ends here" bit), in the GPU's rounding. render.frag is unchanged. Weapons follow their unit.
- Guest, lockstep Free Mode with both mods, GPU against `DW2_SKIN=0`, frames at ticks 2000-8000: 5 of 7 identical,
  the character select 95 pixels apart (largest 22), a battle crowd 527 of 138,240 (largest 66, single edge
  pixels). Draws a picture as the CPU path's (19 models: 927 against 925; a draw per batch, tried first, was 5,422);
  the model thread's time for them 0.1 ms against 1.0. On the guest the software GPU does the vertices' work, so
  its pictures a second say nothing of Daniel's PC; his next log will.
- The two runs' digests part at the battle's first tick (5039): a dump of that tick (DW2_DIGESTDUMP) differs in
  1,532 words, every one a pointer into one 770 KB block that lies 0x2b56000 lower in the GPU run (the software
  Vulkan's shader compiler takes mappings of its own, and the system placed the block elsewhere); the game is the
  same, as the frames say. Port buffers keep their order on both paths anyway (vtx is allocated in native_mark;
  r_skin_unit's buffer is the program's; the drawing thread's are allocated at the first skinned unit).
- Mods off: m64_check us free/soak/hfree 4 of 4 PASS. standing5 us free and soak FAIL on the digest alone (free's
  30 frames the same, no float trap), from a proved page shift: the port code grew 40 KB, so the program's data
  starts 0x7000 higher (_edata 0x3f77a to 0x4677a) and the area after its bss 0x10000 higher. Dumps of both builds
  (cd303054e against this one) at Free Mode ticks 2555 and 9100 and soak tick 42000 differ only in words moved by
  exactly 0x7000 (old values 0x267d00-0x2c1110, the globals) or 0x10000 (0x558024 upwards); every other word is
  equal. Decided (agent): standing5's US free and soak records are re-recorded with this build (the next entry
  names them: native-745d31a37); the other releases' records will show the same shift until they are re-recorded.

**Main, 2026-12-09: Daniel's battle log, and a second timing line.**
- His log (64-bit Windows, RTX 4080 SUPER, internal resolution x5, a 6264x3789 window, both mods): menus 59
  pictures a second; the battle 16: the game 9.9 ms, models and stage 34.4 ms (waiting for room 12.4), the
  drawing thread's recording 37.5 ms a picture.
- A second `timing:` line: models a picture and the time computing them (native_model.c dw2_model_time), draws and
  primitives, the time in the host's draw calls and in its showing (render_gpu.c dw2_gpu_timing), decodes, uploads,
  reads. Guest, both mods, crowded: about 2,700 draws of 136,000 primitives a picture; on the guest's software
  Vulkan most of the recording time is its showing (the software GPU's work), so his PC's line decides.
- Tests (guest, US): mod off: standing5 free PASS (Linux 32-bit, 30 frames the same); m64_check free, hfree PASS.
- Downloads refreshed with the build of 85c1bcfd0 on Daniel's word ("Yes, refresh it"): five releases, both widths,
  Windows and Linux, built on the guest (/tmp/rel1209b, every link 0 failed; a 240 s battle with both mods: nothing
  dropped, no crash; that crowd reached 268 models and 11,851 draws of 599,054 primitives a picture). The launcher
  was open on Daniel's PC and could not be written; its bytes and dw2.exe's equal the new build's, so all 16 files
  are the new build's (SHA-256 checked). Replaced files and his battle log in `Downloads\Dynasty Warriors 2 - old
  build 2026-12-09b`.

**Main, 2026-12-09: Downloads refreshed with the build of c37b8ac02, on Daniel's word ("let me know when
it's ready and refresh the download folder").**
- Built on the guest from a copy of c37b8ac02 (~/wt/rel1209, /tmp/rel1209): five releases, 32- and 64-bit, Linux
  and Windows, every link 0 failed; the 64-bit Linux US program ran a battle with both mods (240 s, nothing
  dropped, no crash, timing lines written).
- Downloads\Dynasty Warriors 2: both Windows folders' `DW2 Launcher.exe`, `dw2.exe` and `dw2-<r>.exe` replaced, the
  two Linux archives remade from the old ones with the new programs (12 entries each). The replaced files are in
  `Downloads\Dynasty Warriors 2 - old build 2026-12-09`. ini, saves, game files, READMEs, credits and Daniel's logs
  untouched. All 16 files' SHA-256 equal the guest's, and all are in place after the copy.

**Main, 2026-12-09: models no longer vanish with NO FOG or EVERY UNIT DRAWN; the log times each picture.**
- Daniel: "with both or even one of the new mods on, the game can't display everything. Several models begin
  dissapearing", and "the game is running incredibly slowly within the battle".
- Stage objects (fences, gates, trees, items, banners): native_stage.c kept 1,024 blocks a frame and silently
  dropped the rest; NO FOG needs up to about 1,940 (measured on the guest with a probe). Now 16,384, the block's
  index carried in the mark's high bits (BJOB_MARK), and a full table logs once instead of dropping quietly.
  render.c's list marks keep their 32 bits. native_model.c: bodies up to 8,192 a frame and weapons 16,384 (they
  were 2,048 each; a body's index of 2,048 and more would have taken the weapon bit), indices in the high bits too.
- The nearest units (the player too) and their floating weapons: the VU programs' near-cut constants (4185600,
  4192000, 4166400) are clip z values for SetView's projection with its far distance 12000. NO FOG's far distance
  (DW2_NOFOG_FAR, 120000) moved the cut from about 89 to 311 and more in front of the camera. Decided (agent):
  dw2_near_range (native_stage.c) reads the camera's far distance from its matrix and, past 13000 only, gives the
  z that cuts at the PS2's distance; the stage programs' vf01.w, the bodies' depth range and the weapons' per-vertex
  test use it. Without NO FOG every value is the constant as before.
- The log: every 600 vertical blanks while pictures are made, a `timing:` line (platform.c timing_line): pictures a
  second; a picture's game time, the game thread's wait for the drawing (r_send_settle, now timed), the models'
  and stage's time with its waits for room, and the drawing thread's recording time. Guest (software Vulkan): mods
  off or EVERY UNIT DRAWN alone 43-53 a second; both mods 5-13, nearly all of it the drawing thread. Daniel's own
  log is to say where his time goes.
- Tests (guest, US, 64-bit): NO FOG, EVERY UNIT DRAWN and both, real time, 330 s each: no block dropped, no crash;
  the screenshots show the player and the soldiers at the camera. Mod off (32-bit objects change only in port
  files): standing5 free and soak (us, Linux, against native-eb0f4774b) PASS, free's 30 frames the same; m64_check
  us free, soak, hfree PASS (0 differing ticks; hfree 26 frames identical, 4 from equal commands).

**Main, 2026-12-08: Downloads refreshed with the build of 18185f890, on Daniel's word ("Yes, refresh it").**
- Built on the guest from a copy of 18185f890 (~/wt/rel1208, /tmp/rel1208): five releases, both widths; every object
  identical to the tested build of the entry below (us 2073, jp 2041, eu/fr/de 2086; 32- and 64-bit). The 64-bit
  launcher's manifest names amd64.
- Downloads\Dynasty Warriors 2: both Windows folders' `DW2 Launcher.exe`, `dw2.exe` and `dw2-<r>.exe` replaced; the
  two Linux archives made again on the guest from the old ones with the new programs (the same 12-entry file lists).
  READMEs unchanged (equal to the repo's). The replaced files are in `Downloads\Dynasty Warriors 2 - old build
  2026-12-08`. ini, saves, game files, credits and Daniel's logs untouched. All 16 copied files' SHA-256 equal the
  guest's, and all are still in place after the copy.

**Main, 2026-12-08: EVERY UNIT DRAWN puts every group on the field, and draws up to 3072 units; the frame's
packet buffers get room of their own (the crash it found, and a latent overflow of NO FOG's).**
- Daniel: "ALL units need to be active and viewable on the battlefield"; to the question of a step to 144 groups
  first: "go straight to all of them". A battle loaded with the switch on gets DW2_FIELD_MAX (912) group slots
  instead of the PS2's 145 (include/field_slots.h, port/src/field_slots.c): every group is on the field from the
  start (276 in the US free battle, 330 on the soak's stage, measured; the PS2 has about 20). A slot is a number of
  up to 16 bits: its low byte where the game keeps it, its high byte in a shadow at the same offset (unit_group's
  block, group_info, the groups' snapshots), through DW2_SLOT / DW2_SLOT_SET at every site that stores, copies or
  indexes with a slot (16 016_comalgo/026_unitalgo/046_situmes/071_gagedisp units and 13 legacy units; the legacy
  ones define the PS2's fallbacks in place, having no include path). Decided (agent): only slots whose low byte is
  0-143 are given (4 x 144), so the game's tests of the byte alone (== 145, < 145, >= 145) keep their meaning and
  need no change. Decided (agent): the stage's events go by where the PS2 would have the group (DW2_PS2_OFF_FIELD:
  not on the field, or with every group on it, further than check_player_around brings groups onto it), so story
  events fire as on the PS2 (they push messages and count waits; checked one by one).
- The display: DISP_UNITS_MAX 3072 (every soldier of the biggest battle) and a list of twice that, from the pool,
  now POOL_BIG (256 MB of address space) in a run without a digest. Decided (agent): a run that writes a digest keeps
  the pool's and the slots' old sizes (POOL_SIZE, 128 slots), so the mapping at 0xa4000000 and the digest's
  canonical words are as before; heap.c dw2_heap_pool_size tells disp_slots.c which.
- The crash it found: with both mods on, frames hold 2.4-3.4 MB of the natives' job data (d2_reserve) in the
  frame's packet buffer, whose PS2 room is 448 KB, end to end with the next; the frame ran into the one the renderer
  was reading, and native_stage.c third() walked its broken cells off the end (gdb on the guest, installed today from
  Debian's archive). NO FOG alone does it too (2.58 MB with 128 slots in the soak): a latent overflow of the build in
  Downloads. Decided (agent): in a run without a digest each of the four buffers has 32 MB of its own
  (named_memory.c PACKET_ROOM; address space, used as a frame fills it); a digest run keeps the PS2 layout, so
  lockstep runs with NO FOG still overflow and are not evidence of mod-on behaviour (the unlocked runs are).
  dw2_packet_used logs each buffer's most and any frame past its room. third() stops at its bound (its result is
  the same: such input always ended in `return 0`).
- Decided by Daniel (2026-12-08): "the main focus should be only the 64bit version": mods are built and tested
  64-bit; the 32-bit build stays the mod-off reference (standing5, m64_check).
- Tests (guest, ~/wt/au7, /tmp/au8): verify5 on the 29 game units and 13 legacy units edited, five releases: wave
  28 of 28 (jp) and 29 of 29 (us eu fr de), legacy 16 functions exact, 0 failed claims, in each. Mod off: standing5
  free 5 of 5 on Linux and 5 of 5 under Wine against native-eb0f4774b (digests and 30 of 30 frames the same);
  m64_check free 10 of 10 and soak 2 of 2 (0 differing ticks). Mod on, 64-bit: lockstep free in five releases, all
  groups on the field, no lost slot, no heap damage (DW2_HEAPCHECK); unlocked (3072 slots, both mods) free in five
  releases, the soak (1500 s, heap checked) and Wine: no crash, at most 583 units drawn at once (us), packets at most
  3358 KB of 32768. Lockstep soak with both mods: 30159 ticks, heap clean (its packets past their room, as above).
- platform.c's DW2_UNITLOG probe also logs the groups (alive, on the field, could be).
- Not done: the minimap (017_minimap set_u_info) still shows the PS2's first 144 slots; Downloads not refreshed
  (Daniel's word each time).

**Main, 2026-12-07: Downloads refreshed with the build of 4836be2e6, on Daniel's word ("Yes, refresh it").**
- Built on the guest from a copy of 4836be2e6 (~/wt/rel1207, /tmp/rel1207): five releases, both widths; every object
  identical to the tested build of the entry below (us 2072, jp 2040, eu/fr/de 2085; 32- and 64-bit). The 64-bit
  launcher's manifest names amd64.
- Downloads\Dynasty Warriors 2 (Daniel's layout since 2026-12-06: `Windows`, `Windows 32-bit`, `Linux.tar.gz`,
  `Linux 32-bit.tar.gz`, `START HERE.txt`): both Windows folders' `DW2 Launcher.exe`, `dw2.exe`, `dw2-<r>.exe` and
  README.txt replaced; the two archives made again on the guest from the old ones with the new programs and README
  (the same file lists). The replaced files are in `Downloads\Dynasty Warriors 2 - old build 2026-12-07`. ini, saves,
  game files, credits and Daniel's logs untouched. All 18 copied files' SHA-256 equal the guest's.

**Main, 2026-12-07: two mods of Daniel's and a widescreen sky fix (1afa5ef18, eb0f4774b); in Downloads since the
entry above.**
- EVERY UNIT DRAWN (Daniel: "If a unit is supposed to be able to be on the battlefield, it can now be seen"; then "ALL
  units need to be active and viewable"): a battle loaded with it on gets 128 display slots for units and 128 for
  horses, a 256-entry display list, name plates and per-attacker hit masks past the 64th slot, all from a pool beside
  the heap (heap.c `dw2_heap_pool`, port/src/disp_slots.c). Decided (agent): the pool, not bigger arrays in the
  program: the first build's 856 KB of name-plate arrays moved every heap address the digest numbers by 0xd0000 and
  broke mod-off standing5 (proved with .canon dumps at ticks 5039 and 9100: every differing word off by exactly
  0xd0000), and the old rule stands (no PC branch of a game unit adds static data). The pool is used only by the
  thread that opened it (its `DW2_THREAD_BLOCK`), so the loading thread's other allocations stay in the arena.
- heap.c: GCC turns malloc-then-zero into a call to calloc, so the port's calloc compiled to a jump to itself; the
  32-bit programs hung at tick 5038 the first time anything called calloc (the display slots). calloc now uses
  memalign.
- NO FOG (Daniel: "removes any distance fog so the entire map environment can be seen"): far plane DW2_NOFOG_FAR
  (120000) in battle and events. With the far plane past the PS2's range the stage pushes more than 441 draw links
  between flushes; stage_push_link flushes and leaves StLink 0, and water_object_clip2 wrote through it (a latent PS2
  bug). Decided (agent): a 32768-link list from another block while DRAW DISTANCE or NO FOG reaches past the PS2's
  range (named_memory.c, mapped by the digest like the 441-link one) and a PC guard in water_object_clip2 (verify5
  3 of 3 in five releases with draw_farscene and SetView).
- Sky (Daniel: the sky switched between a full-width and a 4:3 picture in widescreen): draw_farscene's PC branch tiles
  the panorama's strips over the columns beside the 640 and marks them so the renderer does not cut them; nothing
  stretched. **Not yet seen by eye**: the scripted runs' camera never shows sky; Daniel to check in game.
- Tests (each commit's message has them): five releases, 32- and 64-bit, Linux and Wine: standing5 free mod off PASS
  in us/jp/eu/de; m64_check 10 of 10 free and 2 of 2 soak; mod-on runs of each mod in five releases and both widths,
  and the soak with both mods and the heap checked, without a crash.
- FR's standing5 failed at one tick only: the mods' text grew .rodata by a page and every canonical pointer the digest
  numbers moved by 0x1000 (DW2_DIGESTDUMP .canon dumps: every differing word off by exactly 0x1000; frames 30 of 30
  the same). Decided (agent): FR's free and soak records re-recorded from eb0f4774b's mod-off build; standing5's
  records are now `~/dw2-baselines/native-eb0f4774b` (a copy of native-db4edd218 with FR's replaced). Recorded:
  free 9202 ticks, 30 frames; soak 42058 ticks; no float trap. Checked against them: free PASS (Linux and Wine),
  soak PASS (42012 ticks).
- Guest: /tmp is a 16 GB RAM disk; a full five-release test folder takes about 2 GB. Delete finished runs' folders.
- Open with Daniel: groups past the PS2's 144 on the field (nearest 144 first, or all at once), and Japanese voices
  for the US release (dw2.ini voice=undub, movies=subtitled).

**Main, 2026-12-06: Downloads refreshed with the build of a641a3df4, 32- and 64-bit, Windows and Linux, on
Daniel's word ("Yes, refresh it").**
- Built on the guest from a fresh copy of a641a3df4 (~/wt/rel1206): five releases, both widths. 32-bit objects
  identical to the audited 46d2e5856 links and to the tested ones (us 2071, jp 2039, eu/fr/de 2084); 64-bit objects
  identical to the ones m64_check passed. The 64-bit launcher's manifest names amd64.
- The four folders' programs replaced (`DW2 Launcher.exe`, `dw2.exe`, `dw2-<r>.exe`; the Linux `dw2-<r>`), the
  replaced ones moved to `<folder> - old build 2026-12-06`; the two Linux .tar.gz made again on the guest from the old
  ones with the new programs (the same file list) and the old ones moved beside their programs. ini, saves, game
  files, READMEs, credits and Daniel's logs untouched. All 26 copied files' SHA-256 equal the guest's.

**Main, 2026-12-06 (late night): Daniel's report fixed ("Launcher crashes, there's input delay on the menus, and
going into any menu also crashes the game"); in Downloads since the entry above.**
- Launcher (fbaea6462): the 64-bit launcher and dw2.exe carried an x86 Common Controls manifest and stopped at start
  (0xc000007b); build.sh now writes the target's processor into them.
- Menus, 64-bit (cedaf9ed9): the option work area (ocp) kept models, motions and drawing state at PS2 offsets where the
  64-bit structures overlap. Decided (agent): one 64-bit block per option model (`oc_model64`, 0x3400 bytes: model,
  GsMotion at +0x40, Draw at +0x400) and the rest mapped by OC_OFS; code that indexes the message lists from a raw
  pointer uses OC_LIST_AT (the 8-byte-aligned start), views use members. `tools/pc_port/ocp_views.py` checks every
  view against the map (five releases: 0 off, 0 errors).
- FreeDispData, 64-bit (4b3fe1bed): its view of the drawing state was wrong in 64-bit, so every 64-bit model free
  freed the motion and leaked the buffers; leaving Options then broke the heap (the crash on EXIT).
- Input delay (fc9b7384d): fps=120 with V-Sync on a 60 Hz display queued pictures in the FIFO swapchain. Decided
  (agent): with V-Sync the rate is capped at the display's, and where the driver offers present-wait each picture
  waits for the one before it to be shown. The wait is untested on real hardware (lavapipe lacks it).
- Tests: verify5 of every edited unit in five releases; 32-bit objects identical to the audited links in five
  releases; standing5 free 10 passed (Linux and Wine); m64_check 12 passed; the 64-bit Options tour with
  DW2_HEAPCHECK=1, Free Mode and the soak: no heap error, no crash.

**Main, 2026-12-06 (night, last): the 64-bit programs added to Downloads, on Daniel's word ("Give me the 64bit
versions in the downloads").**
- Decided (agent): beside the 32-bit folders, not in their place, so a fault can be tried in both widths: `Downloads\
  Dynasty Warriors 2 PC 64-bit` (`DW2 Launcher.exe`, `dw2.exe`, `dw2-us/jp/eu/fr/de.exe`, the README and credits, its
  own `save folder`; its `dw2.ini` is a copy of the 32-bit folder's with `gamefiles=` naming that folder's `game files`,
  so the discs are not copied twice), `Downloads\Dynasty Warriors 2 Linux 64-bit` and
  `Dynasty-Warriors-2-Linux-64-bit.tar.gz` (made on the guest, runnable modes kept). The 32-bit folders are unchanged.
- Built on the guest from 46d2e5856 with `pc_link.py --m64`, five releases, 0 failed units; every object identical
  to the 64-bit audit's (f316e21e7: us 2071, jp 2039, eu/fr/de 2084 of as many); `dw2.exe` and the launcher
  byte-identical to the audited ones; the five games differ from the audited ones, with the debug information
  stripped, only in the build time the crash log quotes (`__TIME__`) and the PE checksum, so the audit's 64-bit lines
  and m64_check (Progress, "Main, 2026-12-06 (night)") hold for them. The Linux programs carry the 64-bit
  missing-library messages. Every copied file's SHA-256 equals the guest's.

**Main, 2026-12-06 (night, later): Downloads refreshed with the 32-bit build of 46d2e5856, on Daniel's word ("Yes,
refresh it"), for his hand-played battle.**
- Built on the guest from 46d2e5856 (the tree the audit passed plus the host-message and docs commits): five releases,
  0 failed units; the objects against db4edd218's audited 32-bit objects us 2071/2071, jp 2039/2039 identical, eu, fr,
  de 2083/2084 (the event camera fix). standing5 check, Free Mode, five releases against native-db4edd218: Linux 5
  passed, the Windows programs under Wine 5 passed (digest the same, frames 30 of 30 each).
- `Downloads\Dynasty Warriors 2 PC`: `DW2 Launcher.exe`, `dw2.exe`, `dw2-us/jp/eu/fr/de.exe` replaced (the 2026-12-05
  ones moved to `Dynasty Warriors 2 PC - old build 2026-12-05`); `game files`, `save folder`, `dw2.ini`, the README
  (the same as port/host_windows/README.txt) and the credits stay. `Downloads\Dynasty Warriors 2 Linux`: the five
  native programs and port/host_linux/README.txt replace the 2026-12-01 build (moved, with its .tar.gz, to `Dynasty
  Warriors 2 Linux - old build 2026-12-01`); `Dynasty-Warriors-2-Linux.tar.gz` made again on the guest (runnable
  modes kept). Every copied file's SHA-256 equals the guest's build. 32-bit only: the 64-bit programs pass the same
  checks (the entry below) and can be added on request.
- Not run on Windows here (Defender, the standing rule): the hand-played battle is Daniel's.

**Main, 2026-12-06 (night): the final audit passes every line a program or a reading can check, 32- and 64-bit,
five releases, Linux and Windows. Left: Daniel's hand-played battle and his by-eye look at the blur frames.**
- Merged: native-m64-run (1fd6b9081) and native-m64-rel (f316e21e7); both lanes are done, no lane runs. The memory
  reports regenerated on the merged tree (ea37d4a9f: pointers64.md 15 lines, all known and listed; layouts64.md 1573
  types, 596 with a 64-bit layout of their own). Both host READMEs describe the 64-bit programs (8ce68b990).
- `final_audit_all.sh f316e21e7 ~/dw2-baselines/native-db4edd218 64` with `BASE32` = the 32-bit half's objects of
  db4edd218: the five releases build 64-bit (Linux and Windows, 0 failed units: us 2042, jp 2010, eu/fr/de 2055);
  `image`, `run`, `source`, `port`, `packet_words` PASS; m64_check over five releases 27 passed, 3 failed. The
  three are eu, fr and de `ident`, 2083 of 2084 objects identical against db4edd218's 32-bit objects: the camera fix
  0c80898c0 (the entry below: at that commit the one differing object of each was `_SetEvScheduler`'s, and us/jp are
  2071/2071 and 2039/2039 identical here, so the lanes' merges changed no 32-bit object). Every other test PASS: us
  free, soak, open, hfree, hsoak, hopen, user and win (frames 30 of 30 under wine64); jp, eu, fr, de free, soak,
  user, the same simulation in both widths on every compared tick.
- With the 32-bit half (db4edd218, the entries below), every line of section 15 that a program checks passes for
  both widths. The 32-bit lines carry over to f316e21e7 on object identity (us, jp) and on the camera fix's own
  tests (eu, fr, de: standing5 free and soak 6 passed).
- The docs line, read again after the merges: BUILD_PLAN.md's opening names the two widths; the Linux host's
  messages for a missing SDL2 or Vulkan named the 32-bit libraries in the 64-bit program too and now name the
  program's own width and packages (`HOST_WIDTH`, `HOST_SDL_PACKAGES` in host_linux.c; both widths built on the guest,
  the strings checked in each: 32-bit `libsdl2-2.0-0:i386 ...`, 64-bit `libsdl2-2.0-0 ...`); dw2.ini's defaults and
  the launcher hold no removed setting (unchanged since abe2cc02's read). Section 15's boxes ticked except the one
  with the hand-played battle.
- Saves between the widths: checked on paper only, no run. The save structures (SaveBlock, GameFlowStatus2,
  GameStatus) are not among layouts64's changed types, the saved pointer words stay 4 bytes in the 64-bit program
  (`DW2_REL32`, offsets from group_info) and load_comalgo rebuilds them on load. The READMEs make no claim about it.
- Left for Daniel (nothing left that the agent can check): a hand-played battle (Downloads holds the 32-bit build of
  271856a9; a refresh to f316e21e7's needs his word), the blur frames by eye (session scratchpad `native-blur\png\`),
  and any geometry, texture or text bug he finds, which is traced and fixed before the audit is called done. For his
  information: at 16:10 and wider the battle simulates its soldiers as the wider view needs (the entry below).

**Main, 2026-12-06 (evening): the wide picture and the simulation (native-m64-run's finding of 2026-12-05).**
- The finding: US Free Mode hosted at 16:10 differs from the headless run (and from the hosted run at
  `DW2_ASPECT=4:3`) from tick 5225, in both widths. Main's lockstep runs of the 32-bit program of db4edd218 at 4:3
  and 16:10 side by side, `DW2_DIGESTDUMP=5225`: the words that differ are only the units' soldiers' display-frame
  links (Unit + 0x84) and the frame-held state of three soldiers (position, matrices): one soldier has a display
  frame at 4:3 and not at 16:10, another the other way.
- The cause: `unit_algo_one` gives a soldier a place in the display list (`SetDispList`, which hands out the pool's
  display frames: the model, its matrices, motion and collision) when `bInViewVolumeXZ` finds it in the view
  volume; on the PC that volume is as wide as the picture (SetView.c, make_stage_clip_matrix.c). A wider picture
  holds more soldiers, so the limited pool's frames go to others, and what the game simulates in full changes.
- Decided (agent): keep it. Keeping the 4:3 view volume for this test would leave the extra columns without
  soldiers (they would pop in at the 4:3 edges), against Daniel's widescreen rule (no cropping: the wider picture
  shows the battle as it is). The difference is the game's own level of detail working on the wider view, not a
  port fault. At 4:3 the PC program simulates exactly as the PS2 game. The standing tests compare like with like
  (each compares runs made at the same picture shape: standing5's records and checks both through region_run's
  xvfb 1280x800). Nothing to change; for Daniel's information in the final report.

**Main, 2026-12-06 (later): the final audit's 32-bit half passes every line; the European event camera's last
frame fixed.**
- The audit's Windows-under-Wine half ended 9 passed, 1 failed: the US soak, at the same 8 ticks against
  271856a98's outlier record as the Linux half. The audit deletes its run folders, so main ran the same Windows US
  program (`/tmp/audit-db4edd218/w32/win`) again against `~/dw2-baselines/native-db4edd218`: PASS, digest the same on
  42138 ticks. With the Linux half's check of the same record (the entry below), every program-checkable line of the
  32-bit audit at db4edd218 passes, five releases, Linux and Windows.
- **The event camera on the European discs** (found by native-m64-rel through eu's hsoak, commands differing from
  tick 16065 in both widths; its brief's Log has the trace): `_SetEvScheduler`'s European branch lets the camera's
  frame run to its length x 60/50 and the PC steps it by 1 a tick, so it meets the length exactly;
  `playback_camera` clamps only a frame past the length, and its key search runs past the last key into whatever
  follows the camera in the heap (a view straight down and a fov of 1e26 for that tick in the 32-bit program). It
  happens at the end of every event camera on eu, fr and de; US and JP clamp to length - 1, and the PS2's 1.2 steps
  pass over the length. Decided (agent): fix it in the 32-bit program as well (main's call, the lane keeps the
  32-bit programs identical): a frame at or past the camera's length plays the frame before it, as
  `playback_camera` already does past the length, so only the broken tick changes (Daniel asked 2026-12-05 for
  geometry bugs to be fixed; US logic at 60 ticks on every disc). The hunk is the lane's tested one, under
  `DW2_PLATFORM == 1 && DW2_REGION >= DW2_REGION_EU && !DW2_PAL`.
  Tests: verify5 of the unit, five releases match; all five 32-bit links 0 failed; obj_compare against the audit's
  objects: us 2071/2071 and jp 2039/2039 identical, eu, fr, de 2083/2084 (only _SetEvScheduler's); standing5 on
  Linux, eu fr de free and soak against native-db4edd218: 6 passed (the digest does not see the camera; the free
  run's 30 frames the same). So the audit's lines carry over except the eu/fr/de builds and objects, which the
  64-bit half's run on the merged tree builds again. The lane's own test with the same clamp: eu hsoak's commands
  equal on all 38548 ticks.

**Main, 2026-12-06: the 64-bit work split in two lanes; the final audit's 32-bit half run early; the 271856a98
US soak record an outlier.**
- native-m64-run's third run was cut off twice (a usage limit; this PC restarting, which also stops the guest:
  `local-runtime\Start-Dw2BuildGuest.ps1`). Its rest is split: native-m64-run finishes US (done on its branch,
  536a0f17f: m64_check.sh us, 11 tests, 11 passed; CPU per thread, US Free Mode 180 s alternated, game threads 64-bit
  92.1 and 107.3 s against 32-bit 113.3 and 108.6 s); lane native-m64-rel (brief lanes/native-m64-rel.md) takes jp,
  eu, fr, de through m64_check and the five 64-bit Windows programs under wine64 (jp: 9 tests, 9 passed).
- Decided (agent): the final audit's 32-bit half runs now at db4edd218 rather than after the 64-bit merge: main has
  changed only docs since 271856a98, and the 64-bit lanes keep the 32-bit objects identical (obj_compare in every
  m64_check). After the merge the 32-bit lines carry over on object identity; the source, port and packet_words lines
  are cheap and run again on the merged tree.
- `final_audit_all.sh db4edd218 ~/dw2-baselines/native-271856a98 32`: five releases build (Linux and Windows, 0
  failed units); `image`, `run`, `source`, `port`, `packet_words` PASS; standing5 on Linux 9 passed, 1 failed: the US
  soak differs from its record at ticks 14726-14733 only. The same program run twice again equals the audit run tick
  for tick, and the audit run equals the US soak records of 22ae7f19, 3b2708a2, cb2d72e3 and d484b2f0 over their whole
  length; only 271856a98's record has the eight ticks (a stretch that rejoins: a hashed word briefly different in
  that one recording run, made while the 64-bit lane loaded the guest; not reproduced).
- Decided (agent): the audit's standing records are now `~/dw2-baselines/native-db4edd218` (271856a98's, with the US
  soak digest of the audit run; NOTE.txt there says so); 271856a98's are kept as they were. If an eight-tick stretch
  that rejoins shows again in any record, it is chased with DW2_DIGESTDUMP at its first tick in both runs
  (the reruns' dump at 14727 is in /tmp/mainsoak while the guest stays up).

**Main, 2026-12-05 (night): Downloads refreshed with the 32-bit Windows build of 271856a9, on Daniel's word.**
- Daniel asked for a build to try while the 64-bit lane works, and said "Yes, refresh it". `Downloads\Dynasty
  Warriors 2 PC` now holds `DW2 Launcher.exe`, `dw2.exe` and `dw2-us/jp/eu/fr/de.exe`, built at 271856a9 from the
  baselines' objects (`port/host_windows/build.sh`; the 32-bit programs that passed the final audit's 32-bit run at
  d484b2f0 and are unchanged since in behaviour: baselines). The 1 December build's files (`dw2host.dll`, the
  `.elf` images, the old `dw2.exe` and launcher, the README) were moved to `Downloads\Dynasty Warriors 2 PC - old
  build 2026-12-01`; `game files`, `save folder` and the credits stayed. The folder's README is now in the
  repository (`port/host_windows/README.txt`), without the Software renderer it still offered. Daniel's hand-played
  battle can use it; what he reports is traced and fixed before the audit is called done.

**Main, 2026-12-05: native-m64-run's second run merged 04f8f0d4; the CPU measurement after Step 9 (32-bit).**
- The lane's hand-back (its Progress entry, its brief's Log): the 64-bit US program headless digest-equal to the
  32-bit one in Free Mode, the soak and the opening on every tick; EU/FR/DE Free Mode equal, JP to tick 21662; the
  64-bit Windows US program under wine64 equal to the 64-bit Linux one (40672 ticks, 30/30 frames);
  `tools/pc_port/m64_check.sh` runs the 64-bit checks of one commit. The 32-bit objects are identical in every
  release. `final_audit_all.sh SHA BASE "32 64"` now calls m64_check.sh over the five releases.
- CPU per thread after Step 9 (`cpu_threads.sh`, the guest, real time under the lock, US Free Mode 180 s with the
  host, software Vulkan, two runs): the game's threads 112.7 and 104.9 s, the process 458.0 and 453.1 s (llvmpipe's
  fourteen threads about 340 s: the guest's software rasterizer, which a real GPU does not use). Against the
  measurements during Steps 6-8 (game threads 113.6-123.4 s): no worse. The process is higher than then (395-431 s)
  because the guest's 1280x800 screen now gives the 16:10 picture (64 columns each side) to the rasterizer.
- The 64-bit half: the hosted 64-bit program (as a user runs it, without DW2_DIGESTHEAP) dies twice with SIGSEGV in
  draw_stage_by_link_base_main (slot_A183, d2_reserve) a few minutes into Free Mode. Given to native-m64-run's
  third run with the hosted frames, speed and the 64-bit measurement.

**Main, 2026-12-04 (morning): native-m64-run's first run merged cb2d72e3; baselines there; its second run started.**
- The lane's hand-back (its Progress entry below, its brief's Log): the 64-bit US program runs Free Mode headless
  digest-equal to the 32-bit program on every tick (41125); the soak and the opening run to their ends, equal to
  ticks 21236 and 16698. Its 32-bit objects equal main's but heap.o (`DW2_DIGESTHEAP`, off unless set).
- Baselines at cb2d72e3 against d484b2f0: US Free Mode, soak and opening equal on every tick (30/30, 30/30, 53/55,
  the blur); five releases compile with 0 failed; standing5 record 10 passed; and the merge's five Linux programs
  checked against d484b2f0's records (standing5 check): 10 passed, frames 30 of 30 in every release. Main's
  baselines are now `~/dw2-baselines/main/cb2d72e3e` and `native-cb2d72e3e`.
- Second run (since 2026-12-04): the soak and the opening to their ends, Free Mode in the other four releases,
  hosted runs with frames, the 64-bit Windows programs under wine64, then one command for the 64-bit checks.

**Main, 2026-12-04: native-byname merged (runs 2-3); baselines at 3b2708a2 and d484b2f0; the final audit's 32-bit
dry run passes every program-checkable line.**
- native-byname's second run merged 3b2708a2 and its third d484b2f0 (the brief's Log has the lane's tests); the lane
  is done and its files are main's again (AGENTS.md). Section 1 item 1: `packet_words.py` PASS with no read rows,
  `final_audit.py port` PASS (0 sites outside the 26 documented).
- Baselines (`baselines.sh`): 3b2708a2 against 22ae7f19 and d484b2f0 against 3b2708a2 equal on every tick (US
  Free Mode, soak, opening; 30/30, 30/30 and 53/55 frames, the two opening frames the blur's run-to-run variance);
  five releases compile with 0 failed units; standing5 record 10 passed, no float trap. Main's baselines are now
  `~/dw2-baselines/main/d484b2f0e` and `~/dw2-baselines/native-d484b2f0e`.
- New `tools/pc_port/final_audit_all.sh SHA BASE [WIDTHS]`: one command for every section-15 line a program can
  check. At d484b2f0, 32-bit: the five releases build (Linux and Windows); `final_audit.py image`, `run`, `source`,
  `port` and `packet_words.py scan` PASS; standing5 check 10 passed on Linux and 10 passed for the Windows programs
  under Wine. Lines it leaves: the hand-played battle (Daniel's), the docs re-read, dw2.ini and the launcher (read),
  the 64-bit programs (native-m64-run, still running).
- Decided (agent): the audit driver runs on the guest against standing5 records made by `baselines.sh` at the same
  commit, so a pass means the tree audited equals its own five-release records and those equal the previous main's
  tick for tick; this keeps the audit one command a fresh session can repeat.
- The docs line of section 15, read at abe2cc02: dw2.ini's defaults and the launcher hold no removed setting; the
  Windows README's digest passage brought up to the code-range rule; BUILD_PLAN.md opens with the program as it now
  is; video.c's dead GDI picture and PNG writer removed (US under Wine, free and soak: 2 passed). Left for that line:
  the 64-bit programs in both READMEs once native-m64-run is merged.

**native-m64-rel handed back (2026-12-06, branch `native-m64-rel`, main dd56fa6e0 merged in; brief
lanes/native-m64-rel.md).** jp, eu, fr and de through `m64_check.sh <r> "free soak hfree hsoak win w32 user"` (the
US check's tests; the opening is US only), and the five 64-bit Windows programs under wine64:
- jp (at 438cdf5cb): nine of nine PASS: ident 2039/2039, free 41223 and soak 41222 ticks 0 differ, hfree 22625 and
  hsoak 22559 0 differ with every command equal, user 33485 ticks no crash, win and w32 30/30 frames.
- eu, fr, de (final run at 1f05d57b4): every test PASS: free (41156, 41152, 41154 ticks) and soak (41257, 41251,
  41255) 0 differ; hfree (32478, 35305, 35405) and hsoak (34447, 37252, 37314) 0 differ with every command equal;
  user (40675, 40605, 40635 ticks) no crash; win and w32 30/30 frames. ident 2083/2084 in each: `_SetEvScheduler`,
  main's camera fix (0c80898c0), the one object main's own compare lists.
- The fault the lane found: eu, fr and de hsoak's commands differed from tick 16065 (3231, 4338 and 13827 ticks)
  with equal digests. Both widths read past the event camera's last key at the end of every event camera on a
  European disc at 60 ticks (`_SetEvScheduler`'s 60/50 frame limit meets `playback_camera`'s length), each reading
  other memory; traced with temporary builds (command dumps, backtraces of the draws, a watchpoint on the view). The
  lane left the 32-bit program to main, which took the tested clamp (0c80898c0); with it the three hsoak runs have
  every command equal.
- The 64-bit Windows programs, hosted Free Mode 700 s, equal to the 64-bit Linux hosted run on every common tick, 30
  of 30 frames: us 27241 ticks (native-m64-run's check), jp 29724, eu 37554, fr 37670, de 37818; each further than
  its 32-bit Windows program in the same time (24505, 27514, 34562, 34418, 34541). Not run to the pad's end (about
  tick 41150; "Decided (agent)" in the brief).
- The lane changed no program file. Decided (agent): its brief's Log (the tests named per release; the camera fix
  left to main; jp not rerun after the merge; the Windows runs at m64_check's 700 s). Its guest files are deleted;
  native-m64-run-keep/base-* are no longer needed by this lane.

**native-m64-run first run handed back (2026-12-04, branch `native-m64-run`, main d2a4c8278 merged in; brief
lanes/native-m64-run.md).** The 64-bit US program, headless, against the 32-bit one tick for tick with the wide
digest (digest64.c maps pointers by allocation serial; DW2_DIGESTHEAP=1 in both programs): Free Mode equal on all
41125 ticks (PASS); the soak runs 41234 ticks with no crash, equal to tick 21236; the opening runs 22057 ticks with no
crash, equal to tick 16698. Fixed on the way: stage 2b empty (`pc_link.py --m64` without `--keep-going`), the frame
packets and the globals' room; canonical x86-64 layouts for the display model, the battle unit and its frame, the
horse, the field objects, the opening's C++ objects (checked against DWARF by tools/pc_port/m64_dwarf.py);
self-relative words for the model, motion, cloth and envelope packets; CHumanObj's attached object a pointer; the
digest across widths (unchanged words kept, carved records of the cobj heap through include/dw2_carve.h, zeroed
blocks under DW2_DIGESTHEAP). Tests: 32-bit US objects 2070 of 2071 identical to main's (heap.o, the variable's
code), lockstep A/B against main PASS (Free Mode 18963 ticks, the opening 22040); verify5 for every edited unit
equal to main's tree (wave jp/us all, eu/fr/de 664/670, the same six failing at main; legacy failed claims
0/14/39/40/40 as at main); data units 165/165. Left (next run of the lane): the soak from tick 21237, the opening
from 16699, the hosted runs (shot_compare), the other four releases in 64-bit, the 64-bit Windows program under
wine64. For main: platform.c's DW2_UNITLOG reads raw offsets 0x21e0/0x3b0/0xec0 (32-bit only); native_stage.c's
dw2_scene_load has a 64-bit hunk from this lane.

**native-m64-run third run handed back (2026-12-06, branch `native-m64-run`, main acced1b61 merged in; brief
lanes/native-m64-run.md).** Commits 14-20: the player-like 64-bit crash (slot_A183's type-2 link view; heap.c
DW2_HEAPFILL and m64_check.sh's `user` test), views found by the hosted runs (the character select's fog, the item
timers and messages, the minimap's markers, the opening's textures, title and cloths, the stage's vertex-animated
objects and box shadows, the battle particles' corners, the landing smoke), the ending's work area on x86-64, jp
Free Mode equal to its end; sendhash_compare.py (the hosted tests judge frames by the renderer's commands across
widths: Decided (agent), the brief's Log). After the split (native-m64-rel: jp, eu, fr, de and wine64 for five
releases):
- `m64_check.sh us "free soak open hfree hsoak hopen win w32 user"` at 04229db12: **11 passed, 0 failed**: 32-bit
  objects 2071/2071 identical; headless free/soak/open 41124/41228/22040 ticks, 0 differ; hosted free/soak/open
  37061/31566/12541 ticks digest-equal, commands 0/0/16 single ticks differ, frames 26/30, 21/30, 26/55 identical
  and the rest from equal commands; user 37883 ticks, no crash; win (64-bit Windows under wine64) 27241 ticks, 30/30
  frames; w32 24505 ticks, 30/30 frames.
- CPU per thread after Step 9, 64-bit (`cpu_threads.sh`, US Free Mode 180 s hosted, alternated, each started at a
  1-minute load under 6 on the shared guest): game threads 92.1 and 107.3 s (64-bit) against 113.3 and 108.6 s
  (32-bit); the process 342.9 and 413.2 s against 454.3 and 428.8 s: no worse. cpu_threads.sh now measures the
  process in its own folder (it took the newest `./dw2-us` on the guest, which could be another lane's).
- Left: nothing of the US; jp/eu/fr/de and wine64 are native-m64-rel's. The guest keeps
  ~/wt/native-m64-run-keep/base-* (the 32-bit objects for BASE32) and m64us.txt until native-m64-rel hands back.

**native-m64-run second run handed back (2026-12-04, branch `native-m64-run`, main 7c4e796f0 merged in; brief
lanes/native-m64-run.md).** The 64-bit programs against the 32-bit ones, tick for tick with the wide digest
(DW2_DIGESTHEAP=1 in both):
- US headless: the soak (41227 ticks compared), the opening (22037) and Free Mode (41112) equal to their ends (PASS
  each; were equal to 21236 and 16698). Fixed: the event robot's position (slot_E225), BowPlayer's lock as a heap
  offset (dw2_fileptr.h DW2_HEAP32), raw frame offsets in slot_C, A122, A113, A17 and platform.c's DW2_UNITLOG,
  shift_move_90_same_dir's horse motion at 0x58 (a PC_SDK_PATCH pair).
- Free Mode in the other releases, each against its own 32-bit run: eu 41156, fr 41152, de 41154 ticks equal
  (PASS); jp 40585 ticks, no crash, equal to tick 21662. Their wave units (and legacy units the US link does not
  take) got the US legacy units' 64-bit views; Mc2Data keeps its PS2 offsets with the work pointer past the
  object; 044_kanji.h's JP kc.sub_table a 4-byte word. New tools/pc_port/m64_globals.py compares every unit's
  view of one global between the 32-bit and 64-bit DWARF.
- The 64-bit Windows US program under Wine, hosted Free Mode: 52788 ticks, no crash, the digest equal to the 64-bit
  Linux program's on all 40672 common ticks (PASS), 30 of 30 frames identical (host_main.c: the log lock made on
  first use; heap.c dw2_heap_renumber after the C runtime's start-up allocations; both 64-bit only).
- The 64-bit Windows programs of eu, fr, de and jp under Wine, Free Mode run as the headless Linux runs are: equal to
  their 32-bit and 64-bit Linux runs on every tick reached in 700 s (eu 18545, fr 18539, de 20025, jp 13760; PASS).
- Hosted (frames by tick) 64-bit against 32-bit Linux: the soak 39295 ticks equal (PASS), 18/30 frames; Free Mode
  23/30 frames, ticks 13320-14641 differ; the opening 6/30 frames and slow (3592 ticks in 420 s). The skinned
  models were not drawn (native_model.c read the Model's count and items at their 32-bit places; fixed under
  `__SIZEOF_POINTER__ == 8`, a hunk in native-byname's file): now every model is drawn, Free Mode still 23/30
  frames (stage geometry, the character select's background).
- New `tools/pc_port/m64_check.sh [REGIONS] [TESTS]`: the 64-bit checks of one commit in one command (both links,
  both Linux programs, the maps, the runs in pairs, digest_compare and shot_compare, the Windows program under Wine;
  BASE32= for the 32-bit object identity).
- The 32-bit programs: objects identical to the branch point's in all five releases (us 2071, eu/fr/de 2084, jp
  2039); verify5 for every edited unit as at the parent commit.
- Left: jp from tick 21663 (one group's movement byte: unit_algo_one's item flag; leads in the brief); the
  64-bit program's stage geometry and the character select's background (native_stage.c, native-byname); the
  hosted opening's speed and hosted Free Mode's 13320-14641; the hosted soak and opening frames again now that the
  models are drawn. For main: regenerate the 64-bit generated docs (pointers64.md, layouts64.md) at the merge if
  they follow the units; the guest's /tmp filled up once during this run (Wine prefixes, 1.4 GB each; freed).

**Lane native-byname, 2026-12-03 (third run, on its branch; brief lanes/native-byname.md): section 1 item 1's last
words read by name; `dw2_scene_on` gone.**
- **No word the PC reads is a packet word**: packet_words.py PASS with no "read" rows (5 sites in 3 functions -> 0).
  The scenes' frame vertices (a cloth's, an envelope's) are streams the game names, `dw2_scene_stream(p, data, at,
  count, form, cont)` (port/include/dw2_native.h); CClothPrim (include/141_ClothObj.h) and CreateEnvelope write no
  UNPACK or MSCNT on the PC; a flag's strip holds `dw2_stream` where its UNPACK was. sc_decode decodes only the
  files' packets (the model files', the cloth file's: port_words.py's file-format row).
- **`dw2_scene_on()` is gone** with the dead fallbacks behind it in its 24 game units: their PC branches keep only the
  scene path (the PS2 text unchanged in the `#else`, verify5).
- Censuses: packet_words.py PASS (0 outside, 0 read); `final_audit.py port` PASS (0 outside 26 documented).
- Tests: in the brief's Log (US Free Mode, soak, opening against main 3b2708a2f built beside, every tick equal and the
  draw hashes equal outside the opening's run-to-run variance; JP/EU/FR/DE Free Mode; the Windows host builds;
  verify5 for 29 wave and 14 legacy units). Left for main: regenerate pointers64.md at the merge (slot_F47/F48's
  ref_prim rows went with the fallback).

**Lane native-byname, 2026-12-03 (second run, on its branch; brief lanes/native-byname.md): section 1 item 1's port
side, part two: no gif_scan.**
- **Every native output is drawn by its runs' names** (`runs_draw`, native_stage.c): render.c's `gif_scan` and
  `dw2_native_draw`, render_gpu.c's `dw2_draw_native`, `vm_kick` and the clipper's tag walk are deleted. The stage's
  cells and set-ups hold runs (`dw2_run`) where the PS2 had GIF tags (draw_one_cell_image, set_stage_draw_env,
  draw_stage_transparent, set_world_env; no EOP at the batches' close); the stage file's blocks and the model files'
  prim packets have their tags read into runs when laid out at the MARK (`file_run`, a file format); the five stage
  programs, the clipper and the scenes' five engines copy and kick runs; the plane's and the flag's strips are runs
  by name in the game.
- **Censuses**: `final_audit.py port` (port_words.py) **PASS** (27 sites in 13 functions -> 0 outside 26 documented);
  packet_words.py PASS, read rows 17 sites in 11 functions -> 5 in 3 (the scenes' frame vertex packets' UNPACK/MSCNT:
  CClothPrim, CreateEnvelope, CreateFlagData; the lane's next run, then `dw2_scene_on` and the dead fallbacks).
- Tests: in the brief's Log (US Free Mode, soak, opening against main 22ae7f19d beside, every tick and every draw hash
  equal outside the opening's blur; JP/EU/FR/DE Free Mode; the Windows host builds; verify5 for the 8 edited units).

**Lane native-byname, 2026-12-03 (first run, on its branch; brief lanes/native-byname.md): section 1 item 1's port
side, part one.**
- **`native=` is gone** (`dw2_native_on`, `DW2_NATIVE`, dw2.ini's key on both hosts, the game's three calls): every
  family is drawn natively; `dw2_scene_on()` returns 1 until the scenes' fallbacks go.
- **Read by name now**: the drawing set-ups (`r_draw_state(pairs, n, has_prim, prim)` replaces `r_draw_env`; the double
  buffers, set_dimx, SetGsRegster; no tag or VIF code in the image records), the opening's texture transfers (texels
  counted from TRXREG/DPSM; AddTextureFromDIB writes no tag), the trail's PRIM (kept by itself), the shadow's PRIM,
  the stage set-up's program (`DW2_STAGE_*`), and **runs** (`dw2_run`, port/include/dw2_native.h) where the arrows',
  the battle particles' and ParticleVu1's programs copied GIF tags (InitArrow, set_vu1_part_obj, MakeParticleDataPS2),
  drawn by `runs_draw` (native_stage.c) draw for draw as gif_scan drew the tags; the models' output carries the model
  file's batch header by name. native_dev.c (a VIF lister) is deleted. packet_words.py: PASS, read rows 42 sites in 23
  functions -> 17 in 11.
- **Port census**: `tools/pc_port/port_words.py` (`final_audit.py port`): FAIL, 27 sites in 13 functions, all the
  stage programs' and the scenes' kicks still read by `gif_scan` (render.c) and their inputs' tags (third, base_code,
  second, shape4, sm_kick, vm_kick, sh_begin/sh_end, lay_segment, sc_decode): the lane's next run (its State, Next).
- Tests (guest, US 32-bit, main 938834423 merged and built beside, both `DW2_DIGESTREL=1 DW2_SENDHASH=1`, side by side;
  the sendhash hashes the drawing thread's commands per tick, so equal hashes mean the same draws): Free Mode 13,373
  ticks every tick equal, 30/30 frames, 13,343 hashes all equal; soak 32,044 equal, 30/30, 32,006 hashes all equal;
  opening 13,890 equal, 53/55 (2700/2800, the blur), hashes differ only in the blur's windows of both loops
  (2649-2809, 13341-13498, equal command counts), as between two runs of main's program (measured: 19 such ticks);
  JP, EU, FR, DE Free Mode (region builds of both trees, 2010/2055/2055/2055 units, 0 failed; 330 s side by side):
  30/30 frames and every sendhash equal in each (10,335, 13,152, 13,391, 14,050 hashes), no float trap; the digest
  every tick equal in JP, EU, DE (10,365, 13,190, 14,088 ticks); FR's moves from tick 2510 by the static data's
  pointers only (dumps of tick 3000: 510 words, every one a `.data` pointer moved by -0x1000, as earlier lanes saw); verify5: 10 wave units and 6 legacy units match in five releases; packet_words.py PASS.

**Lane native-initwords, 2026-12-03 (second run, on its branch): the census's two gaps the review found.**
- **`packet_words.py`** now sees a GIF tag built 32 bits at a time (two stores into an object's words 2n and 2n + 1
  whose constants or constant parts make a tag, and the register list after it: set_vu1_part_obj's gifTag[0..3],
  CreateFlagData's gif[0..3]) and a read-modify-write of a tag word's EOP or NLOOP through its address or an index
  (FlushCells' `((u32 *)Pinf.last)[20] |= 0x8000`, init_dprint's `*p &= 0xffff8000`). Every documented exception
  names its file, functions and words; a row without a function or value filter, or one that matches no site, is a
  fault of the table and fails the VERDICT. The whole-file rows are gone.
- With the strict table, the first run's sources had **68 run-time sites outside the exceptions in 31 functions**
  (unread words the whole-file rows hid: SetGsRegster's DMA END, the A+D tags in quadword 2 of the stage's register
  writes, which gs_mark never reads, the texture records' tags, the model unit's VIF and tag words, the arrows' VIF
  quadwords, the trail's VIF quadword and A+D tag, the stage cells' packet for the natives off ...). Guarded out
  (PC guard, PS2 text in the `#else`); now **0 (PASS), 0 faults**. **Read on the PC: 42 sites in 23 functions**, each
  word with its reader (packetwords.md "Read on the PC": main's port-side step); 42 numbers, 38 data words.
- Tests (guest, US 32-bit, main b7c663dd merged first and built beside, both `DW2_DIGESTREL=1`, side by side):
  Free Mode 14,468 ticks every tick equal, 30/30 frames; soak 37,069 equal, 30/30; opening 17,262 equal, 54/55
  (frame 2800, the blur's, 3 pixels by 1); JP, EU, FR, DE Free Mode (region builds of both trees, 2010/2055 units, 0
  failed): 15,543, 15,911, 16,314, 16,142 ticks every tick equal, 30/30 each, no float trap; census PASS; verify5: 11 wave units (12 functions) match
  in five releases, the 15 legacy ids as at main (jp 22 exact; us, eu, fr, de 21 exact and 1 failed claim, the
  same at b7c663dd).

**native-libm handed back (2026-12-03, branch `native-libm`; brief lanes/native-libm.md): the game's float maths
are the port's own, newlib's, bit for bit the same in the Linux and Windows programs.** `port/src/newlib_libm.c`
holds newlib's single-precision functions (the text of the PS2's own matched units 260-285: sinf, tanf, atanf,
acosf, asinf, fmodf, powf, sqrtf with their kernels and argument reduction; newlib's cosf), `mathfix.c` the names
the objects use with its finite edges (NaN in as 0, results clamped to the float range); atan2f and logf dropped
(unused). The list, every release, Linux and Windows: acosf asinf atanf fmodf powf sinf sqrtf tanf (no double
function); cosf and sincosf owned too. No link-order change was needed. `tools/pc_port/libm_agree.sh`: the list
check and the agreement test (the programs' own port objects, 4.2 million inputs per function and the edges,
gcc -m32 and MinGW under Wine): identical for all 9 functions under the game's MXCSR and the C runtime's; against
the earlier Linux results (the game's MXCSR) e.g. sinf 18 %, tanf 9 %, acosf 18 % of inputs differ, nearly all by
1 ulp (Log). Tests after merging main
b01a9873 (main's program built here equals the bc6c9a2b9 baselines on all three US runs):
- The maths change little: in a same-layout comparison US Free Mode differs at ticks 8086-8235 only (tanf alone
  makes it), the opening at no tick, the soak at 26386-26389, JP at no tick, EU/FR/DE from tick 7263; frames by
  one-pixel edge moves (US Free 2 of 30, soak 7 of 30, JP 1, EU/FR/DE 5 of 30; largest 203 at an edge, identical to
  the eye; PNGs in the session scratchpad `native-libm\png\`).
- Against main's baselines the digest differs over long stretches that are pointer moves: the port's added code
  moves the image's data 64 bytes and the digest hashes data pointers as image offsets (dumps: every differing word
  -0x40). New baselines are needed at the merge.
- Windows under Wine against Linux: Free Mode every tick and 30/30 frames; opening and soak frames identical
  (but the blur's 2700/2800) and digests equal except windows where the Windows program hashes game numbers
  0x600xxxxx (inside its image at 0x60000000) as code pointers. **For main**: that, and the opening's blur frames
  2700/2800, which differ between two runs of one program.
- Decided (agent): the PS2's matched newlib text copied into port/src (not the library units built for PC);
  exactly the functions the objects use; finite edges for all; no link hunks; an #error guard against FMA,
  fast-math and x87; the test over the programs' own objects (the brief's Log has the reasons).

**Lane native-initwords, 2026-12-03 (first run, on its branch): section 1 item 1's game side, the census and the
guards.**
- **`tools/pc_port/packet_words.py`** (scan, report): every unit pc_link.link_items compiles in five releases
  (10,217 units, 3,205 distinct preprocessed texts), compiled by the guest's gcc to GIMPLE (`-O0
  -fdump-tree-gimple-lineno`: macros, enumerators and constant expressions folded, each statement with its file, line
  and function): VIF codes by command and operands, 64-bit GIF tags by shape, stores into GIF-tag bit-fields, the
  register list after a tag, copies of named template tables (GT_TAG, VGT_TAG, REGSET_TAG ...), comparisons; static
  initialisers listed apart as data. Documented exceptions: numbers of a packet word's shape, and the words the PC
  reads, each with its reader. Generated doc: docs/pc_port/native/memory/packetwords.md. Section 15's game-side check
  of item 1: **`packet_words.py: 0 sites outside the documented exceptions`** (VERDICT line).
- Census: at the branch point 363 run-time sites outside the exceptions in 91 functions; now **0 (PASS)**. Guarded out
  (PC guard, PS2 text in the `#else`): the 2D builders' init words (fade, minimap, kanji, options, menus, briefing,
  character and stage select, stage clear, crystal, shadow, events, aiming mark, stage effects, far scene, the tag
  helpers init_*_tag), and the scenes' packet paths for the natives off (no VU1 since Step 6: they drew nothing).
- **Read on the PC (for main's port-side step), 102 sites in 44 functions**, each row in packetwords.md with its
  reader: the stage natives' inputs (env_mark's MSCAL/MSCNT, the cells' UNPACKs and tags, register writes counted
  by their tag, VU qw 98-107), the model packets (native_model.c draw_batch/emit), the arrows and particles (as VU
  data), the trail's PRIM in its tag word, the scenes' frame vertex packets (sc_decode) and the plane's image, the GS
  records of textures/PacketUtils/SetGsRegster/set_dimx (render.c r_draw_env, dw2_render_play, r_image_load_init).
- Tests (guest, US 32-bit, side by side with the branch point's build, both `DW2_DIGESTREL=1`): Free Mode 9,967 ticks
  every tick equal, 30/30 frames; soak 28,864 ticks equal, 30/30; opening 14,074 ticks equal, 54/55 (frame 2700, the
  blur's, 146 pixels by 1: differs between two runs of one program too); JP, EU, FR, DE Free Mode (standing5 runs of region builds of both trees side by side): 9,013, 9,092, 9,040, 9,000 ticks every tick equal, 30/30 frames each, no float trap; verify5 of every edited unit
  (46 wave units, 23 legacy units): every wave function matches in five releases, legacy as at the parent (eu, fr,
  de: 1 failed claim each before and after). Main moved during the hand-back (native-m64-types' third run): merged (198cd54b); the merged
  tree against main's 9fb8131b built beside: Free Mode 11,275 ticks equal, 30/30, census PASS, the five co-edited units
  match in five releases.

**native-m64-types fourth run handed back (2026-12-03, branch `native-m64-types`, main f98bbc800 merged in; brief
lanes/native-m64-types.md).** Main's three missed views fixed (slot_D311/D319's cloth record words, slot_D324's
texture packet word, four game-object views). The effect lists' objects (include/dw2_listobj.h): every object getList
hands out has its list node (0x18 bytes) and its data 16-aligned at 0x20 on x86-64, each pool's callbacks at one
offset for all its kinds (sheet 0x270/0x278, vu1 part 0xb68/0xb70, cont 0x80, event robot 0x2c0/0x2c8), getList's
elements and AllocListBuff/clearList's sizes to match; the event robot is the list node and the battle unit at 0x20;
the event state `_sMotEveData` (0x9f0 on x86-64, 18 views under 11 names) and the collision object (0x80) named in
every view; 33 SDK-assisted units through PC_SDK_PATCH pairs. Goal 2: four more casts. Tests: five releases' 32-bit
objects identical to main's tree (2042/2010/2055/2055/2055 units, only InitOpening's anonymous-namespace tag), so no
lockstep run; verify5: 145 wave units match in five releases, 63 legacy units fail only where the parent fails;
types disagreeing us 83 -> 81, jp 82 -> 80, eu/fr/de 85 -> 84; pointers64.md "now (64-bit)" 47 -> 25. Left: the
display model (0x21e0), the other C types, goal 2's rest; for main: the data units' static list globals,
ZsortEffectObj and `_sMotEveData` need their x86-64 room (m64_extern_sizes.py does not see statics).

**native-m64-types third run handed back (2026-12-03, branch `native-m64-types`, main fe2941d25 merged in; brief
lanes/native-m64-types.md).** Views that now agree in 64-bit, all five releases: CHumanObj, CEffect3D (0xd4c0 on
x86-64; include/dw2_effect3d.h names the pointers its partial views pad over), the effect sheet (Sheet, 30 views in
65 units: the list node's next/prev at 0x08/0x0c, packets 16-aligned, 0x280 bytes), the game object (prev, next,
pobj: Gobj, Gobject, GObject, StageModel, Obj; 0xb0 bytes). native-m64-data's hand-off: the cloth record's C++ views
read its 4-byte words through `DW2_REL32_IN(T, OFF)` (include/dw2_fileptr.h; a texture packet's word now from the
packet), slot_A49/A56 step through unit_group by 0x16a0 on x86-64; m64_extern_sizes nothing new. The SDK-assisted
units' views (18 with Sheet, the four with the battle unit/group) as PC_SDK_PATCH pairs in pc_syntax.py (PC copy
only). 155_HorseObj.h's vtable entries needed nothing (16 bytes with the function at 8, as `__dw2_vte`). Goal 2: the
address helpers that keep a pointer sum in an integer use `__UINTPTR_TYPE__` (game cast sites 105 -> 82; the rest is
mostly the DMA path's packet words). Types disagreeing: us 99 -> 83, jp 96 -> 82, eu/fr/de 102 -> 85; pointers64.md
"now (64-bit)" 82 -> 47. Tests: every commit's 32-bit US objects identical to main's (debug stripped) and at the
hand-back all five releases' against main fe2941d25 built beside (2042/2010/2055/2055/2055 units, 0 failed, only
InitOpening's anonymous-namespace tag differs), so no lockstep run was needed; verify5 for every edited game unit
(failing only where the parent fails: slot_E193 in eu/fr/de). Decided (agent) calls in the brief's Log. Left: the
other list objects sharing Sheet's node (Effect, SplashSheet, Evrob, ...), the remaining C types, the DMA path's
packet words (main's), the long one-line legacy functions.

**native-m64-port handed back (2026-12-03, branch `native-m64-port`; brief lanes/native-m64-port.md): one switch
builds the 64-bit program; it links and runs 40 ticks, as far as the game side lets it.** `pc_link.py --m64` (and
`--keep-going`) compiles and links everything for x86-64 (position-independent, `-pie`), and `port/host_linux/
build.sh`, `port/host_windows/build.sh` and `pc_win.py` follow the link folder's `width.txt` (x86_64-w64-mingw32 for
the Windows program: it links, PE32+, high-entropy ASLR; not run: the guest has no wine64). Stage 2b checks the
calls with System V x86-64's rules (abi_shims.py 'sysv64': arguments by register and stack place, structures by
eight-byte classes) and records Microsoft x64's (abi_report_win64.json, a stop for pc_win.py), the C library's
size_t calls and the game's calls into port/src. port/src and the Windows host are 64-bit clean (`dw2_word.h`;
heap.c, runtime.c, render.c/render_gpu.c names and references by whole address, the natives, movie.c, mods.c, ...).
The digest across widths: the 64-bit program hashes its four objects in the 32-bit layout (`digest64.c`,
`DW2_WIDEMAP` from `tools/pc_port/digest_map.py`: the unit group 0x14e0 <- 0x16a0 from the DWARF, 82 pointers) and
each pointer as the 32-bit program's canonical word (data and code by symbol, the heap by allocation number from a
32-bit run's `DW2_ALLOCLOG`): its 40 ticks equal the 32-bit run's. **For the 64-bit lanes:** 54 calls pass a
pointer where the callee takes an int or the reverse (TITLE_Init -> CRYSTAL_Init is where the program faults at
tick 40), 96 pass a C library size as `unsigned int`, msPlayMovie passes the movie callbacks as ints, SPrimData is
a file record with a pointer (list in the brief). **For main:** frames of the 64-bit program need
`libsdl2-2.0-0:amd64` and `mesa-vulkan-drivers:amd64` on the guest (it runs with DW2_NOHOST until then), the 64-bit
Windows program `wine64` (Daniel's call). The 32-bit programs are the same: objects identical but heap.o,
platform.o, render.o, native_stage.o; tests below. Decided (agent): position-independent 64-bit code; pc_model's
rewrite the same for both widths; `--keep-going` for a program not to run; x86-64's rules as above; port
definitions keep 32-bit size parameters; a 64-bit arena twice the PS2 heap with 32-byte headers; names by whole
address; the wide digest reproduces the 32-bit digest; the 64-bit program headless on the guest; its crash report
from constructor 102 (reasons in the brief's Log).
Tests before main moved (on the branch point 478f74ce):
- 32-bit objects against the branch point's build: US 2065 of 2070, DE 2078 of 2083 identical (debug stripped);
  the five that differ are heap.o, platform.o, render.o, native_stage.o (meant) and InitOpening (its anonymous
  namespace's tag, now from the file name).
- US Free Mode against `~/dw2-baselines/main/bc6c9a2b9/us_free`: digest equal on 11,789 ticks, 30 of 30 frames
  identical (Linux; the same with DW2_ALLOCLOG on; and the Windows program under Wine).
- US soak against `.../us_soak`: digest equal on all 22,131 ticks the run reached, 30 of 30 frames identical.
- US opening against `.../opening`: digest equal on all 11,340 ticks; 53 of 55 frames identical, 2700 and 2800
  (scene 06's feedback blur, levels 1-3) differ. **For main:** they differ between two lockstep runs of one build
  as well, the branch point's (bc6c9a2b9) included: 2,428 and 3,244 pixels between two of its runs, 126 and 16,836
  between two of this lane's; the blur's frames are not repeatable in lockstep (native-blur's note says they were).
- standing5 free against `~/dw2-baselines/native-bc6c9a2b9`: us, jp, eu, fr PASS (digest same, 30 of 30 frames, no
  float trap); de had no record yet (main was recording it): DE Free Mode against a build of the branch point
  instead: digest equal on 9,118 ticks, 30 of 30 frames identical.
- 64-bit: as above (links with --keep-going; 40 ticks; wide digest equal on all 40).
Final tests after merging main e63700e8 (native-m64-data and native-m64-types merged there; guest):
- 64-bit: every US unit compiles for x86-64 (2042 of 2042); stage 2b 150 calls (54 `pointer`, 96 `widen`), 2 into
  port/src (koeiPlayMovie); the program runs 40 ticks without host and faults in CRYSTAL_Init as before; the wide
  digest (maindata by MainData, gPlayerData by PlayerData 0x30 -> 0x38, the unit group) equal on all 40 ticks.
- US Free Mode against `~/dw2-baselines/main/bc6c9a2b9/us_free`: digest equal on 11,789 ticks, 30 of 30 frames.
- US soak against `.../us_soak`: digest equal on all 29,330 ticks of the baseline, 30 of 30 frames.
- US opening against `.../opening`: digest equal on all 12,095 ticks of the baseline; 53 of 55 frames identical,
  2700 and 2800 by 87 and 9 pixels of level 1 (scene 06, which varies from run to run as above).
- standing5 check free against `~/dw2-baselines/native-bc6c9a2b9`: 5 passed (us 9,085 ticks, jp 9,031, eu 9,004,
  fr 9,018, de 9,129: digest same, 30 of 30 frames each, no float trap).

**Main, 2026-12-03 (late night): the final-audit review's port leftovers; new baselines at 93883442.**
- 93883442: the Windows mmap places the port's blocks from 0xb0000000 down only in digest runs (otherwise where
  Windows chooses, randomised); the crash report dumps arguments that lie in the heap or the image (not the old RAM
  window 0x00100000-0x01ffffc0) and its handlers run on their own stack; frame_parity.c holds only the parity word
  (the SDK copy of check_hit_part reads it); the launcher's one-entry renderer box gone; host_linux.c's header without
  `dw2host.dll`. Against b5be3551 beside it: Free Mode 10,729, soak 23,244 and opening 8,732 ticks every one equal;
  frames 30/30, 30/30, 53/55 (the blur's 2700/2800); the Windows host builds.
- **Baselines at 93883442** (`tools/pc_port/baselines.sh 938834423 bc6c9a2b9`): five releases 0 failed; US Free Mode
  11,121 ticks, soak 26,817, opening 9,974, no crash line, in `~/dw2-baselines/main/938834423`; standing5's records
  (free and soak, five releases: 10 passed, no float trap) in `~/dw2-baselines/native-938834423`. Against bc6c9a2b
  exactly what native-libm reported: the digest from tick 2555 (Free Mode), 1657 (soak) and 5573 (opening) to the end
  (pointers that moved: native-libm's dumps, every differing word -0x40), frames 28/30, 23/30 and 53/55.
- The host READMEs and BUILD_PLAN's diagnostics re-read against the program (5543e48a, a01de09e): switches Step 6
  deleted taken out, the float maths newlib's, Z/C as L3/R3 on Linux; `native=` and its README row are native-byname's.
- A preview of the final audit at 93883442 (32-bit, five releases): `image` PASS (now also: each Windows executable
  DYNAMIC_BASE and NX_COMPAT with its `.reloc`, so Windows places it at random, and the Windows host's only handler
  the crash filter), `run` PASS (randomisation 2, no MAP_FIXED, image/heap/stack moved run to run, signals only
  4, 7, 8, 11 and glibc's 33), `source` PASS (0 pointer uses, 0 mirrors; the sound word's 6 `| 0x20000000` named).
  Left for the audit: item 1 (native-byname), the 64-bit programs (native-m64-run), and the hand-played battle
  (Daniel's).
- **The Windows programs pass the five-release standing tests under Wine** (standing5.sh's new `WIN=DIR`: Free Mode
  and soak against the Linux records in `native-938834423`, the digest canonicalised by DW2_DIGESTMAP): 10 passed,
  frames 30 of 30 in every Free Mode. The first run passed US/EU/FR/DE Free Mode only; the rest differed in closed
  windows (JP Free Mode 312 ticks; soaks 1,948 to 5,399 ticks) where game numbers such as 0x600102xx (group_info)
  fall in the Windows image's code at its preferred base and were hashed as code pointers. win_canon now takes a word
  in the code range as a pointer only at a function's start (the game holds function pointers, never a place inside
  one); digest runs only. Float traps are not surveyed on Windows (DW2_FPESITES is Linux's).

**Main, 2026-12-03 (night): native-m64-port, native-libm and native-initwords' second run merged; the attract loop.**
- Merged: native-m64-port (b7c663dd: the `-m64` switch; port/ is main's again), native-initwords' second run
  (b602c3d6: the census without its two gaps, 68 more unread packet words guarded out; its A/B against b7c663dd every
  tick equal in five releases), native-libm (8b534069).
- **Decided (agent), under Daniel's standing approval of the recommended option: the game's float maths are
  newlib's** (the PS2's own library, port/src/newlib_libm.c) in the Linux and Windows programs. They agree bit for
  bit; against the glibc-built baselines the simulation moves where glibc rounded otherwise (US Free Mode ticks
  8086-8235, EU/FR/DE from tick 7263; frames with edges one pixel apart: native-libm's Progress entry), so main
  records new baselines at the merge. Reason: decision 3's own reason (a comparison with the PS2 stays valid) and one
  set of results for both programs, instead of keeping glibc's rounding, which is the PC library's, not the game's.
- **Decided (agent), same approval: the build guest has the 64-bit packages** `wine64`, `libsdl2-2.0-0:amd64` and
  `mesa-vulkan-drivers:amd64` (Debian 13), for the 64-bit program's frames and the 64-bit Windows program under Wine.
- **Step 9's exit line "a 30-minute attract loop ends with the heap where it started": PASS** at f98bbc80 (US, real
  time under the lock, movies, `DW2_HEAPSPAN=1`, 1800 s): no crash or out-of-memory; the opening ran five times and
  each time "returned with everything it allocated freed".
- The globals native-m64-data found declared larger than defined (situation_data, m_modelArray, gHorseInfo,
  main_gulClutData, maindata, icon_sys, dir_to_block, Fog_inf, g_gsDBuff): a read of every use found no access past
  the defined end in code the PC compiles (the bounds: situation_data's queue `count < 32`, HORSE_MAX 48, the CLUT
  writer's 19456 bytes, `direction % 8`, ...); the larger views are harmless. Nothing to change.

**Main, 2026-12-03 (evening): the 64-bit game lanes' second runs merged, a final-audit tool, lane native-initwords.**
- Merged native-m64-data (0b1a0149; the lane is done) and native-m64-types' second run (f7abc34d). Exit test of the
  merged tree, guest, against bc6c9a2b's build beside it (both `DW2_DIGESTREL=1`, side by side, loaded guest): Free
  Mode 6,791 ticks and soak 11,839 every tick equal, 30/30 frames each; the opening 3,403 ticks equal, 27/29 frames
  (2700 and 2800, the blur's, which differ between two runs of one program too); five releases 0 failed; verify5 of
  the six game units both lanes edited: 6 of 6 functions match in each release. standing5's records at bc6c9a2b
  (`~/dw2-baselines/native-bc6c9a2b9`): free and soak in five releases, 10 passed, no float trap.
- native-m64-types' third run opened (d86ee5ce): CHumanObj, CEffect3D, native-m64-data's leftovers, the C types,
  the SDK-assisted units' views. **Decided (main): the SDK-assisted units stay outside the repository** (the
  matching project's own archive); their PC changes are `PC_SDK_PATCH` entries in pc_syntax.py (the PC compile's
  copy only, so the PS2 match cannot move).
- **`tools/pc_port/final_audit.py`** (cf674271 and after): section 15's lines a program can check. `image` at
  bc6c9a2b: PASS in five releases (item 8's files gone and not included, `nm` clean, no `.vutext`/`.vudata`, PIE,
  `abi_report.json` empty, linux_abi.c and signals.c gone, the SSE mask); `run`: the program, its heap and its stack
  at different addresses run to run (repeated up to five runs, as a 32-bit program's load address has 8 bits of
  randomisation), signals caught only the crash logger's (4, 7, 8, 11) and glibc's own (33); `source` (10,217
  preprocessed units of five releases): one leftover found and fixed, check_hit_part_frame.c's PC copy read the
  frame parity at 0x70003ffc (a `PC_SDK_PATCH` entry: it reads `dw2_frame_parity`). An adversarial review (four
  lenses, a skeptic per finding: 12 findings, 2 confirmed) made the run check repeat on a chance coincidence and the
  source verdict name each `| 0x20000000` that makes no address. **Decided (agent): the source line reads "no
  `| 0x20000000` that makes an address"**: the six left are bit 29 of the sound driver's note word (msSeOn3DEnv,
  msVoiceOn3D, slot_B_voiceoff, slot_C66/67/86), the line's intent is section 1 item 6's uncached mirror, and spelling
  the same bit differently in six matched units would prove nothing. **Decided (agent): `port/tests/ref` stays** (the
  old VU0 replay as port/tests/vu0_equal.c's oracle for decision 3, bit-identical VU0 maths; no program build reads
  port/tests); the audit's item-8 line is about the program's sources.
- Found by the review (not the tool's lines; main's next port items once native-m64-port hands port/ back):
  section 1 item 1 is not yet true: render.c's `gif_scan` reads the VU programs' output as GIF data
  (`dw2_native_draw`), native_stage.c's `env_mark` reads VIF codes; the game still writes packet words nobody reads
  (lane native-initwords, below). The Windows mmap (posix.c) places blocks from a fixed 0xb0000000 down in every run
  (address randomisation for the Windows audit line). runtime.c's crash report still reads arguments in the old RAM
  window 0x00100000-0x01ffffc0 and runs without its own stack. Dead IPU/DMA register words in
  `src/game_cpp/_data/data_only_var.c/_data.c` (never read). port/src/frame_parity.c's second check_hit_part can go
  now that the SDK copy reads the variable.
- **Lane native-initwords opened** (brief lanes/native-initwords.md): a census of the VIF codes and GIF tags the PC
  build still writes (`packet_words.py`, to become item 1's game-side audit check), and those writes guarded out
  function by function where nothing on the PC reads them.
- Two mistakes of main's on the guest: a `pkill -x dw2-us` killed every lane's US runs for a moment (the lanes were
  told; main's exit test was run again); and the messages telling them started a second copy of each running lane
  agent in its worktree for about five minutes (native-m64-types' copy touched the cloth files; stopped, the lanes'
  own agents went on). Lane agents of a workflow are not reached by a message: note in a lane's brief instead.

**Main, 2026-12-03 (afternoon): four lanes merged, the digest made reproducible, two lanes opened.**
- Merged: native-m64-data (77676a3d), native-m64-types (09ee4651: the merged Linux program's .text/.data/.bss
  byte-identical to the parent's), native-win (a55fc1a7: Linux and Windows-under-Wine Free Mode equal to the
  baseline and to each other tick for tick), native-blur (d36f7c03: only the intro's and scene 06's frames differ;
  the Windows program draws the blur as the Linux one does). Memory reports regenerated (70845be0).
- **The lockstep digest was not reproducible run to run, and the game was.** Runs of one program differed in
  stretches (the soak 5626-12904 or windows 244 ticks apart, the opening's windows from about 6800): the canonical
  dumps showed the game's state equal and two words of unit_group hashed differently, the float -1220.0
  (0xc4988000), which the digest took for a pointer into the port's 1 MB packet block when the system happened to map
  the block over that address (about one run in seven; address randomisation and the frame shots' own maps decide).
  Fixed (2583725d): in digest runs the port's large blocks are asked for from 0xb0000000 down, above the arena, as the
  Windows host does; pointers into the stage clipper's list are canonical too (bf7dd69e), and `DW2_DIGESTDUMP`
  writes the words as hashed (digest-N.canon). Six randomised runs side by side then agreed tick for tick. The
  620c06595 soak baseline was one of the bad runs: **main's baselines are now `~/dw2-baselines/main/bc6c9a2b9/`** and
  standing5's records `~/dw2-baselines/native-bc6c9a2b9` (five releases, free and soak; `tools/pc_port/baselines.sh`).
  Five releases compiled with 0 failed; against 620c06595 Free Mode and the opening every tick equal, frames 28/30 and
  53/55 (the blur's: free 2200/2400, opening 2700/2800).
- pc_syntax.py: one folder per SDK-assisted unit's text, reused (bc6c9a2b; 70,000 folders had piled up in /tmp).
- **Decided (agent): the port owns the game's float maths**, newlib's single-precision functions (the PS2's
  library) and fdlibm's double ones, the same code in the Linux and Windows programs (lane native-win found glibc's
  sinf/powf and msvcrt's acos/tan disagree in the last bits): Linux and Windows then agree bit for bit on any
  Windows; the Linux program's results may move where glibc rounded otherwise, which is measured (lane native-libm).
- **Decided (agent): main's -m64 work runs as lane native-m64-port** (the switch, the link's x86-64 checks,
  port/src, a digest that compares a 64-bit run with the 32-bit baselines), beside the second runs of native-m64-data
  and native-m64-types, so the three meet when the game side compiles.

**native-m64-data, second run (2026-12-03): handed back (branch `native-m64-data`, main 478f74ce merged in).**
Brief lanes/native-m64-data.md (State, Log). All in include/dw2_fileptr.h and memory/files.md:
- maindata 0x3e30 (main's decision): the player's unit kept as its offset from unit_group on the PC
  (`DW2_MAIN_UNIT`); every view names it `dw2_player_off` (29 units, three headers).
- Group / group_info and algo_buff, the suspend block's records: their pointer words (the Def at 0x4c, the scenario
  row at 0x3c) are `DW2_REL32`: the pointer on the 32-bit PC (objects unchanged), a 4-byte offset into the static
  data on x86-64, so both keep 0x50 bytes and a save loads in either build. `tools/pc_port/m64_rel32.py` found the
  90 declarations in the five releases' links and rewrote the 400 uses an x86-64 compile refused.
- The stage's vertex animations and water keep the file's offsets on the PC (the vertex list rebased to the
  animation; the game object's word an offset in the game-object block, `DW2_VAN_GOBJ`); CClothData::Create's
  words are `DW2_REL32`, offsets from the record on x86-64 (the cloth classes' readers are native-m64-types').
- Found: the data units define the globals the game keeps pointers in (and zero-filled structures with pointers)
  4 bytes wide; `tools/pc_port/m64_extern_sizes.py` compares every global's definition with the x86-64
  declarations the units use (110 a release) and `--fix` gave the zero-filled ones their x86-64 room in 25 data
  units (four left, each declared larger in 32-bit too: main's).
- Left: the cloth views, the game-object views and two unit_group strides (native-m64-types); group_info's 0x4c
  word in the digest across widths (native-m64-port); rerun m64_extern_sizes.py after the views change.
Tests (guest): every commit's 32-bit objects identical to its parent's or its lockstep A/B equal; final, merged with
main 478f74ce, against main's tip built beside it, lockstep with DW2_DIGESTREL=1: US Free Mode PASS (12067 ticks,
0 differing, 30/30 frames), soak PASS (21204, 0, 30/30), opening PASS twice (9389 and 9466, 0), frames 52/55 and
53/55 where main's own two runs differ at the same frames (1000, 2700, 2800); JP, EU, FR, DE Free Mode side by side
with main's tip built for each: PASS (7160, 9557, 9649, 9014 ticks, 0 differing), 30/30 frames each, no crash;
the final tree's 32-bit US objects identical to the tested build's; verify5 for every edited unit (all match where
they matched at main 478f74ce); data_check of the 25 data units in five releases; every unit of the five links
compiles for x86-64 but 146_EulerClothObj's two (as before); pointers64.md regenerated: no "file offset made a
pointer" row left, "pointer kept in an integer" 31 -> 27.

**native-m64-types second run handed back (2026-12-03, branch `native-m64-types`; brief lanes/native-m64-types.md):
the C++ classes' views agree in 64-bit; goal 2 started.** `m64_views.py` now compiles C++ with
`-femit-class-debug-always` (a class with virtuals had been described only where its key function is, so most C++
views were missing: 132 disagreeing type names in US at the start of the run, not 119) and ignores empty views. Done
(US, all views agree): the cloth object under 13 names (27 views; 146_EulerClothObj's Tick and ctor compile for x86-64
with 141_ClothObj.h's CPtrArray layouts; CEulerClothObj's part 16-aligned at 0x18140), CClothData (64-bit offsets
for lane native-m64-data's loader in the brief), the collision objects, CTexture (its GIF environments 16-aligned),
CEffect2D, the scenes (the vtable slot that eight and then 22 views name `int unknown`), CBaseObj, CTextureManager (39
units), CModelData (0x18-0x20 are counts), CBaseModelObj/CLightModelObj/CModelObj (fog word at 0x120 named so the
derived part starts at 0x124, 16-aligned in 64-bit), CHorseObj, the CPtrArray templates. Goal 2: 54 lines in 31 game
units, every integer cast of a pointer sum/compare/test that goes back into a pointer is `__UINTPTR_TYPE__` /
`__INTPTR_TYPE__` (pointers64.md regenerated on the branch with main bf7dd69e2 merged: 227 lines, "now (64-bit)" 82 against 139). Types disagreeing in
64-bit: us 99, jp 96, eu/fr/de 102. Decided (agent) calls in the brief's Log. Left: CHumanObj
and CEffect3D, ~95 C type names (Sheet's `next` pointer at 8 first), the sums kept in integers and every "pointer
kept in an integer" row, eleven Sheet views and others whose units live outside the repository (main's). Tests: the
32-bit program unchanged (every object identical to main 09ee46519's but InitOpening's anonymous-namespace tag; the
linked .text/.rodata/.data identical) in all five releases, so no lockstep run was needed; verify5 for every edited
unit (failures only where 09ee46519 fails the same).

**native-m64-types handed back (2026-12-03, branch `native-m64-types`; brief lanes/native-m64-types.md): the
first objects' views agree in 64-bit.** Tools: `m64_views.py` (per type name, from the DWARF of a -m32 and a -m64
compile: do the views of an object give every member one 64-bit offset; "hidden pointer" = a view pads over another
view's pointer) and `m64_split.py` (splits each view's padding around the object's pointers and 64-bit alignments,
PS2 text in the `#else`). **Decided (agent): one definition per object is done as views that agree** (the views
name the same offsets differently, so one shared header would mean rewriting the function bodies); 64-bit-only
alignment markers (`aligned(16)` in 64-bit, `aligned(1)` in 32-bit); C++ objects 16-aligned as a whole. Done, all
five releases: the battle unit (0x250: 39 views under 10 names), its motion frame, the unit group (0x14e0: 33 views
under 19 names), CBaseObj, the model object family, CModelData, CFixModelObj, CSdfReader, CPlaneObj2
(CTextureManager 7 of 8); `unit_algo_one.c` compiles for x86-64. Every commit: the 32-bit objects byte-identical
to the parent's (debug stripped), Free Mode A/B identical, verify5. Left: the other ~110 disagreeing type names
(the cloth classes and 146_EulerClothObj first), the casts of pointers64.md (goal 2, not started), four SDK-assisted
units outside the repository (main's; pointer lists in the brief). Final tests (main 099b0fa1 merged): all five
releases' objects identical to main's tree but InitOpening's anonymous-namespace tag; US Free Mode PASS against
620c06595 and tick-equal with main's build; soak 30/30 frames and tick-equal with main's build, which itself differs
from the 620c06595 soak baseline at ticks 16172-16185 and 16416-16429 (the baseline's, for main); opening 55/55
frames; standing5 free PASS jp/eu/fr/de.

**native-blur (2026-12-03): the feedback blur is drawn as the PS2 shows it** (Daniel's decision of 2026-12-02;
lane brief docs/pc_port/native/lanes/native-blur.md, note effects/feedback_blur.md). Commits 0191b8d2 (code),
38989498 (notes). No game unit changed: `SetFeedBack`/`StopFeedBack`/`g_FeedBackPCRTC` already reported screen 0
and the write-back by name, and EN1/ALP come with each display record. `display.c` sends the feedback's state in
order at each double-buffer turn when it changed (`r_display_feedback`, `RC_FEEDBACK`; nothing before the first
feedback); `render_gpu.c` `g_feedback` keeps a history texture per block written back (four in the stage intro, a
pair per field: k = 2; one in the opening: k = 1) and shows frame - [frame x F/128] + [history x F/128] (F = 116 for
ALP 232, 95 for 190) from target 12; the game's frame buffer stays as drawn. No host change (lane native-win's
files untouched; the Windows host builds). Tests (lockstep, Linux, guest):
- US Free Mode against `620c06595/us_free`: digest equal on all 9,762 ticks; 28 of 30 frames identical, 2200 and
  2400 differ: the stage intro (ticks about 2200-2550), trails by eye. MOD_INTRO_BLUR_FIX on: digest equal, 30 of
  30 frames identical (the intro too).
- US opening against `620c06595/opening`: digest equal on all 8,279 ticks; 53 of 55 frames identical, 2700 and 2800
  differ: scene 06 (by 2900 identical again).
- US soak against a rebuild of the branch point: 28 of 30 frames identical, 1400 and 1600 differ (the soak's stage
  intro). Digest (16,512 ticks): equal but ticks 5625-12904, where the dump of tick 8000 shows 533 differing
  words, all pointers into one port buffer that moved by 0x42000 between the runs (group_info and unit_group words
  0x5662xxxx / 0x5666xxxx, nodes 0x20 apart: most likely the stage clipper's link list, `dw2_stage_link_start`,
  memory mapped and not taken to a canonical word as the packet buffers are). Not the blur's: a rebuild of the
  branch point against main's own baseline differs over the same stretch, the same build twice is equal, and runs
  without frame shots (base against branch, to 8,147 ticks) are equal throughout. **For main:** canonicalise that
  buffer in `dw2_canon_word` (named_memory.c, as `dw2_packet_canon`), or the soak's digest will keep moving with
  the renderer's memory maps.
- DE, EU, FR Free Mode, branch against a branch-point build of the same release: digest equal (9,124, 9,005, 9,415
  ticks); only the intro frames differ (DE and EU 2200-2500, FR 2200-2450; EU 2550 and FR 2500 by 1 and 3 levels
  in 2 and 149 pixels, the intro's last mixed frames); 59, 58 and 59 of 66 frames identical. JP (its title is skipped by
  START after 70 ticks): digest equal on 5,558 ticks, frames 4870-4940 differ (the title), 73 identical.
- After merging main at 77676a3d (native-m64-data), the US tests again: Free Mode, MOD_INTRO_BLUR_FIX and the
  opening as above, tick for tick and frame for frame (blur against fix: only ticks 2200-2550 differ, 2550 by 1 in
  2 pixels); the soak against `620c06595/us_soak`: 28 of 30 frames identical (1400, 1600: the intro), digest the
  same pointer stretch 5625-12904 and the windows of 4-14 ticks from 12956 that the branch point's own rebuild
  shows against that baseline. No game unit edited, so no verify5; the Windows host builds (before that merge;
  the merge changed nothing in port/).
- Frames for Daniel (PNG, in the session scratchpad `native-blur\png\`): `free_blur_2250.png`, `free_blur_2400.png`,
  `free_blur_2500.png` with `free_fix_*` (the same ticks with MOD_INTRO_BLUR_FIX); `open_blur_2700.png`,
  `open_blur_2800.png` with `open_base_*`; `de_blur_2250.png` (with `de_base_2250.png`), `fr_blur_2250.png`,
  `eu_blur_2400.png`, `jp_blur_4900.png` (with `jp_base_4900.png`).
- Decided (agent): the game's state, not new renderer calls in the game's units; the state sent in order; histories
  by the block written back; the mix in a target of its own; the products truncated (the host's one-pass blend
  rounds to the nearest and left a grey ghost at 5 / 255 after the intro); no pictures between ticks while the
  feedback runs; histories given back when the feedback is off (the brief's Log has the reasons).

**2026-12-03: native-map merged (e300363f); Step 9 done for Linux (adec08c9, 620c0659); lanes native-m64-data,
native-m64-types and native-win run** (briefs in docs/pc_port/native/lanes/). Main next: the -m64 switch when the
64-bit lanes have the sources ready, Step 9's exit test on five releases and the attract loop, the measurement
after Step 9, the docs and settings items, the feedback blur. Main's baselines: `~/dw2-baselines/main/620c06595/`.

**Step 14.4, lane native-win (2026-12-03): the game is a native Windows executable per release.** `dw2-us.exe`,
`dw2-jp.exe`, `dw2-eu.exe`, `dw2-fr.exe`, `dw2-de.exe`: the game's units, `port/src` and the host compiled by
MinGW-w64 i686 and linked into one PE (relocatable, `DYNAMIC_BASE`, NX; only Windows DLLs: GDI32, KERNEL32, msvcrt,
SETUPAPI, USER32, WINMM, and the Vulkan loader loaded by name). pc_link.py writes `win_plan.json` (every unit in link
order with what stages 2 to 3 did to its object) instead of linking `dw2win.elf`; `tools/pc_port/pc_win.py`
compiles everything again with MinGW and replays those decisions on the COFF objects; `port/host_windows/build.sh`
links (the commands are as before). `dw2.exe` starts the first `dw2-*.exe`, which starts the disc's release in its
place. Deleted: `linux_abi.c`, `signals.c`, the ELF loader and the PS2 address map of `host_main.c`, the launcher's
reservation and fixed image base, `dw2host.dll`, `DW2_WATCHPAGE`, the `port_win` compile. Crashes: an
unhandled-exception filter, the only handler (`DW2_CRASHTEST` under Wine: report, crash log file, exit code 4).
`posix.c` has the few POSIX calls of port/src on Windows; the thread block is the executable's static TLS. The
Windows program's tick digest hashes pointers as the Linux program has them (`DW2_DIGESTMAP`), and
`tools/pc_port/win_ab.sh` runs it headless under Wine in lockstep: US Free Mode against `620c06595`, all 9,762
ticks equal and 30 of 30 frames identical (and against the Linux build of the same tree, after merging main
70845be0: 11,844 ticks equal, 30/30); the opening all 8,279 ticks equal and 55 of 55 frames identical; the Linux
build of the branch the same as its
baseline (all 9,762 ticks, 30/30); all five
releases build (every unit by MinGW, no unresolved name). Decisions (agent): the lane brief's Log
(names without MinGW's underscore, `-mabi=sysv` for C++ members, weak definitions, `#pragma interface`, the
constructors' order, one exe per release, image base 0x60000000, the digest's pointers, anonymous memory high,
`DW2_ASPECT=16:10` in the Wine runs as the Linux program has it under xvfb). **Left for main:** (1) the
float maths: glibc's i386 `sinf` and `powf` differ from MinGW's (and from `(float)sin(double)`) in about 1.4 % and
0.06 % of inputs, and msvcrt's `acos`, `tan` (Wine's or Microsoft's) from glibc's in the last bits of the double;
none shows in Free Mode or the opening (a Linux build with double-based `sinf`/`powf` gives the baselines exactly;
acosf/tanf agree after rounding), but to be bit-identical on any Windows the port should own these functions in
both programs (fdlibm-style, in mathfix.c); (2) a run on Daniel's Windows (his excluded folder:
`tools/pc_port/win_fetch.sh` now fetches `dw2.exe` and `dw2-<r>.exe`); (3) docs: BUILD_PLAN.md (lines about
dw2host.dll, dw2win.elf, signals.c), HANDOFF.md, host_linux.c's header comment. (Main, 2026-12-03: BUILD_PLAN.md
and effects/README.md row 5 done; host_linux.c's header waits for lane native-m64-port, which owns port/.)

**Step 9, main (2026-12-03): the PS2 address map is gone on Linux.** After native-map's 9.1-9.5:
- adec08c9: the renderer names what it draws by its whole address (draw2d.c d2_name, render.c's list lookups had
  masked to the window and read bit 31 as the scratchpad); the game thread runs on the host's stack (`__wrap_main`
  and `--wrap=main` gone). US lockstep against e33f1882: Free Mode and the opening every tick equal, 30/30 and 55/55
  frames (the opening was 25/55 with the host stack and the old masks).
- 620c0659: the frame's packet buffers in port memory at their PS2 offsets (named_memory.c, set_main_callback's PC
  branch), the heap an arena anywhere, no VU section loaded (their five references are plain numbers), PIE by
  default with address randomisation, `ps2mem.c` (now `heap.c`: the arena, the digest's canonical words,
  dw2_big_alloc), `ps2mem.h` and `host_linux/host.ld` deleted. Found by bisecting a Free Mode divergence at tick
  5421 (PIE, not the packet buffers) and a page-protection watch: an alias for an address inside an object
  (`pad_bit_mapping` = `gstatus + 256`) assigned at a linker script's top level is absolute, so a relocatable image
  never relocated it and START read zeros; such aliases are now assigned inside `.data` (pc.ld). **Decided
  (agent):** host.ld goes (the plan's item 7) although the host's data then moves the game's `.data`/`.bss`
  pointers once; proved by dumps. Tests (US, lockstep, against e300363f): Free Mode 30/30, the opening 55/55, the
  soak 30/30 frames identical; digest differences from ticks 2555/5573 proved pointer moves (dumps of Free Mode tick
  3000 and opening tick 6000: 510 `.bss` and 423 heap words, each at the same offset); two runs' process maps: no
  mapping at any PS2 range, the image at a different address each time; `nm`: the only absolute symbols are the five
  VU addresses; verify5: set_main_callback matches in five releases; the Windows host builds.
- The other four releases (guest, lockstep Free Mode, builds of e300363f against builds of the Step 9 tree, each
  with its own disc): JP, EU, FR, DE 30 of 30 frames identical each, no crash or float trap, the only absolute symbols
  the five VU addresses; each digest moves from the tick where the static data's pointers first enter it (JP 4944, EU
  2555, FR 2510, DE 2552), as the US one does (proved by dumps there). Main's baselines at 620c0659 were recorded on a
  loaded guest (Free Mode 9,762 ticks, the soak 33,141, the opening 8,279; every frame): longer ones before the final
  audit.
- **Decided (agent):** the Windows side of Step 9.7 (the launcher's reservation, the RAM section and mirrors in
  host_main.c, `DW2_WATCHPAGE`) goes with lane native-win's rewrite (Step 14.4 deletes the ELF loader that holds it)
  rather than being patched in code about to be deleted.

**native-m64-data (2026-12-03): handed back (branch `native-m64-data`, main 9c82a1b9 merged in).** The data units'
pointer words are typed for x86-64 under the PC guard: 155 tables in 31 units (string and function tables as
pointer arrays, rows as structures, 39 vtables as `struct __dw2_vte`), by `tools/pc_port/data64.py` (plan, apply,
check); data64.md has no row left and all 113 data units compile for the PC in five releases at -m32 and -m64 with
no pointer/integer conversion. File-backed structures (memory/files.md, "State after lane native-m64-data"): on the
PC a relocated word keeps a 32-bit offset and its readers add the base (`include/dw2_fileptr.h`, DW2_FILE_PTR):
done for the motion tables' param, the model header (every relocator in both release groups and both readers), the
free-object files (stage, items, briefing objects and stage; include/020_stage.h), the texture animations, and the
texture loaders' and WriteFrameBuffer's integer addresses. Open: the vertex animations (a game object's address in
a file record's word), the water, CClothData::Create, maindata 0x3e30 (shared with native-m64-types; proposal in
files.md); MotionData207 is native-m64-types'. For main's `-m64` switch nothing in port/ was needed by this lane;
port/src/native_model.c's `nheader`/`nref` views of the model items (a pointer each) must follow the items' 64-bit
layout. Tests: the 32-bit image's sections identical after the data units; verify5 for every edited game unit and
legacy slot (all match where they matched at the parent); data_check_all 180/180 in five releases; lockstep against
main's e300363f baselines: Free Mode PASS 30/30, soak PASS 30/30, opening PASS 55/55; the other four releases'
Free Mode against main 9c82a1b9 built alongside: JP, EU, FR, DE digest PASS (13016, 10077, 10695, 12131 ticks
  compared, 0 differing), 30/30 frames each, no crash.

**Decided by Daniel (2026-12-02): the feedback blur is added after Step 5.** The PS2 blends the previous picture into the new one with
the display circuits in two places: the stage intro (the "stage intro blur" of Step 5's exit test) and opening scene
06. The port has never shown it (the GPU path ignores PMODE.EN1 and the write-back registers;
docs/pc_port/native/effects/feedback_blur.md). Adding it is new pixels with no reference in the port, so
pixel-identical with today's port means leaving it out. Daniel chose (b): add it as the PS2 shows it, as its own change after Step 5, compared by eye (until then the native
work keeps it absent, so Step 5's A/B stays pixel-identical).

* **Decided (agent), 2026-12-02: the sound command words stay (Step 8, item 6's "later").** `045_msnd` and about
  20 legacy units encode note, volume and program changes as 32-bit words into `uSndBatchBuf`, and the mixer
  decodes them (audio.c, `kesSndProcessBatch`): a message format between the game's code and the mixer, defined by
  the game's encoders, not a hardware interface (nothing of the IOP or SPU is behind it, and no line of section 15
  names it). Rewriting 23 units to call `snd_note_on` and the like directly would change no sound and only move
  the same decoding into each caller, so the words stay; the decoder is documented in audio.c.
* **Decided (agent), 2026-12-02: the grey-out follows the game's own arithmetic.** The port's grey-out shader stops
  at the grey, never wraps and uses step 2 in every release; the game's loop overshoots, flips odd differences about
  the grey, wraps bytes and steps 3 in the PAL releases (docs/pc_port/native/effects/grayout.md). The game's code
  defines those pixels, so the native grey-out repeats the loop exactly; it goes in as its own commit, its picture
  differences listed, not inside a pixel-identical one. Daniel confirmed it (2026-12-02).

**The Linux build guest was resized (2026-12-02): 63 GB disk (46 GB free), 31 GB memory, a 16 GB /tmp.** The
restart emptied /tmp; the link evidence now lives on disk (lanes README). The case for it was: with main and four lanes it is the bottleneck,
and its disk most of all: the 16 GB root disk is full (139 MB free at one point; 514 MB after clearing finished
lanes' copies; 7.4 GB of it is `~/dw2-cache` from the matching work, left alone), and `/tmp` (a tmpfs of half the
memory) runs at 80%. Wanted: the disk grown to **64 GB** (`qemu-img resize` of `local-runtime\guest.qcow2`, then
the partition and file system grown inside the guest, which needs root there), and the memory raised from 16 GB to
**32 GB** (`-m 32768` in `Start-Dw2BuildGuest.ps1`; this PC has 95 GB, half free). The processors can stay at 14:
the PC has 16 logical processors. Meanwhile lanes cap themselves at two heavy processes each and clean up after.

**Status, 2026-12-01 (read this first).** Daniel asked for the conversion to run on its own until section 15's
final audit passes (AGENTS.md, last section). Main does Steps 5 and 6 and integrates three lanes
(docs/pc_port/native/lanes/): **native-vu0** (Step 7.2), **native-layouts** (the packet builders' structures, for
Step 6) and **native-tests** (pad scripts and the standing tests on five releases, then Step 8 and Step 10.3), each
in `..\worktrees\<lane>` on its own branch. The Linux build guest is shared; only real-time runs take its lock
(`flock /tmp/dw2-vm.lock`), see the lanes README.

Lanes (2026-12-02, morning):
- **native-layouts**: done, merged (docs/pc_port/native/layouts/).
- **native-effects**: done, merged (docs/pc_port/native/effects/). Found: the port has never shown the feedback
  blur (waits on Daniel, top of this section); the grey-out shortcut differs from the game's loop (decided: the
  game's loop, its own commit); no palette changes under a texture (multi-palette textures: 8-bit + palette lookup
  in the shader; the rest decoded at load); the defocus is a depth of field; `dw2_render.h` lacks target choice,
  mid-pass copies, the previous picture, a post pass with history, indexed textures (effects/README.md).
- **native-tests**: merged at 88c56cf4 (pads for five releases, standing5.sh, Step 10.3 done: no call shims,
  passthrough.c gone; Step 8 sound: PCM at load, bank handles, no libsd batches; the PAL stage-clear hang fixed;
  European play time at 60 ticks; region-conditional audit). Asked to merge main, re-check JP and re-record the
  baselines. Open: FR soak float traps in `SetView` and the SDK's `setScreenClipMatrix`; three region blocks to
  decide by a run (ending stills, event camera keys, interpolate_motion).
- **native-vu0**: merged (ca1cd5aa): 22 inline primitives in C. Main's A/B first showed a late simulation change
  (tick 9738); bisecting and a rerun once the sound followed the ticks under lockstep showed it was the real-time
  sound hole, not the VU0 code: the same build with the switch off and on, 30 of 30 frames and every tick equal.
- **native-memory**: done, merged (below).
- **native-stage**: done, merged (7d6f3111, below); its files are main's again.
- **native-vu1**: done, merged (3cc9422c): the arrows and battle particles off VU1 and the VIF; the frame parity word
  (`DW2_FRAME_PARITY`) in 112 game files. Not done: the opening's C++ scenes (now lane native-scenes).
- **native-scenes**: handed back (branch `native-scenes`, below): the opening's C++ scenes off VU1 and the VIF.
- **native-textures**: handed back (branch `native-textures`, below): every texture and palette from the loaders'
  table, the GS model's memory only for target pictures.
- **native-hw**: handed back (branch `native-hw`, below): the frame's command lists; dmac.c, VU1 and the VIF deleted;
  the translator, the GS memory, dw2_gpu_api and the game's library names left.
- **native-vu1**: handed back (branch `native-vu1`, below): arrows, battle particles and the parity word done; the
  C++ scenes' engines left (proposal in its brief).
- **native-gpu**: done, merged (main, after native-vu0b): the display by name, no sceGs* call, render_gpu.c,
  dw2_gpu_api by name.
- **native-lists**, **native-map** (opened 2026-12-02 from 462afce0): Step 6's last part (the opening's lists and the natives' jobs without packets; `nm` clean) and Step 9 items 1-7, 32-bit (the address map taken apart). Baselines: `~/dw2-baselines/main/68b20760`.
- **native-map**: handed back (branch `native-map`, below): Step 9.1-9.5 done on 32 bits (registers, scratchpad, mirrors unmapped; no cache call; zero-initialised locals; the heap an arena); the host stack, 9.6 and 9.7 wait for the renderer to stop masking addresses.
- **native-lists**: handed back (branch `native-lists`, below): no packet anywhere (the lists as entries, the opening's builders
  record, the readers and DW2_D2CHECK gone, `nm` clean); left: gif_scan for the VU programs' kicks, other inits' packet words.
- (done) **native-gpu**, **native-libs**, **native-vu0b** (opened 2026-12-02 from 8ffe73f5): Step 6's port side (the
  display set-up, `dw2_gpu_api` as the renderer interface, gs.c folded into render.c, every `sceGs*` call); Step
  6's game side (the builders record renderer commands: no `sceDma`/`sceVif1Pk`/`sceGifPk`); Step 7.2's rest (the
  VU0 interpreter deleted). Baselines: `~/dw2-baselines/main/40b703d4/{us_free,us_soak}`.
- **native-vu0b**: done, merged (4948e5f5; main's baselines re-recorded there: `~/dw2-baselines/main/4948e5f5`): no VU0 interpreter, register file or replay in the
  build; the resident routines are C functions of their inputs; no `sceVu0*`/`sceVpu0*`/`dw2_vu*` symbol. Main's baselines
  after the merge differ from 40b703d4's in heap pointers (below).
- **native-libs**: done, merged (2026-12-02; main's baselines to be recorded again: the static data -0x40): every game unit's `sceVif1Pk*`/`sceGifPk*`/`sceDma*`/
  `sceDev*` call replaced under the PC guard (the builders record renderer calls through `port/src/draw2d.c`; the
  frame's sends are `r_send`); the units 216-219 out of the PC link; the opening's raw display lists (r_list_read_raw)
  and the port's own packet use left (below).
- **native-hw2**: done, merged (40b703d4): the translator on named state (gs.c's GIF parser and
  register model gone), no GS memory, the grey-out by the game's arithmetic; the display set-up, dw2_gpu_api and
  the game's library calls left.

**native-lists (2026-12-02): Step 6's last part: no packet anywhere; the opening's builders record; the readers gone.**
Branch `native-lists` from 462afce0 (main has not moved since). The frame's command lists (render.c) keep entries
only: a recorded piece, a native's job and an opening scene's job, each at the place the game had written up to
(native-hw's ordering by place kept: the game still reserves room for the natives' job data and fills it later);
nothing is written into the game's packets or display lists, main_callback sends a list that has entries
(`r_list_entries`), and the packet libraries are out of the PC link (`PC_LIBRARY_KEEP` empty). The opening's ~40
builders (the effects' register blocks, sprites, masks and strips, the trail, the dazzle and flare, the core shader's
fans and strips, the textures' transfers and register blocks, the PacketUtils environments, the loading picture, the
sprite manager) record with draw2d.c's calls under the PC guard (`d2_list_begin`, `d2_ref`, `d2_direct`, `d2_image`,
`d2_list_end`); **Decided (agent):** a block the old list referenced and the game may change before the list is played
(a texture's register block and transfer set-up, the sprites, the loading picture's sprite) is said by a function of
its unit when the list is played (`d2_late`), since recording it when built changed the pictures (most of the
opening's frames). Deleted: the raw reader (`r_list_open_raw`/`read_raw`/`tag`, `ref_events`, the lists' DIRECT and REF
entries, `dw2_draw_source`), `DW2_D2CHECK`, `dw2_render_gif(_now)`; the draw environments, image loads and the
stage's register writes are read as (value, address) pairs (`r_state_pairs`), the model natives emit draws;
`iop_modules` and init_system's IOP start-up under the PC guard; the setprim, PacketUtils, sprite and particle inits
write no VIF codes or GIF tags on the PC. A measurement for every step: `DW2_SENDHASH=1` (render_gpu.c), a hash of the
drawing thread's commands per lockstep tick (`=TICK`: that tick's commands), compared between two builds. Tested
(guest, Linux, lockstep, under other lanes' load 10-15): US Free Mode every command of every tick as the branch point's build (DW2_SENDHASH)
and 30 of 30 frames identical against main's us_free; the soak 30 of 30 against us_soak; the opening 55 of 55 against
main's opening (the final build, 3d69a5cd, alone on the guest's lane side); every digest moved only by the game's static data, -0x1040 (dumps of Free Mode tick 3000:
510 words, of soak tick 20,000: 537 words, of opening tick 8000: 534 words, every one by -0x1040); EU, FR, DE, JP Free Mode 30 of 30 frames each
against builds of the branch point; verify5: every edited unit as at the parent in five releases (wave all match;
legacy EU, FR, DE 6 failed claims before and after); the Windows host builds (not run: Defender); `nm` of the US image:
no symbol of sce(Dma|Vif|Gif|Gs|Dev|Vu0|Vpu), dw2_gs_, dw2_gif_, dw2_dma_, dw2_vu, iop_; CPU time on the guest (real time, US Free
Mode 180 s, under the lock, alternated): the game's threads 113.6 and 115.7 s against the branch point's 123.4 and
116.2, the process 413.0 and 395.4 against 417.5 and 413.9: no worse within the spread. Left: `gif_scan` for the VU programs' kicks (the
stage, arrow, particle and scene natives' output, as the programs left it for the drawing chip); the packet words
of the other init functions and of native-libs' per-frame builders (the brief's Log lists them).

**native-map (2026-12-02): Step 9, 32-bit, first part: the register pages, the scratchpad and the mirrors unmapped;
no cache call; every game local zeroed; the heap an arena.** Branch `native-map` from 462afce0, main merged at
af213b52. Unmapped (Linux and Windows hosts): the EE register page, VU memory, the scratchpad, both uncached
mirrors; their named uses in `port/src/named_memory.c` (the frame parity word, the stage clipper's list and, found
only by the survey, 016_comalgo's data word `enemy_for_check_org` = 0x70000000: move_comalgo's snapshots).
Deleted from the PC build: every FlushCache/iFlushCache call (nm -u of every object: none), platform.c's empty
definitions. Game units are compiled with `-ftrivial-auto-var-init=zero`. One place behaved differently with zero:
CollisionDetectUnitLine's `up` (z and w never set; the outer product's 0 * up.z is 0 on the EE, a NaN on the PC
when the stale word was a NaN pattern; it is also what trapped floats in EU/FR/DE Free Mode, dw2m_OuterProduct).
**Decided (agent):** guarded to 0 in source, as the EE computes; the US soak therefore differs from main's soak
baselines from tick 32436 (bisected to that one unit; main's soak baseline to be re-recorded). The game's stack
stays in PS2 RAM (`--wrap=main`): on the host's stack the simulation was the same, but 30 of the opening's 55
frames differed, because draw2d.c's d2_name reads bit 31 of a stack object's address as the scratchpad. The heap
is `heap_arena` (ps2mem.c): in the window by default; anywhere with DW2_HEAPAT or HEAP_ANYWHERE (proved with
dumps of single ticks, `tools/pc_port/dump_compare.py`: every differing word a heap pointer at the same offset;
frames identical). The tick digest hashes pointers into moved memory as their window addresses (`dw2_canon_word`;
DW2_DIGESTREL=1 for layout-free offsets). `pc_link.py --pie` links a relocatable image (text relocations; off by
default); the Windows loader relocates an ET_DYN image (built, not run: Defender). Not done, waiting for the
renderer to name what it draws by whole addresses (render.c `list_sent`/`r_list_entries` `& 0x0fffffff`, draw2d.c
`d2_name` `& 0x01ffffff` and bit 31; main's files): the host stack, the heap anywhere by default, PIE and address
randomisation, the frame's packet buffers off 0x100000, the VU sections off the window, then Step 9.7's deletions
(ps2mem.c, ps2mem.h, host.ld, the launcher's reservation, linux_abi.c's PE header copy, DW2_WATCHPAGE). Tests
against main's baselines of e33f1882 (guest, lockstep): US Free Mode every tick equal, 30/30 frames; the soak
equal to tick 32435, then the guard, 30/30 frames, no fault; the opening (alone) every tick equal, 55/55 frames;
JP, EU, FR, DE Free Mode against e33f1882 builds: digest equal, 30/30 frames each, no float trap; the attract loop
(30 minutes, real time, movies): no fault, five openings returned with everything they allocated freed. verify5:
every edited unit matches as at its parent in five releases. Details: docs/pc_port/native/lanes/native-map.md.

**native-vu0b (2026-12-02): Step 7.2's rest: the VU0 interpreter deleted, the resident routines as C functions.**
Branch `native-vu0b` from 8ffe73f5 (main 50be5a61 merged). `port/src/native_vu0.c` holds SIN, COS, SIN_COS, ATAN2,
ROTZYX(_TRANS) and ROT_MATRIX_X/Y/Z as `dw2m_*` functions of their arguments on call-local registers (the
interpreter's float arithmetic under the game thread's MXCSR), init_vu0_regs's constants a static table
(EE_VU0_INIT_REGS compares the game's rows with it). `port/include/ee_macros_native.h` now defines every primitive
of include/ee_macros.h without the replay: the resident calls, the cloth's Euler and cylinder-collision blocks
(what they pass between functions named: `dw2n_collision`, VF10-VF28 from vu0LoadMatrix; `dw2n_cloth`, the VF4.w and
VF7.w the blocks store without computing; CollideWithParticle's registers a local of its PC branch),
ee_vu0_store_vumem (to native_stage.c's VU1-register store, `dw2_stage_vu1_word`), the opening's core-shader blocks
and CVector3N::MulAdd (their units' PC branches call the forms), the SDK device code's raw VU0 register macros (a
logged no-op: no VU0) and the EE kernel macros. Traces of the replay (DW2_VU0TRACE plus a constant check at every
VCALLMS; the attract opening with its cloth, Free Mode) found every constant a routine read to be init_vu0_regs's and
no value passed between primitives but those named. Deleted from the build: `port/src/vu.c`, `dw2_vu0.h` and the
`dw2_vu0` state, `ee_macros_pc.h`, runtime.c's DW2_VU0TRACE; deleted: `tools/pc_port/ee_macros_pc.py`,
`vu0_liveness.py`; the interpreter, the replay and dw2_vu0.h are kept in `port/tests/ref/` as the equality test's
oracle only. **Decided (agent):** the libvu0 names go at the link: `pc_link.py` (`libvu0_names`) renames every
object's `sceVu0<Name>` and `sceVpu0Reset` to `dw2m_<Name>`, which `vu0lib.c` defines (a header renaming them in the
sources would rename the game's C++ CS::sceVu0ViewVolumeClip before stage 2 pairs it, which then localizes it).
Tests: `port/tests/vu0_equal.c` (`tools/pc_port/vu0_equal.sh N ELF [only]`): 48 forms, 20,000 cases each, 1,390,284 in all, 0 differ (the
routines against the interpreter running the game's own VU0_MPG_Start read from the executable; the rest against
the replay; register file at random; denormals, signed zeros, Inf/NaN patterns, the largest values). verify5: the
five edited game units and slot_A247 match in all five releases. Lockstep against main's baselines of 40b703d4
(US) and builds of 75f3c47f (other releases), every frame identical: US Free Mode 30 of 30, the soak 30 of 30, the opening (`PAD=/dev/null`) 55 of 55 against
native-hw2/91efbdaa, EU, FR, DE, JP Free Mode 30 of 30 each; the digest differs only by pointers the change moved
(DW2_DIGESTDUMP, every differing word by the same amount): the port's BSS is 38 KB smaller, `_end` crosses a 64 KB
line and the heap (start rounded to 64 KB, ps2mem.c) starts 64 KB lower in every release; FR's data also moves
down a page (.rodata 0x778 bytes smaller) and JP's 64 bytes. So main's baselines need recording again after this
merge. (Before 50be5a61 was merged, the opening's simulation itself moved with the heap's address, at tick 2810;
with the vertical blank on the game's thread it no longer does. Details: the brief's Log.) The Windows host builds
(not run: Defender).
Left: `sceVu0MemReadQ/WriteQ` (devvu1, native-libs') are renamed `dw2m_MemReadQ/WriteQ` by the same link rename;
the device units' raw macros are a logged no-op until native-libs takes those units out of the link.

**native-gpu (2026-12-02): Step 6's port side: the display by name, no sceGs* call, the renderer's back end and its
host interface by name.** Branch `native-gpu` from 8ffe73f5 (main 50be5a61 merged at d9036232). The display is named
state of the renderer (`r_display`, `port/src/display.c`): the screens shown and how they mix, interlace and field
mode, each screen's buffer and rectangle, the feedback's write-back (kept by name, still not drawn: Daniel's
decision). Every `sceGs*` call of the game is a renderer call under the PC guard (33 wave units, 14 legacy):
`r_display_reset`, `r_dbuff_init/_swap` (the opening's `r_dbuff1_*`), `r_half_offset(2)`, `r_display_put` and
`r_display_word` (the feedback's register writes), `r_display_field` (the field bit read at 0x12001000), `r_vsync`
(main's `dw2_vblank_wait`), `r_sync`, `r_draw_env`, `r_image_load(_init)`, `r_image_store(_init)`. **Decided
(agent):** the game's double-buffer and image records keep their layout (its code reads and changes their words),
so the port fills them as the SDK's library did and reads them by name where they take effect. The graphdev units
are out of the PC link, nothing reads 0x12000000 and the page is not mapped (ps2mem.c, the Windows host);
`g_InitPCRTC` has a plain C name; `gslib.c` is gone (into render.c). `gs.c` + `gs_gpu.h` are `port/src/render_gpu.c`
(the drawing thread, the translator, the frames shown). `dw2_host.h` version 11: a draw names its material
(texture use, alpha and depth tests, the blend's terms, fog, alpha bit, ...), `texture_copy` its alpha
(`dw2_gpu_texalpha`); the pixels' arithmetic stays the game's in the shader (documented: `render.frag`; `gs.vert`
and `gs.frag` are `render.vert`/`render.frag`). `DW2_OPT_RENDERER` and the `renderer` setting are gone. Tested on the
guest (Linux, lockstep), the merged d9036232: US Free Mode against main's baseline 40b703d4 every tick equal
(12,860) and 30 of 30 frames identical, the soak every tick equal (24,932) and 30 of 30, the opening (alone) against
native-hw2/91efbdaa every tick equal and 55 of 55; with the JP fix (34a85d0b) US Free Mode again 30 of 30 and
every tick, EU, FR, DE Free Mode against builds of 40b703d4 every tick equal and 30 of 30 frames each, JP 30 of 30
frames, its digest differing from tick 4944 by the static data's move only (dumps of tick 5000: 510 words, every
one by -0x40). Found and fixed: the Japanese PutKanji and KanjiLoadUV keep their image set-up record on the stack,
whose tag words the library filled field by field over stack garbage; **Decided (agent):** the port writes the
tags whole; the Windows host builds (not run: Defender); verify5 for all 47 edited
units as at the parent; `nm`: no `sceGs`, `dw2_gs_`, `dw2_gif_`, `dw2_dma_` symbol (31 of Step 6's patterns left,
all native-libs': sceDma, sceGifPk, sceVif1Pk); CPU time on the guest (Free Mode 180 s, against main 50be5a61) no
worse within the spread: game threads 114.5 and 114.9 s against 111.2 and 117.5. Found: the opening's lockstep run is not repeatable beside another
game run (once: a shifted timeline from tick 2100); alone it matched every time. Left: render_pk.c, gif_scan,
direct_scan and the `r_list_*` reader lose their callers as native-libs goes on; the GS's arithmetic in the
renderer's state word and the shader (the documented exceptions); docs/pc_port/native/memory/registers.md and
mirrors.md are not regenerated (memory_report.py).

**native-hw2 (2026-12-02): Step 6's end, second part: the drawing state by name, no GS register or GS memory.**
Branch `native-hw2` from e4fa5b2e (baselines of it recorded in `~/dw2-baselines/main/e4fa5b2e/{us_free,us_soak,
opening}`). render.c reads a drawing-state word that is no part of a material into named fields (`r_state`,
groups R_ST_*: target, depth buffer, scissor, origin, texture alpha, fog colour, a transfer's set-up ...), and the
GS thread's queue carries only renderer commands; gs.c keeps the drawing state as named fields and the GPU
translator draws from them: `reg_write`, the GS register struct and `gif_qwords` (the GIF parser) are gone, and so
are the raw GIF fallbacks (none taken in the tests). The GS model's memory is gone: the crystals' copy of the shown
frame goes into the texture table (`tn_store`, stored 5:5:5:1 as the readback did), a load into a buffer's place
goes into its target (`g_load`: its own format as its pixels; zeros in another format clear the blocks they fill;
anything else gives the target up), a new target starts black, textures and palettes come only from the table, the
opening's StoreImage and the frame dumps read the targets; what stays is the game's buffer arithmetic (`blk_of`:
which block a pixel lies in, to know which targets a load or a texture crosses). The grey-out follows the game's
loop in the shader (its own commit, 405875bb, picture differences listed there: only the grey steps). Removed
diagnostics: DW2_GSLOG, DW2_GSCENSUS (census_run.sh), DW2_TEXPROV, DW2_VRAMDUMP, DW2_TEXSURVEY, DW2_TEXNATIVE. The
port's dw2_gs_* names are dw2_draw_*. Tested (US, Linux, lockstep): after each step Free Mode 30 of 30, the soak 30
of 30 and the opening 55 of 55 frames identical against the baselines of the step before; the digest every tick
equal until the GS memory went, which shrank the port's data and moved the game's static data by -4160 bytes
(dumps of tick 3000: 510 words differ, every one by -4160, the pointer words the first part found); lane
baselines after it: `~/dw2-baselines/native-hw2/91efbdaa`. Left (the brief's State): the display set-up (PMODE/DISPFB
still read at 0x12000000; it moves with the game's sceGs* calls), dw2_gpu_api as the renderer interface, and the
game's library calls: 59 symbols of the exit test's patterns remain, all the game's (from 76). Hand-back tests
(f118c4b2): US Free Mode 30 of 30 frames identical against e4fa5b2e; EU, FR, DE, JP Free Mode 30 of 30 against
builds of e4fa5b2e (digest: the same static data move, EU dump of tick 3000: 510 words, all by -4160); the Windows
host builds (not run: Defender); performance on the guest no worse within the spread for the game's threads
(process +2.4%, the software rasterizer).

**native-hw (2026-12-02): Step 6's end, first part: the frame's command lists; dmac.c, VU1 and the VIF gone.**
Branch `native-hw` from 1607a527 (tag `last-packet-renderer`). Each packet the game builds a frame in
(gVif1Packet, gPacket, the opening's display lists) has a command list in `port/src/render.c`: the natives' and
2D pieces' MARKs where they are written, DIRECT and GIF data where the libraries close them
(`render_pk.c`'s sceVif1PkCloseDirectCode, sceGifPkCloseGifTag), references the 2D reader left, each with its
place in the packet; a list is played in the order of the places, so no DMA tag or VIF code is followed. The
check mode that proved it (DW2_LIST=check: the chain walked and every MARK, DIRECT block, GIF tag, 2D piece and
source mark compared) found two raw writers of the frame packet, now recorded (particle_matrix_send's drawing
state, draw_farscene), and then nothing in Free Mode, the soak (3.45 million events) and the opening (4.99
million). The opening's display lists are read where the game sends them (r_list_read_raw: its ~40 builders still
write the PS2's records; their rewrite is left). `sceDmaSend` hands a list to the render thread (render.c), which
replaces the DMA thread one for one; `port/src/dmac.c` is deleted. InitVU loads VU0's resident program into the VU0
interpreter itself (no VIF0), stage_mpg_send and particle_mpg_send upload nothing, set_dimx and SetGsRegster send
their GIF data as a draw environment (PC guard). vu.c keeps only the VU0 interpreter: VU1, the VIF, the compiled
VU1 programs (`tools/pc_port/vu_compile.py` deleted) and their checks and dumps are gone; what the game's VU0 code
stores at VU1's register addresses (the models' fog switch, vf30) is named in native_stage.c and read by rd().
Tested (US, lockstep): every step against the base before it, frames identical and every tick equal except for
two moves of the game's static data (stage_mpg_send's static array, then the VU1 memories), proved by digest
dumps (every differing word a pointer moved by the same amount); against main's baseline 1607a527 Free Mode 30 of
30, the soak 30 of 30, the opening 55 of 55 frames identical. EU, FR, DE, JP Free Mode (lockstep, 330 s) against builds of 1607a527: 30 of 30 frames identical in each, the digest
differing by the two static-data moves only (EU dump of tick 3000: 510 words, all by -0x18180). Performance (the guest, not the reference PC: real time, US Free Mode 180 s, the software Vulkan;
CPU seconds of the game, DMA or render, and GS threads from /proc, two runs each, alternated): the tag 69.3 and
68.1, this branch 72.3 and 61.0 (process 425.7 and 429.7 against 431.5 and 406.3, most of it the software
rasterizer's threads): no worse within the runs' spread; the measurement on the reference PC is main's. verify5 for every
edited game unit (11: 6 wave units, 5 legacy) in five releases; the Linux and Windows hosts build (the
Windows one not run: Defender). Left for Step 6 (the lane's brief, State): the GPU translator driven by materials (gs.c's
GIF parser and register model), the target pictures and screen effects as renderer operations (the GS memory),
the grey-out's own commit, `dw2_gpu_api`, and the game's library calls by name (76 symbols of the exit test's
patterns remain in the image, from about 160 game units, the 2D and opening builders).

**native-textures (2026-12-02): Step 5's game side: textures and palettes from the loaders, not from GS memory.**
The loaders hand their texels over under the PC guard (`include/dw2_texload.h`: LoadPixel, LoadPixelToAdr,
LoadTim2ImgToAdr, LoadTim2Img (legacy C311), LoadClut0, LoadClut0ToAdr, LoadTim2Clt, KanjiLoadUV and PutKanji
(Japan), CTexture::WriteFrameBuffer, whose display-list transfers name their texels in TRXREG bits 12-31); every
other loader goes through those. `port/src/texstore.c` is now the texture table: per format, the texels of each GS
block the loads filled, written when the stream reaches the load's transfer (in the frame's order). **Decided
(agent):** the game's TEX0 arithmetic stays everywhere (model, stage and effect files, the HUD's
`(gulClutData[80 + n] >> 6) << 37`, the font, the opening) and the table answers it by the game's own block
arithmetic (the documented exception, for all users: handles in those words would change file and packet layouts
for no pixel); nothing is translated across formats (a texel under another format's load reads 0, logged per TEX0,
not the texture's). `gs_gpu.h` decodes every texture and palette from the table (`tn_*`, `DW2_TEXNATIVE`, on by
default; `=check` compares every decode with the GS model; `=0` the old path); from the GS model only a target's
picture: a texture or palette in blocks a picture was copied or read back into (the title's crystals in Free Mode;
two in the opening's demo), counted in the log line `textures: ...`. `r_texture_create/update/free` make textures
from pixels (versions, so an update is in the draws' order; a material names the handle). Tested (US, Linux,
lockstep): Free Mode against main's baseline c0d440c8 every tick equal (all 12,826) and 30 of 30 frames identical;
`=check` 20.2 million texels and 22.1 million palette entries (Free Mode) and 4.1 million and 10.8 million (the
opening) checked, none differ; EU, FR, DE, JP Free Mode the same simulation and 30 of 30 frames identical with the
table on and off (side by side, 9,000 ticks); in all five releases only the crystals' texture from the GS model; verify5 for the 10 edited units (KanjiLoadUV fails in EU, FR, DE as at the base). The opening: by tick it follows real time
(RunOpening's catch-up counts the real-time blanks of its first step, and more): in a measurement build without
the catch-up, the table on and off run side by side gave the same simulation and 30 of 30 frames identical (two runs
of one setting at different times do not; proposal in docs/pc_port/native/lanes/native-textures.md). What gs.c can lose: the
`tst_*` hooks (the store of uploads is gone), and once the target pictures move (`r_copy_scene_to_texture`) the
palette buffer (`load_clut`, `gs.clut`, `clut_hash`), `tex_fetch_raw` and `tex_content`. Notes:
docs/pc_port/native/textures.md.

**native-scenes (2026-12-02): the attract opening's C++ scenes off VU1 and the VIF; no VU1 program starts anywhere.**
The opening's builders (RenderSceneSetup, SR::RenderStage/RenderObject/RenderFloor, CS::AddChunkFixObj and
RenderTriangleScissor, the AddChunk and shadow packets of CModelObj, CLightModelObj, CBaseModelObj, CClothObj and
CFixModelObj(2), CPlaneObj2, the scenes' RenderScene (CBaseScene, CSceneManager, 06, 07, 09), RenderShadow,
CEffect3D's MSCAL 0x400, g_MakeParticle(Data)PacketCNT, CBaseScene::Create's ParticleVu1 upload, CModelData::Create;
26 game units and two headers, PC guard; all five releases link these same units) hand their data to
`native_stage.c` as scene jobs (`port/include/dw2_native.h`), two VIF MARKs a job in a cnt tag's upper words, consecutive calls joined into one job;
prim packets are decoded once at `CModelData::Create`. NoLightEngine, FixEngine, ShadowEngine, ParallelEngine,
PointEngine and ParticleVu1 run at the MARK on their own memory (laid out where they read it, the VIF's double buffer
kept) and register file: no VU register or memory is read or written for them, no engine or ParticleVu1 upload, no
UNPACK, MSCAL or MSCNT reaches the VIF in the opening (census and chain dump). `bridge_out` and the VIF-started
set-ups are gone; `rd()` keeps reading a lane no set-up has set from VU1's register file, which only the game's VU0
code writes now (the models' fog in the title and character select: vf30.z = 255, 5,373 reads a Free Mode run).
The opening now repeats under DW2_LOCKSTEP (PC guard, lockstep only: StartOpening seeds rand with the clock read as
0, RunOpening takes no step without its picture; it had followed the time of day and the machine's speed). Against
main 1a110d69 with the same two fixes (the opening, lockstep, PAD=/dev/null): 43 of 43 tick frames identical,
every tick equal (12,931), and `DW2_SCENEHASH` (per-program-run input and output hashes, patched into the base
too): all 555,576 distinct program inputs of the base seen with the same output. Free Mode against main's
baseline 1a110d69: every tick equal (11,938) and 30 of 30 frames identical. The opening in real time with movies: ended, no crash, no NOT DRAWN. verify5: 26
wave units and 11 legacy units (13 functions) match in five releases. Decided (agent), in the lane's log: own memory and
registers for the scenes' programs, prim packets decoded at load with the data read at the MARK, two MARKs a job,
the "models" family for all of the scenes, no static data in a game unit's PC branch. Main's functions with no caller
left: in vu.c `dw2_vu1_vf_set`, `_vi_get`, `_vi_set`, `_clip_set`, `_acc_set`, `_pc`, `_pc_set`, `_top`, `_kick`,
`_micro_gen`, `_micro_is`, `_program_is`, `_mem_get`, `_mem_set` (still called: `dw2_vu1_vf_get`, `_i`, `_clip` by
rd(); `_reg_word` by the VU0 code); `dw2_native_setup` is the census only and returns 0, `dw2_native_program_done`
is empty, `dw2_stage_check`/`dw2_stage_checking` are a stub for gs.c: their hooks in vu.c and gs.c can go, and
`dw2_native_stage_code`/`dw2_native_model_code` are empty (their calls in stage_mpg_send and InitVU can go).

**native-vu1 (2026-12-02): the arrows, the battle particles and the frame parity word; the C++ scenes left.**
DrawArrow and particle_matrix_send/send_myself_vu1 (PC guard) hand their data to `native_stage.c` as jobs announced
by a MARK in place of the UNPACKs, MSCAL 0x04/0x300 and MSCNTs; DRAW_ARROW and ParticleMpgStart run there on their
own memory, reading and writing only the named register state (`st`; the arrows read the camera vf04-07 and leave
vf30.w as on the PS2) and `part_env`. The frame parity word is `dw2_frame_parity` (`include/frame_parity.h`:
`DW2_FRAME_PARITY`, `DW2_FRAME_PARITY_ADDR`) in all 112 game files and both natives, `check_hit_part` (a matched
unit outside the repository) overridden in `port/src/frame_parity.c`. A census of every VU1 start the VIF still
makes is in the log (`start_note`): none in the Free Mode runs of all five releases. Tested: US Free Mode against
main's baseline 6a06eaf2, every tick equal and 30 of 30 frames identical after each piece; EU, DE, JP Free Mode
against a build of 6a06eaf2, the same simulation and 30 of 30 frames identical; FR 30 of 30 identical, the digest
differing only by group_def_data's link address (dumps compared); US soak (700 s, lockstep) against a build of 6a06eaf2: every tick equal (29,423), 30 of 30 identical; after merging main, US Free
Mode against main's baseline c0d440c8: every tick equal, 30 of 30 identical; verify5 for every edited unit (legacy
units: the same claims fail outside Japan as at 6a06eaf2); the opening ends without a crash. Left: NoLightEngine, FixEngine, the shadow/parallel/point engines, ParticleVu1 and
CEffect3D's MSCAL 0x400, all in the attract opening (about 6,400 VIF starts a frame from the models' prim packets,
built at load, and about 35 C++ builders): moving them needs the prim packets decoded at load and the builders
recording draws, a rewrite for Step 6's command list (proposal: docs/pc_port/native/lanes/native-vu1.md). No vu.c or
dmac.c function lost its last caller (the opening's engines still use the VU1 accessors).

**native-stage (2026-12-02): done, merged at 7d6f3111; Step 6 for the stage and the models.** The
set-ups reach `port/src/native_stage.c` as jobs announced by a VIF MARK, handed over by the builders under the PC
guard: `set_stage_draw_env`/`set_world_env`/`draw_stage_transparent` (the draw environment of VU qw 98-107, and the
first's DIRECT block), `init_env_packet` (matrices and program), the `Stage_Giftag_trans` builders (`set_mipmap_off`,
`set_alphatest_on/on2`, `set_draw_ministage_env`, `draw_general_object_one`, `draw_stage_by_link_object(_main)`),
`InitDrawVU1` (a copy of the camera) and `draw_weapon`'s TEX0; the cells are written as the program reads them at
TOP (no UNPACK words). At the MARK they fill named state (`denv`; `st`: what Stage_initialize, MulMatrix and
INITIALIZE leave in the registers, the vector unit's overlap kept) that the drawing programs read; the clipper has
its own memory (SCRNCLIP2, and Stage_initialize's GIF tag at qw 67). The stage's and models' drawing touches no VU1
register, VU memory or VIF; no fallback to the vector unit at a MARK (`NOT DRAWN` in the log, none seen). Other
families' programs get the named registers first (`bridge_out`); a register no set-up here has set since is read
from vu.c and counted. The game units write the VIF's words only through the port, when the family is off.
DW2_NATIVECHECK is gone; DW2_STAGECHECK and DW2_VUSETUP now cover only the arrows and engines. Tested against the
branch point (lockstep): US free (battle frames identical) and soak (PASS, 13 of 13), FR and JP free (13 of 13; the
digest differs by group_def_data's link address only, dumps compared), EU and DE free (PASS, 13 of 13); 18 game
units verified in five releases. Merged with main c4b18305: US free against main's baseline 253bdad0, every tick
equal and 30 of 30 frames identical; the opening (attract with movies, 12 minutes) without a crash or `NOT DRAWN`. The vu.c functions it left without a caller are
removed (54fc0d73). Details: docs/pc_port/native/lanes/native-stage.md.

**Main after native-vu0b and native-gpu (e4211670, 2026-12-02).** Against main's baselines of 4948e5f5 (recorded
after native-vu0b's merge: the heap 64 KB lower; their frames identical to 40b703d4's and native-hw2's opening):
US Free Mode, soak and the opening every tick equal (13,303, 34,442, 16,806) and 30, 30 and 55 frames identical.
`nm` (the final audit's patterns): `dw2_ps2mem_*` (Step 9), `iop_modules` (003_system's data, with init_system's
module loads), and the packet and device libraries' 74 (`sceDev*`, `sceDma*`, `sceGifPk*`, `sceVif1Pk*`), which
native-libs takes out but for 28 the port's own packet use keeps (its hand-back).

**native-libs, second hand-back (2026-12-02):** main e4211670 merged by the lane (both sides' PC branches kept); against
`~/dw2-baselines/main/4948e5f5` Free Mode (13,947), the soak (33,713) and the opening (16,718) every tick equal, 30/30,
30/30, 55/55 frames. Then render_pk.c, render.c's sceDmaSend, dw2_render_direct, direct_scan, r_list_ref, r_list_gif,
r_gif_events and DW2_2DCHECK deleted, and only the 10 packet-library functions the port calls linked: `nm` finds no
`sce(Dma|Vif|Gif|Gs|Dev|Vu0|Vpu)` symbol but those 10 (sceVif1PkCnt, Align, AddCode, Terminate, AddDataN, OpenUpkCode,
AddUpkData32N, CloseUpkCode; sceGifPkCnt, Terminate). The smaller port data moved the game's static data by -0x40: frames
identical (30/30, 30/30, 55/55), digests differing only by that move (dumps of Free Mode tick 3000, soak 30000, opening
8000: every differing word by -0x40).

**native-libs (2026-12-02): Step 6's game side: the builders record renderer calls.** Branch `native-libs` from
8ffe73f5, merged with main 50be5a61. Every game unit the PC build links (game_c, game_cpp and the legacy slots, in
every copy the ledgers pick per region) stopped calling `sceVif1Pk*`, `sceGifPk*`, `sceDma*` and `sceDev*` under the
PC guard: a 2D builder says what its packet held as calls of `port/include/dw2_draw2d.h` (`port/src/draw2d.c`;
shapes shared in `include/dw2_setprim_rec.h`), which make exactly the `r_draw`/`r_state_word` stream the 2D reader
made from the packet (pixel-identical by construction); blocks written into the frame's packet are recorded where
they stood; the stage natives' job room is reserved with `d2_reserve`; the frame's packets are begun and ended with
`d2_packet_*` and sent with `r_send`; the fallbacks to a VU1 that is gone are dropped. Measured with `DW2_D2CHECK=1`
(every recording compared with the packet the builder also wrote, and every recorded buffer again at the send):
nothing differs but `EndOfPacket` (recorded with its send-time value) over 9 million recordings; it found the weapon
trails' PRIM that set_locus_tex_on changes. The units 216-219 left the PC link with platform.c's DMA/VIF/VU stubs:
`nm` finds 28 symbols of the patterns (from 74), all port-side: render.c's `sceDmaSend` (no caller) and the packet
libraries 220-246 that render.c, render_pk.c and native_*.c still use. Tested (US, Linux, lockstep): Free Mode every
tick equal (12,959) and 30 of 30 frames identical against `~/dw2-baselines/main/40b703d4`, the soak every tick
equal (31,995) and 30 of 30 frames identical, the attract opening every tick equal (13,677) and 55 of 55 frames
identical against native-hw2's 91efbdaa baseline; EU, FR, DE, JP Free Mode against builds of 40b703d4 (lockstep to 6,100 ticks: 30 of 30 frames identical in each; every tick equal in EU, FR and JP; DE from tick 2,552
by a move of the game's static data in the DE build, +0x1000: dumps of tick 3000 differ in 510 words, every one by
+0x1000, the pointer words native-hw2 found); every edited unit matching in five releases (verify5). Left: the opening's raw display lists (about 40
builders in 25 C++ units write DMA records that render.c's `r_list_read_raw` reads); the init functions still write
the packets' VIF codes and GIF tags (never read; the check compares against them); the port's own packet use.
Details and the list of render.c's functions left without a caller: docs/pc_port/native/lanes/native-libs.md.

**Step 10.2 (2026-12-02): the vertical blank without a signal.** The 60 Hz timer signal (SIGALRM, `setitimer`;
signals.c's redirect of the game thread on Windows) is gone: the game's own thread runs the vertical-blank handlers
where it waits (`dw2_vblank_poll`, platform.c): `dw2_pc_idle` (wait_vsync, SyncVSync, RunOpening), `sceGsSyncV`
(`dw2_vblank_wait`), the disc reads (cdvd.c) and the movie's frame wait (movie.c). A poll runs one tick for each
field boundary passed since the last, back to back, and drops the ones that pass during a handler (as the
interrupt controller does); in lockstep a blank goes only to a wait, at most one a field; only the game's thread
polls (the one that adds the handlers; `pthread_self` added to the Windows loader). Evidence that every wait is
known: no stored lockstep run (Free Mode, soak, opening, every commit) ever logged the signal model's 10 s fallback.
Found: the signal model gave every lockstep run one blank 16 ms after the start, before any wait; without it the
field parity moves and Free Mode differs from tick 5225 (the 830 logged blanks of both models are otherwise the
same); lockstep now starts with it counted. Tested (US, Linux): lockstep Free Mode and soak against
`~/dw2-baselines/main/40b703d4` every tick equal (12,508 and 27,068) and 30 of 30 frames identical each; real time
(Xvfb, `DW2_LATELOG=1`): the attract opening with movies for 12 minutes runs as the build before (the same movie
timings, two rounds of the loop) and Free Mode reaches the battle (30 frames), no crash; late polls only at the
port's waits: one 0.7 s gap between disc reads in a load and slow frames on the loaded guest (6-16 fields). The
Windows host builds (not run: Defender). Left: signals.c's timer thread and redirect code are now unused; they go
with Step 10.4 (signals.c and the loader removed), not separately.

**native-memory (2026-12-02): done, merged.** Step 9's to-do list is docs/pc_port/native/memory/ (README.md:
one row per site with the change and when): scratchpad 323 sites (the frame parity word 0x70003ffc in about 140
functions: one change for every site, with main's two natives), mirrors 30 (2 open, Step 6), registers 320 (162
open, all Step 6), cache calls 93 (now), the port's own map 37 (port.md), and for 64-bit 347 pointer/integer
conversions (107 go with Step 6), 1280 pointer words in the data units, 559 types that move with 186 partial views
(the main cost), 15 file-backed structures (files.md). `data_false_pointers.py` now covers every release: none.
Changed (4da2795c, under the PC guard): the stage clipper's draw-link list out of the scratchpad, `gpDBuffPtr`
without the uncached mirror (no game code forms a mirror address now), size assertions in four disc loaders;
verify5 21 of 21 units in five releases; lockstep A/B in five releases the same simulation, judged against two
runs of the base.

Done: Steps 1, 2 (stage programs), 4 (2D through the renderer), 7.1 (the resident VU0 program), 7.2 in part (22
primitives), 8 in part (sound memory images, IOP heap, PCM at load, bank handles), 9.1 (timers), 10.1 (the float
trap), 10.2 (the interrupt model: no timer signal), 10.3 (no call shims). Native by default; the software renderer and GDI fallback are gone. 
The texture crashes are fixed (1cdb96d1). Step 6 for the stage and the models is done (native-stage): their drawing
uses neither VU1 nor VIF.
Lockstep is fully repeatable since da1db710 (the sound follows the ticks). Step 10.1: no float trap left on any
release's Free Mode or soak runs (SetView fixed, 37722f0b and 1e172998). `pc-windows` and the Downloads copy hold a build of all
five releases from main at 253bdad0 (2026-12-02, Daniel approved the refresh).

Next three items for main (2026-12-02, after native-hw2's merge at 40b703d4: dmac.c, the VIF, VU1, the GS register
model, the GIF parser and the GS memory are gone; baselines `~/dw2-baselines/native-hw2/91efbdaa`):
1. Step 6's rest as lanes: the display set-up and `dw2_gpu_api` as the renderer interface, gs.c and gs_gpu.h folded
   into render.c (port side); the game's library calls in about 160 units (game side, verify5 unit by unit), until
   `nm` finds no `sceDma`/`sceVif1`/`sceGif`/`sceGs`/`dw2_gs_`/`dw2_gif_`/`dw2_dma_` symbol.
2. Step 7.2's rest (pure VU0 entry points, INIT_REGS as a table, the VU0 interpreter deleted), then the measurement
   after Step 6.
3. Step 10.2 (the interrupt model) and Step 9 (the memory model, 64-bit) after Step 6, from the lists in
   docs/pc_port/native/memory/.

* **Found, 2026-12-01: the crashes with "more than 4096 textures".** Two causes. (1) Japanese text: `PutKanji` keeps
  `sceGsExecLoadImage`'s set-up on its stack, and the 2D path read it by reference when the stream played it (the
  caller had returned): garbage formats and coordinates. Now read at the call (`dw2_render_gif_now`), as the
  library sends it before returning. (2) Late reads: the DMA thread can play a frame after the game started writing
  the buffers it references again (unit slots, text, effects): on the PS2 a transfer always ended early in the next
  frame. `dw2_dma_settle` lets the frame just sent end before the game goes on (at most a second, logged). Also
  the host's texture table was 4096 with one memory allocation each (a driver limit); textures now share blocks.
* **Found, 2026-12-01: lockstep was not repeatable.** Runs of one build differed at loading screens, because the
  1-second fallback gave blanks while the game waited on something else: `sceGsSyncV` (a wait for a blank it did
  not declare), DMA waits and the GS drain of `sceGsSyncPath`. All three now hold or count correctly; the fallback
  logs where the game thread is (`addr2line` on the running program).

* **Decided (agent), 2026-12-02: how Step 5 takes textures off GS memory.** Palettes stay decoded with the
  texture on the CPU, one host texture per texture and palette, as the port does now (`gs_gpu.h` keys its cache by
  the palette entries read): a palette lookup in the shader would make the filtering ours and its result depend on
  each GPU's bilinear arithmetic, against pixel-identical. What changes is where the texels come from: a store of
  the game's image transfers ("surfaces" keyed by base, width and format, an upload at another page of the same
  buffer placed by whole pages, palettes found by block within a page with the GS's block tables), not the 4 MB
  GS memory model. It is built beside the model first, behind `DW2_TEXSTORE=check`, which decodes every texture both
  ways and logs the first texels that differ, on the five releases' Free Mode runs and the opening; only when none
  differ does the store become the source and the model's texture memory go. Local copies and textures that are a
  target's picture (crystals, CEffect2D, grey-out) are the effects notes' business (`r_copy_scene_to_texture`),
  after that. Why: it removes the GS memory model with a proof at every step and changes no pixel.
  **Measured 2026-12-02** (`DW2_TEXPROV=1`: per GS memory block its last writer; per decode and palette load what it
  read), US lockstep, the Free Mode script and the attract opening: every palette load (4.84 million and 2.3
  million) read only memory the game's own uploads wrote; of the texture decodes 221 of 229 and 411 of 469 read only
  uploads, and the rest uploads plus never-written memory (a texture declared larger than its upload: the HUD sheet
  at block 0x11c0; read as 0) but for three: one with a local copy (the crystals' area, Free Mode) and two with a
  target's picture (the opening). So a store of the uploads, never-written texels 0, covers all palettes and all
  but those three decodes, which are the frame-buffer effects.
  **Tried 2026-12-02, and why the store is not the way:** `port/src/texstore.c` (`DW2_TEXSTORE=check`) kept the uploads
  as surfaces (base, width, format; reads placed by page and block, past the width wrapped as the GS does,
  overlaps by write order) and compared every decoded texel and palette entry with the GS model. Textures came close
  (Free Mode: 15,000 of 18.8 million texels differ), but palettes are read in another format or width than they
  were uploaded with (a palette uploaded in 32-bit pieces and read as 16-bit entries, at a block inside another
  upload), and answering such reads means translating through the GS's byte addresses: the GS memory model again
  under another name. **Decided (agent): the GS memory model goes with Step 5's game side instead**: the texture
  loaders (`005_texture`, the opening's `CTexture`) decode each texture and palette at load (`r_texture_create`), and
  the game's draws name a texture by handle instead of by GS address (docs/pc_port/native/layouts/texture_upload.md
  lists the users: the model and stage TEX0s, the HUD's `(gulClutData[80 + n] >> 6) << 37`, the font, the effects).
  The check tool stays (off unless set) for that work: its texel comparison holds a new decoder to the model's.
* **Decided (agent), 2026-12-01: the shape of Step 6.** The frame becomes a list of renderer commands recorded on
  the game thread in the order the packet would have had (the 2D recorder of Step 4 generalised), and a render
  thread plays a frame's list where `main_callback`'s `sceDmaSend` started the chain. That keeps today's timing
  (frame N drawn while N+1 is built, data referenced by a command read when it is played), so pictures stay
  identical, without the DMA controller, VIF or VU1. Game code that writes VIF or GIF words into reserved packet
  space is rewritten family by family to record commands instead (native-layouts gives their structures). Why:
  it is the smallest change that removes the hardware while keeping the pixel-identical proof at every step.
* **Decided (agent), 2026-12-01: `mathfix.c` stays.** See Step 10.1 below.
* **Measured, 2026-12-01 (Daniel's request: before, after Step 6, after Step 9).** Windows, the reference PC (real
  GPU), the same US Free Mode pad script for 180 s in real time (`DW2_NOMOVIE=1 DW2_FIXED_SEED=1`; the pre-native
  build has no lockstep, so neither uses it), `DW2_HOSTPROFILE=1 DW2_HOSTSTATUS=1`, the user's picture settings
  (x6, 60 fps, 2x antialiasing) in a window. Both reached the battle (10,353 and 10,320 game frames). CPU seconds
  over the run (the host profiler's thread totals, about 170 s of it; "battle" = the last 10 s):

  | Thread | `pre-native-2026-11-30` | 2026-12-01 (main at 9ee5c9dd) | battle, before / after |
  | --- | ---: | ---: | ---: |
  | game | 28.5 | 24.5 | 3.72 / 2.67 |
  | DMA (VIF, VU1 programs, natives) | 12.3 | 11.7 | 1.52 / 0.97 |
  | GS (translator, host calls) | 19.0 | 16.4 | 2.75 / 1.38 |
  | clock | 0.5 | 0.6 | |
  | whole process (incl. the host's and the driver's threads) | 79.8 | 74.1 | |

  The script is `F:\Claude Decomps\DW2\profile\run_profile.ps1` (two run folders beside it, the user's `dw2.ini`
  copied with a window and the disc folder's path); the host profiler prints each thread's CPU time since 9ee5c9dd.

**2026-11-30.** Start: `pre-native-2026-11-30`, backups in `..ackups\`. Daniel's decisions are in section 16.

* **Step 0, done in part.** `DW2_LOCKSTEP=1` (a vertical blank only while the game waits for one; the scripted pad
  counts the blanks the game waited for) with `DW2_FIXED_SEED=1` makes runs repeat tick for tick. `DW2_DIGEST=file`
  writes the tick digest; `tools/pc_port/digest_compare.py` compares two. `DW2_FRAMESHOTS=N,...` (with
  `DW2_SHOTDIR`) saves the game's N-th finished frame from the GPU target; `tools/pc_port/shot_compare.py` compares
  two runs pixel for pixel. `DW2_GSCENSUS=1` counts drawing kicks, transfers and VU1 program starts by the address
  of the data; `tools/pc_port/census_report.py` names them. `tools/pc_port/native_ab.sh` runs one comparison run
  in the Linux build guest. Not done: the function key, the survey recording (the Free Mode script `pad_free` of
  the session notes serves meanwhile).
* **Step 0.1, the renderer interface (2026-12-01).** `port/include/dw2_render.h`, `port/src/render.c`; notes in
  `docs/pc_port/native/render.md`. A draw goes through the GS thread's queue as a command, in order with the
  packets, and is played as the state and vertices it stands for (the bridge goes in Step 6). `DW2_NATIVE=render`
  sends every native VU program's output through it: a Free Mode briefing and battle 30 of 30 frames identical,
  the opening 6.2 million packets as draws with none left over.
* **Step 4, the 2D layer, through the renderer (2026-12-01).** `DW2_NATIVE=2d`: the game's 2D packets (sprites,
  text, HUD, menus), its GIF channel's chain (`sceGifPkRef`) and its draw environments and texture loads
  (`sceGsPutDrawEnv`, `sceGsExecLoadImage`) become the renderer's commands, played where the packets were; the
  packets are read when the stream reaches them, as the DMA read them (the game rewrites some after adding them).
  A Free Mode run: the census shows no packet source left, every kick and transfer the renderer's; pictures by tick
  28 of 30 identical, the two others one tick apart (nothing drawn otherwise). What is left of criterion 1 for 2D:
  the game still lays its 2D out in the drawing chip's packet layout, which the renderer reads
  (`docs/pc_port/native/render.md`).
* **Tests repeat through loading screens (2026-12-01).** Under `DW2_LOCKSTEP` a disc read takes a vertical blank
  for every 24 sectors, and loops that wait without `dw2_pc_idle` get theirs after a second: two runs of the same
  build are now frame for frame identical (27 of 27, the same digest), where before they split two ways at loading
  screens. `DW2_TICKSHOTS=T,...` (`tools/pc_port/tick_ab.sh`) saves the frames by lockstep tick. The digest also
  hashes pointers the units keep into the frame's packets: a change of packet layout moves it without any change
  of the game.
* **Native by default; the software renderer gone (2026-12-01).** Every family (models, stage, clipped, effects,
  vu0, render, 2d) is on unless `DW2_NATIVE` / dw2.ini `native=` says otherwise (`none`, or a list). Checked: a US
  Free Mode run 30 of 30 frames identical to the packet path both with the default and with `none`; the four other
  releases' discs (US program) with the packet path and with every family: no crash, nothing drawn otherwise (the
  frames that differ are the game's own animations a moment apart: the help line, the title's crystals, the stage
  title's mist, which do not repeat between runs even on the packet path). Daniel's decision 2 carried out: the
  software GS (its pixel pipeline, rasterisers, raster threads) is deleted from `port/src/gs.c`, the Windows host
  has no GDI picture, no F8 and no renderer choice; without Vulkan 1.3 it says so and ends.
* **Step 5, first survey (2026-12-01).** `DW2_TEXSURVEY=1`: the game uploads its textures in the format and width
  it draws them with, each at its own base (8- and 4-bit indexed; a Free Mode run found no texture read in another
  format than written). So a texture can be kept as the upload's pixels, without the GS's memory. The palettes are
  the exception: they are uploaded in 8 x 2 pieces at offsets inside a shared area and named by the block they lie
  in, so finding one needs the block order of a page (a small table per format).
* **The method that reaches pixel-identical (Daniel's decision 1).** A family's VU1 program is rewritten in C from
  its meaning, with the VU's arithmetic (products and sums rounded one at a time, toward zero; the program's own
  order), and runs where the stream reaches it: the game's packet holds a VIF MARK (`0xc000 | slot << 12 | index`)
  in place of the uploads and program starts, and `dw2_native_mark` (vu.c calls it on the DMA thread, in the
  stream's order) computes from the stream's own memory at that moment and hands the finished GS packets to the GS
  where the kicks were (`dw2_gs_native`). The GS packets are the VU's word for word, so the pictures are identical;
  `DW2_NATIVECHECK=1` proves it batch by batch against the VU. A program's dependence on registers another program
  loaded is met from the stream (the camera of `InitDrawVU1`, the fog quadword of `set_stage_draw_env`) or, until
  that program is native too, from the VU's register at the MARK (`dw2_vu1_vf_get`). Steps 4 to 6 then replace the
  GS packets with direct renderer calls.
* **Step 1, battle models done.** `DW2_NATIVE=models`: `INIT_POLY`, `DRAW_POLY`, `DRAW_POLY_NW` (units, horses,
  weapons) in `port/src/native_model.c`; layout in `docs/pc_port/native/model_format.md`. 7.1 million batches
  checked, no difference; a whole Free Mode run (menus, character select, battle) 32 of 32 frames identical. The
  census shows no start of those programs. Left in Step 1: the C++ scenes' five engines (the attract opening),
  the default flip and the five-release exit test.
* **Step 2, stage programs done (2026-12-01).** `port/src/native_stage.c`: Stage_base_code (briefing and
  stage-clear map), THIRD (cells, objects), FOURTH, and the clipping SECOND and FIRST with their clipper (the 1%
  grown triangle, Sutherland-Hodgman over five planes, DrawScissorPolygon's own kicks, its scratch memory and
  register stack kept in VU memory so even overflows behave alike) in C with the VU's rules. The cells' batches
  (FlushCells, close_stage_base_data, flush_blocks) and every block of the stage's file (`dw2_native_ref`:
  general objects, event flags, items, vertex-animated objects, water, the precomputed cell packets, the map)
  carry a MARK; the program is chosen from where the vector unit stopped. The set-ups (MulMatrix through
  init_env_packet, Stage_initialize, Giftag_trans) are done in C when the stream starts them, while VU1 micro
  memory holds the stage's code (`stage_mpg_send` says where it is). Blocks are copied when queued (the game
  rewrites water and animated objects while the DMA thread is behind). `DW2_NATIVE=stage,clipped`;
  `DW2_STAGECHECK=1` lets the vector unit draw each block too and compares kick by kick (800,000 blocks, no
  difference); `DW2_VUSETUP=1` leaves the set-ups on the vector unit. A Free Mode run: no stage program runs on
  the vector unit; 32 of 32 frames identical to the check-mode run. Left in Step 2: the stage's 2D minimap
  (Step 4) and the five-release exit test.
* **Every VU1 program now runs in C (2026-12-01).** Besides the models and the stage: MPG_Start's INITIALIZE
  (InitDrawVU1) and DRAW_ARROW (the arrows), ParticleMpgStart (the hit sparks), and the C++ scenes' five engines
  (NoLight, Fix, Shadow, Parallel, Point, with their envelope paths). These start from the stream: vu.c hands each
  VU1 program start to `dw2_native_setup` (port/src/native_stage.c), which does the program in C from VU memory as
  the VIF left it when VU1 micro memory holds that program (stage_mpg_send, InitVU and particle_mpg_send say where
  their code is; the engines are known by the build's table of the disc's programs), and writes registers, memory,
  clip flags and the stopping point back as the program leaves them. `DW2_NATIVE=models,stage,clipped,effects`;
  `DW2_STAGECHECK=1` compares every kick with the vector unit's (7.1 million engine runs through the opening, no
  difference); `DW2_VUSETUP=1` leaves the program starts to the vector unit. What is left of the vector unit is
  its memory and the VIF that fills it: the callers still build VIF packets (Steps 4 to 6 replace them).
* **Step 7, the resident VU0 program done (2026-12-01).** `port/src/native_vu0.c`: SIN, COS, SIN_COS, ATAN2,
  ROTZYX, ROTZYX_TRANS and ROT_MATRIX_X/Y/Z in C on the shared VU0 state, leaving every register, ACC, Q, the
  clip flags and the MAC and status flags as the program does (ATAN2's branches on a sign flag four pairs back and
  on the divide's I/D bits included). `DW2_NATIVE=vu0`; `DW2_VU0CHECK=1` runs each call both ways and compares the
  whole state: 3.7 million calls in a Free Mode run, none differ. Left in Step 7: the inline primitives of
  `ee_macros_pc.h` (still replayed on the VU0 register file) and the register file itself. Of the 93
  primitives, 73 read only registers they set themselves; 20 read state another primitive left: the clip
  matrices VF1-8 (`ee_vu0_clip2_wcm1/2`, `ee_vu0_clip_bbox8_wcm1/2` after `ee_vu0_load_wc_matrices`), the
  constant VF31 (`ee_vu0_dist2d/3d`), the cloth normal pipeline and the collision macros (VF3-28). Because the
  self-contained ones also overwrite registers those 20 read (`ee_vu0_apply_matrix` writes VF4-8), the state
  has to stay as named registers through any rewrite until the call sequences are known; a rewrite keeps every
  write a primitive makes.
* **Step 8, the sound memory images gone (2026-12-01).** `audio.c` keeps each HD and BD the game loads as a
  block of its own, named by the handle the game gave it (the IOP or SPU address it allocated, used only as a
  name); a load inside a block is written into it, one that overlaps blocks makes one block of their union (their
  other bytes kept, as sound memory kept them), lookups find the block holding an address, and a voice that plays
  past its bank's end goes on into the bank loaded next to it. `iop_ram` and `spu_ram` no longer exist.
  `DW2_WAV=file` now keeps the host from playing, so a headless run writes the sound in step with the vertical
  blank: a lockstep Free Mode run's 12.5 million samples are identical to the build with the images (two runs of
  that build are identical too). Left in Step 8: decoding to PCM at load, the bank handles in `045_msnd`, the
  fixed set-up instead of register batches, `sceSifAllocIopHeap`.
* **Five releases (2026-12-01).** The check modes on the EU disc's assets: the briefing map draws through the
  native path; the US-timed pad script stops at the briefing in the PAL and Japanese releases, so their battles
  still need a pad script of their own for the exit tests.
* **Step 10.1, the float trap's sites (2026-12-01, item 1 begun).** `DW2_FPESITES=file` keeps the EE results and
  writes each trapping instruction's address with its count. A US Free Mode run and the opening trap at six
  places only: `calc_unit_matrix` (009_gsfunc, once), `CollisionDetectCobjUnit` (036_collisionf, two
  instructions, 38 times each), `DetectULine` (036_collisionf, once),
  `CCylinderCollisionObject::CheckConsistencyInInitialState` (slot_D536, three times) and the port's
  `sceVu0DropShadowMatrix` (vu0lib.c, once). Map an address with `addr2line -f -e` on the running program
  (`/tmp/lin/dw2-us`), not on the PC image. Item 2 for the four game sites: `include/ee_float.h` says the EE's
  rules in C (`EE_NUMBER`: an all-ones exponent compares as the largest value of its sign, as in
  CollisionDetectCobjUnit where end's y can hold an integer; `EE_SQRTF`: the root of the magnitude;
  `EE_FADD`: a sum past the finite range saturates; `EE_FDIV`: by zero the largest value with the quotient's
  sign), each giving exactly what the trap handler gave (its square root of a negative number is Newton's method
  in double, kept), the plain operations on the PS2. The port's `vu0lib.c` computes in double and clamps instead
  of overflowing (`sceVu0DropShadowMatrix`). A Free Mode run, the opening and a 13-minute soak battle
  (`pad_soak`) now trap nowhere, the tick digest unchanged. The PAL releases' Free Mode runs then found one more
  site, the same in all three (`playback_camera`, 048_event: a frame time compared as `EE_NUMBER`).
* **Step 10.1 items 1 to 3 done (2026-12-01).** A 12-minute attract loop with movies on every release, and
  10 minutes of Free Mode battles on the EU, French and German discs (movies off, so the US pad script reaches the
  battle there too), trap nowhere. Every SSE exception is now masked: `eefpu.c` and `nanstep.c` are deleted, and
  nothing rewrites a result. The logging mode stays as the survey (`DW2_FPESITES=file`, `runtime.c`): the
  exceptions armed on the game's thread, a trapping instruction noted with its count, re-run masked (its IEEE
  result) and armed again by a single step; it is a few lines, not a decoder. Item 5 (`mathfix.c`) stays as it
  is: it is the port's C library in place of newlib's float functions, not a model of hardware, and folding it
  into the game's sources would change some 40 call sites for nothing the player sees. The tick digest of a
  lockstep Free Mode run now differs from the run before only in 599 words, every one a game heap pointer one page
  lower (the port's static data shrank, so the heap starts a page lower); the frames are identical.
* **Step 8, the IOP heap gone (2026-12-01).** `InitSnd` names the sound banks' area itself under the PC switch;
  `sceSifInitIopHeap` and `sceSifAllocIopHeap` are gone from `platform.c` (the movie library's caller is not in
  the PC build). Sound output over a 94-second Free Mode run is unchanged.
* **Step 9.1, the timers (2026-12-01, done ahead of order: nothing depends on it).** `set_main_callback` calls
  `dw2_timer_start` and the three seeds (`init_comalgo`, `load_comalgo`, `get_can_use_demo`) call
  `dw2_timer_count` under the PC switch; `msPlayMovie`'s timer 0 write is left out (nothing reads timer 0). No game
  code touches the EE's timer registers in the PC build now, and the port no longer writes them.
* **A DMA wait that gave up (2026-12-01).** In a German soak run a transfer did not end within 6 seconds; the
  wait then gave up as the library's does, the game started the channel again in the middle of its transfer, and
  the GS was given garbage: more than 4096 textures in one tick and the host stopped. `dw2_dma_wait` now waits on,
  and every 6 seconds says where the DMA and GS threads are.
* **Found on the way:** the DMA thread can still read a frame's buffer while the game writes it again two frames
  later (the PS2's transfer always ended long before); the native blocks are kept four frames for that reason.
  The host's `getenv` hands out a ring of 16 buffers, so a kept pointer goes stale (fixed where found). Windows
  Defender began blocking `dw2.exe` in the run folder at launch on 2026-11-30 (not worked around); tests run in the
  Linux guest meanwhile.

## 2. Where the port stands

Seven layers of `port/` still model PS2 hardware or PS2 compiler behaviour, and graphics is by far the largest. Figures are from the repository on 2026-11-30 (`main` at `3c6c4801`) and from the phase 0 inventories in `docs/pc_port/`.

| Layer | What it models today | Where | How much game code leans on it | Removed in |
| --- | --- | --- | --- | --- |
| DMA controller | Channel registers at PS2 addresses, a thread that walks source chains | `port/src/dmac.c` (351 lines) | Every picture | Step 6 |
| VIF and VU1 | VIF codes, UNPACK, and an interpreter for the 16 VU1 programs. `vu_compile.py` pre-compiles them; `hle_draw_poly` and `hle_third` are hash-matched shortcuts | `port/src/vu.c` (2,581 lines) | 50 graphics library functions called from 48 game units | Steps 1 to 6 |
| Graphics Synthesizer | 4 MB of swizzled GS memory, all drawing registers, a software rasteriser, and a translator from GS primitives to Vulkan draws | `gs.c` (2,598), `gs_gpu.h` (2,292), `gslib.c` | Same 48 units, plus 9 functions that write GS privileged registers | Steps 4 to 6 |
| VU0 | A register file replayed one instruction at a time for inline maths, and the interpreter for the resident VU0 program | `ee_macros_pc.h` (generated), `dw2_vu0.h`, `runtime.c`, `vu.c` | 93 assembly statements in `ee_macros.h`; 439 `vcallms` call sites; 7,349 COP2 instructions in the original | Step 7 |
| Sound hardware | 1 MB of IOP memory and 2 MB of SPU memory holding the banks, SPU register batches, the SPU reverb | `port/src/audio.c` (1,111 lines) | 29 sound functions, all called from `045_msnd` and `057_movie` | Step 8 |
| Memory and kernel | 32 MB of RAM at `0x00100000` with two mirrors, register pages, the scratchpad, the game stack inside that RAM, interrupt handlers run from a 60 Hz signal | `ps2mem.c` (605), `platform.c` (656) | Scratchpad: 101 functions in 36 units. Timers: 5 functions. Mirrors: 15 uses in 8 units | Steps 9 and 10 |
| Float and ABI behaviour | A CPU trap that rewrites SSE results to the EE's, call shims for argument and return mismatches, GCC 2.9's C++ object model rebuilt at compile time | `eefpu.c`, `mathfix.c`, `passthrough.c`, `abi_shims.py`, `cxx_virtual.py`, `pc_statics.py` | Whole program | Step 10 |

On Windows there is one more layer that is not PS2 emulation but is still indirection: `dw2host.dll` loads a Linux program image and gives it Linux behaviour (`linux_abi.c`, `signals.c`). Step 10 removes it.

**Already native, and not touched by this plan:** the game code itself (x86, no MIPS at run time), the disc reader, the movie decoder, the music stream, pad input, saves, the Vulkan host in `vk.c`, the launcher, the option rows, the right-stick camera and the language handling.

**Two facts shape the order of work:**

- The game never talks to the modelled hardware except through a known list of calls and addresses. `sdk_boundary.md` and `hardware_touch.md` name every one. The edit surface is bounded.
- All 16 VU1 programs and the VU0 program are byte-identical in the five releases (`vu1_programs.md`). One set of shaders and one set of maths routines covers every disc.

## 3. Ground rules for the whole migration

The modelled hardware is the reference until the day it is deleted, so nothing is removed before its replacement has been compared against it. These rules apply to every step.

1. **Save the starting point first.** The working tree has 43 uncommitted files. Commit them, then tag `pre-native-2026-11-30` and write a bundle and an archive to `..\backups\`, as was done for `clean-decomp-2026-11-29`.
2. **Record the authorization.** `AGENTS.md` still describes the matching project's limits. Add a dated block there that permits rewriting game routines for the PC build, so agents working from that file do not refuse the work.
3. **Game changes go behind the platform switch.** Use `#if DW2_PLATFORM == DW2_PLATFORM_PC`, never `_WIN32`. Where a change keeps the PS2 bytes for free, keep them and re-run the five-region proof. It is a check, not a condition (rule of 2026-11-29).
4. **Old and new paths run side by side.** Each family of drawing gets its own switch (Step 0). A family's default flips to native only when its exit test passes.
5. **One family at a time, one concern per commit.** Local commits only, no push, no game data and no output derived from game code in the repository.
6. **Gameplay must not move.** No step may change what the simulation computes. The tick digest (Step 0) proves it after every step.
7. **All five releases.** Develop on the US image, then run the same exit test on Japan, Europe, France and Germany before a family's default flips.
8. **Write down what each program means before replacing it.** Each VU program and each packet layout gets a short note under `docs/pc_port/native/` taken from the matched source. The shader or C function is written from that note.
9. **Measure, do not read.** Every earlier defect in this port was found by a measurement tool (`DW2_VUCHECK`, `DW2_NANSTEP`, `DW2_GSCENSUS`). Each step below names the tool that proves it.

## 4. Step 0: scaffolding

Build the renderer interface, the switches and the comparison tools before converting any drawing. Nothing visible changes in this step.

### 4.1 A renderer interface the game can call

Create `port/render/` with one header, `dw2_render.h`. It is the only thing game code includes for drawing. It speaks in PC terms and has no PS2 words in it.

| Group | Calls (names are proposals) | Notes |
| --- | --- | --- |
| Textures | `r_texture_create`, `r_texture_update`, `r_texture_free` | RGBA8 in, a handle out. Replaces a GS memory address in a TEX0 word. |
| Static meshes | `r_mesh_create`, `r_mesh_free` | Vertex and index buffers uploaded once: stage cells, rigid models. |
| Streams | `r_stream_begin`, `r_stream_vertices` | Per-frame vertices: cloth, trails, particles, 2D. |
| Materials | `r_material` | Blend mode, alpha test, depth test and write, filter, wrap, fog on or off. An enum per field. |
| Scene state | `r_camera`, `r_lights`, `r_fog`, `r_viewport` | Float matrices, light directions and colours, fog colour and range. |
| Draws | `r_draw_mesh`, `r_draw_skinned`, `r_draw_stream`, `r_sprite` | Each takes a material, a transform or bone list, and a stable object id. |
| Passes | `r_pass_begin`, `r_pass_end`, `r_copy_scene_to_texture`, `r_post` | Scene, shadow, 2D and post-processing passes. |
| Frame | `r_present` | Ends the tick's picture. |

The **stable object id** on every draw matters. It lets the renderer keep last tick's transform for that object and blend toward the new one. That replaces today's pairing of primitives by packet address, and it is what lets 120 and unlocked frame rates move units, not only the camera.

On the host side, extend `vk.c` behind a new `dw2_host_api` version: real vertex and index buffers, one pipeline family per shader, and uniform blocks for camera, lights and bones. Shaders live beside `gs.vert` and `gs.frag` and are compiled to SPIR-V by `build.sh` the same way.

### 4.2 Mixed frames: keeping order and depth right

During Steps 1 to 5 one frame holds both native draws and packet draws. Two things must hold or the picture breaks:

- **Order.** The packet path runs on its own threads, later than the game call that built the packet. A native draw must take effect at the same place in the stream. So a native draw is recorded into a per-frame command list, and the game writes a marker into the packet where the old data would have gone. The packet reader plays the recorded draw when it reaches the marker. The VIF `MARK` code, which `vu.c` already accepts, can carry the command index.
- **Depth.** Native and packet draws share one depth buffer. Until Step 6, native shaders must produce the same depth the packet path does for the same vertex. Keep the game's own projection and depth range in the shaders for now. A clean float projection comes in Step 6.

When the last family is converted the stream holds only markers. Step 6 then replaces it with the command list alone.

### 4.3 Switches

Add one setting, `native=` in `dw2.ini` and `DW2_NATIVE` in the environment, holding a list of families: `models`, `stage`, `particles`, `effects`, `2d`, `post`, `textures`, `vu0`, `sound`. A family not listed uses the packet path. Add a function key that toggles the family under test while the game runs, as F8 toggles the renderer today.

### 4.4 Comparison tools

1. **Survey run.** One scripted pad recording per release that visits every screen: logos, opening, title, mode menu, character select, briefing, a full battle to the results screen, Free Mode, every option page, a save and a load, the ending, and 20 minutes of the attract loop. Use `DW2_PAD`, `DW2_SHOTS` and `DW2_FIXED_SEED`, which exist.
2. **Picture diff.** `tools/pc_port/shot_compare.py`: run the survey twice, a family on and off, at 640x448, 4:3, anti-aliasing off, 60 fps. Report per screenshot the share of pixels that differ by more than a small step and the largest difference. Agree the pass threshold with Daniel (section 16).
3. **Tick digest.** A per-tick hash of unit positions, HP, the random seed and the K.O. count, written with `DW2_FIXED_SEED=1`. Record the baseline now. This is section 11 of `BUILD_PLAN.md` and it does not exist yet.
4. **Packet census.** Extend `DW2_GSCENSUS` to count, per game function, the DMA sends, VIF programs started, GS primitives, texture uploads, local copies and frame reads. This list is the to-do list for Steps 1 to 5, and an empty census is the entry test for Step 6.
5. **Sound capture.** `DW2_WAV` already writes the mix. Record the survey's output as the baseline for Step 8.

**Exit test:** the game builds and plays exactly as before with `native=` empty; a test triangle drawn through `r_draw_stream` appears at the right depth between two packet draws; the survey, digest, census and sound baselines are stored outside the repository.

## 5. Step 1: character models

Models go first because they are most of a battle's drawing work (about 1,600 of a frame's 1,900 VU1 program starts) and because they unlock smooth unit motion above 60 fps.

There are two model systems, and both must be converted:

| System | VU1 programs | Game code that feeds it | Used for |
| --- | --- | --- | --- |
| Battle (C) | `MPG_Start`: `INIT_POLY`, `DRAW_POLY` (two-bone skinning), `INIT_POLY_NW`, `DRAW_POLY_NW` (rigid), `INITIALIZE_NEAR` / `_NORMAL` / `_EVENT` | `008_mdlview` (`draw_model_vu1`, `InitDrawVU1`, `disp_unit`, `set_effects`), `009_gsfunc` (`calc_unit_matrix`, `calc_lwm`), `049_item`, `055_weapon`, `034_horse` | Officers, soldiers, horses, weapons, items, in battle and on character select |
| Scenes (C++) | `ParallelEngine`, `PointEngine`, `FixEngine`, `NoLightEngine`, `ShadowEngine` | `CBaseObj::PostsetChunk`, `CLightModelObj::InitEnvelope`, `CClothObj`, `CS::AddChunkFixObj` (`166_CoreShader`), `177_ModelObj`, `082_BaseScene` | The opening and the other scenes run by the C++ scene manager |

### What to do

1. **Recover the model layout.** `draw_model_vu1` still reads the unit through raw offsets (`M2C_FIELD(arg0, ..., 0x1C)`) and patches words of a packet that was built in advance. Name those fields. Write `docs/pc_port/native/model_format.md`: the packet header, its reference list, and for each referenced block the vertex layout the VU program expects (position, normal, UV, colour, two bone indices, weight).
2. **Settle where the vertex data comes from.** `vu1_programs.md` left this open: the `MSCAL` words for `DRAW_POLY` are not built in code, so the model file itself carries VIF data. If so, write a loader that reads those blocks once, when the model loads, into a plain vertex buffer. That is a file-format reader. It handles only the layouts these files use and never runs at draw time.
3. **Build meshes at load.** One `r_mesh_create` per model part, with a material from the part's texture and blend settings.
4. **Write the shaders from the program notes.**
   - `model_skinned.vert` from `DRAW_POLY`: blend position and normal from two bone matrices by the weight; three directional lights plus ambient, clamped; fog from the depth term.
   - `model_rigid.vert` from `DRAW_POLY_NW`: the same with one matrix.
   - `engine_parallel`, `engine_point` (three point lights with distance fall-off), `engine_fix`, `engine_nolight`, `engine_shadow` (planar projection, constant colour) from the five scene engines. Each has a rigid and an enveloped path.
   - One fragment shader: texture times colour with the PS2's convention that 0x80 is full brightness, fog mix, alpha test.
5. **Change the game side under the PC switch.** Where `draw_model_vu1` and the C++ chunk functions patch and reference packets, call `r_draw_skinned` or `r_draw_mesh` instead, with: the unit's local bone matrices, the camera, the light set, the ambient colour (keep the item-glow arithmetic that function already does), the depth range chosen by `InitDrawVU1`, and the unit's id.
6. **Pass bones before the camera is applied.** `INIT_POLY` multiplies each bone by the camera inside the VU. Hand the renderer the local matrices and the camera separately. The renderer needs world-space bones to blend between ticks.
7. **Leave out the PS2 rasteriser workarounds.** The guard-band constants, the "do not draw" vertex bit and the 12.4 fixed-point output have no PC equivalent. The GPU clips.
8. **Cloth.** `CClothObj` and `146_EulerClothObj` compute vertices on the CPU each tick. Send them through `r_stream_vertices`.
9. **Blend between ticks.** For in-between pictures, the renderer interpolates each object's bones from the previous tick by id. Remove models from the packet-address pairing in `gs_gpu.h`.

### Exit test

- Picture diff passes on character select (nine skinned models), the Yellow Turban battle and the opening, in all five releases.
- Weapons, horses, items and the options-screen model draw. These broke once before through a narrowed return in `init_model_texture`.
- At 120 fps a walking unit's limbs move in every picture (`DW2_BETWEENTINT` shows no model drawn at the tick's pose twice).
- Tick digest unchanged.
- The census shows no VU1 start of `MPG_Start` model entries or of the five engines. `hle_draw_poly` is then dead code.

## 6. Step 2: stage geometry

The eight stage programs reduce to three shaders on a PC, because half of them exist only to clip triangles by hand.

| VU1 program | What it does | PC replacement |
| --- | --- | --- |
| `Stage_initialize_code`, `MulMatrix` | Load fog constants; build the screen, clip, light-direction and light-colour matrices | `r_camera`, `r_lights`, `r_fog` |
| `Stage_Giftag_trans` | Forwards GS register writes in order with the geometry | Material changes: the callers `set_mipmap_off`, `set_alphatest_on`, `set_draw_ministage_env` and others set `r_material` fields |
| `Stage_base_code` | Untextured, lit, Gouraud. Briefing map only | `stage_plain.vert` |
| `Stage_base_code1`, `Stage_base_code4` | Textured, pre-lit (vertex colour as is), fogged. With and without the clipper | `stage_prelit.vert` |
| `Stage_base_code2`, `Stage_base_code3` | Textured, lit by three directional lights, fogged. With and without the clipper | `stage_lit.vert` |
| Clipper in program 6 (`SCISSOR`, `CLIP_INTER`) | Sutherland-Hodgman clipping against five planes | Nothing. The GPU clips. |

### What to do

1. **Recover the cell layout.** From `init_env_packet`, `draw_one_cell` and `draw_stage_by_link_base_main` in `020_stage`, document a stage chunk: the counts word, the optional three-quadword header, then per set a tag and the position, normal, colour and UV arrays, with the list-or-strip bit. Write `docs/pc_port/native/stage_format.md`.
2. **Upload a stage once.** At stage load, turn every cell and link object into a static mesh. The geometry does not change during a battle.
3. **Keep the game's own visibility.** `037_stageclp` decides which cells are in view, and it already uses the wide view volume. Keep it. Per tick, the game calls `r_draw_mesh` for each cell it would have sent, in the order it would have sent it.
4. **Drop the lit/pre-lit and clip/no-clip choice of program.** The cell's own flag picks `stage_lit` or `stage_prelit`. The "needs clip" decision disappears.
5. **Keep the transparent pass separate.** `draw_stage_transparent` draws after the opaque cells. Keep that order and its blend material.
6. **Convert the other stage users.** `SR::RenderStage`, `SR::RenderObject` and `SR::RenderFloor` in `131_StageRender` (the C++ scenes' stages, through `NoLightEngine` and `FixEngine` from Step 1), `draw_general_object_one`, `draw_briefing_stage` and `draw_briefing_object`, `draw_farscene` in `052_farscene`, and the minimap's small stage view, which becomes the same draws inside an `r_viewport`.
7. **Remove the uploads.** Under the PC switch `stage_mpg_send` does nothing.

Stage geometry is static, so in-between pictures need only the camera. This family should be the easiest to match exactly.

### Exit test

- Picture diff passes on every stage's first minute, the briefing map, and the minimap, in 4:3 and in 16:9 (no cell missing at the wide picture's edges).
- Fog distance and colour match on a stage with heavy fog.
- No hole appears where the hand clipper used to cut a triangle at the near plane: fly the camera through a wall with the right stick.
- The census shows no start of programs 1 to 8. `hle_third` is then dead code.

## 7. Step 3: particles, trails, shadows and 3D effects

This family is many small draw routines rather than one big one. Most of them already compute their vertices on the CPU and only use the packet to deliver them.

| What | Where today | PC replacement |
| --- | --- | --- |
| Battle streaks and sparks | `ParticleMpgStart`, fed by `set_vu1_part_data` in `035_particle`. Four particles a batch, each drawn as ten screen-facing quads along its step vector with falling alpha | `particle_streak.vert` with instancing, or expand the quads on the CPU into a stream |
| Effect billboards | `ParticleVu1`, fed by `g_MakeParticlePacketCNT` in `164_effctlow`. A matrix and a four-corner quad per item | `r_draw_stream` of quads with the item's matrix |
| Arrows | `DRAW_ARROW` in `MPG_Start`, fed by `041_arrow`. The arrow model and a fading trail strip | A rigid mesh plus a stream for the trail |
| Weapon trails | `033_locus` (`DrawLocus`, `SetWeaponLocus`), `096_locus.cpp` | Stream of strip vertices |
| Unit shadows | `039_shadow` (`DispShadow`, `DispShadow2`), `disp_shadows`, `disp_item_shadow`; `ShadowEngine` was converted in Step 1 | Blob shadows as stream quads; projected shadows in the shadow pass |
| Battle and event effects | `029_effect`, `061_eveffect`, `063_evefcty`, `059_evefunc`, `091_beffect` (`CEffect3D`), `098_feffect` | Streams; each routine keeps its own maths |
| Title crystals | `079_crystal` (`CRYSTAL_MakeCubePacket`, `CRYSTAL_SetPlatePacket`, `CRYSTAL_ZSort`) | Streams. The screen copy on their faces is Step 5 |
| Items on the ground | `049_item` (`DrawItem`) | Rigid mesh from Step 1 |

### What to do

1. **Work from the census.** Sort the remaining packet sources by primitives per frame and convert from the top.
2. **Prefer world space.** Where a routine has its vertices in world or local space before projecting, hand those and the matrix to the renderer. The picture then follows the camera in in-between frames and scales with any aspect.
3. **Accept screen space where the routine is tangled.** Several effect routines project on the CPU (`sceVu0RotTransPers`, then a fixed-point conversion) and reuse the result. For those, pass the projected vertices as floats with their depth to `r_draw_stream` in a screen-space mode. Convert the fixed-point step away: read the floats before `sceVu0FTOI4Vector`, not after. List each such routine in `docs/pc_port/native/screen_space.md` for a later pass.
4. **Give every emitter an id.** A trail, a particle group and an effect instance each need a stable id for blending between ticks. Where an effect has no natural identity, draw it at the tick's position in in-between pictures, as today.
5. **Keep the sort.** Translucent effects rely on the order the game emits them, and on `CRYSTAL_ZSort` and similar sorts. Do not add a renderer-side sort.

### Exit test

- Picture diff passes on a battle with a Musou attack, fire, arrows in flight, a mounted charge, an item pickup, and a stage intro.
- The title's crystals and the mode menu still draw (their screen copy stays on the packet path until Step 5).
- The census shows no start of `ParticleMpgStart`, `ParticleVu1` or `DRAW_ARROW`, and no 3D primitive from the units listed above. From here VU1 is never started, although `vu.c` remains for VU0.

## 8. Step 4: the 2D layer

Nearly all 2D goes through a few shared helpers, so converting the helpers converts most screens at once.

### Where 2D is drawn

- **Sprites:** `014_sprite` is the hub. It makes 16 of the game's `sceGifPkRef` calls and all 12 of its `sceGifPkAddGsDataN` calls.
- **Text:** `044_kanji` (`KPutsVifTrans`, `KspbufSelect`, `SeatspSelect`, `KPrintf`) and `012_moji`. The game draws glyphs into a buffer in memory and uploads it as a texture.
- **Battle HUD:** `070_killcnt`, `071_gagedisp`, `072_mainknj`, `073_itemmess`, `074_stopmess`, `075_etcinfo`, `076_demomess`, `077_stgtitle`, `078_timedisp`, `017_minimap`.
- **Full screens:** `081_title`, `054_charsel`, `060_briefing`, `068_stgclear`, `047_option`, `065_loading`, `080_gameover`, `053_ending`, `050_memcard`.
- **Fades:** `015_fade`.

### What to do

1. **Add `r_sprite`.** It takes a texture handle, a source rectangle in texels, a destination rectangle in the game's 640x448 space as floats, four corner colours, a blend mode and an anchor.
2. **Convert `014_sprite` first.** Its public functions keep their names and arguments. Inside, under the PC switch, they call `r_sprite` and stop building GIF tags. Every caller that goes through them needs no change.
3. **Convert the direct builders.** The HUD and screen units listed above also write packets by hand into the scratchpad. The census lists which. Convert each to `r_sprite` or `r_draw_stream`.
4. **Text.** Keep the game's glyph buffer and its layout code. Replace the upload in `KPutsVifTrans` with `r_texture_update` on a glyph atlas, and the glyph quads with `r_sprite`.
5. **State the anchor at the call, and delete the guessing.** Today `gs_gpu.h` (`g_emit`) infers from a primitive's shape whether it is scene, HUD, a full-width fade or a 4:3 background. With native calls the caller knows. Give `r_sprite` an anchor argument with these values, which are the rules Daniel already set on 2026-11-29:
   - `CENTRE_4_3`: menus and text stay in the middle 640 columns.
   - `HUD_LEFT`, `HUD_RIGHT`: battle HUD groups move to the corners.
   - `FULL_WIDTH`: clears, fades, event bars, the help line, the mist layers.
   - `BACKGROUND_4_3`: large background pictures keep their shape, black beside them.
   - `RIGHT_EDGE`: the option screen's background picture.
6. **Order, not depth.** PS2 2D is layered by draw order at one depth with a greater-or-equal test. In the 2D pass, turn the depth test off and draw in call order. Sprites that sit inside the 3D scene (name tags over units, if the census finds any) stay in the scene pass with depth.
7. **Pixel placement.** A sprite must cover exactly its pixels' columns at every internal resolution, as it does today. Keep the rule in `vk.c` that window x is picture column x times scale plus one half. Re-test the thin line beside a sprite that was fixed on 2026-11-30.
8. **PC option rows and mod menus** (`pc_option_rows.h`, `pc_mods_menu.h`) draw through the game's own option code. They follow automatically once `047_option` is converted. Check them anyway.

### Exit test

- Picture diff passes on every screen of the survey at 640x448, and by eye at x6 in 4:3, 16:10, 16:9 and 21:9.
- Text is correct in all five releases, including Japanese, and in the port's own option rows in French, German and Japanese.
- The HUD sits in the corners in wide pictures and nothing is stretched.
- At 120 fps, 2D elements that slide (the help line, the stage title) move in every picture.
- The census shows no GIF packet from any 2D unit.

## 9. Step 5: textures, screen effects and GS memory tricks

This step removes the last reasons the 4 MB GS memory exists: textures live in it, and a handful of effects read the picture back out of it. It is the least predictable step, because each trick must be understood before it can be redone.

### 9.1 Textures

Today a texture is bytes the game uploads into GS memory, and a draw names it by address in a TEX0 word. `gs_gpu.h` decodes it from that memory on demand.

1. **Decode at load.** In `005_texture` (`load_tim` and the functions around it), decode the image and its palette to RGBA8 and call `r_texture_create`. The 22 calls of `sceGsSetDefLoadImage` and `sceGsExecLoadImage` (in `002_main`, `005_texture`, `135_OpeningManager`, `154_GrayOut`) become `r_texture_create` or `r_texture_update`.
2. **Replace the TEX0 word with a handle.** Where game structures hold a 64-bit TEX0, hold a handle under the PC switch. While families are mixed, keep a table from TEX0 value to handle so both paths find the same texture. The `init_model_texture` return-width fix in `passthrough.c` goes away with this.
3. **Find palette effects.** The texture cache in `gs_gpu.h` is keyed by the palette entries a texture reads, which means palettes change under textures. List every texture that is re-decoded after a palette change (add a counter to the cache). For each, either re-upload on change or draw it with an 8-bit texture plus a palette texture and a lookup in the fragment shader.
4. **Streamed textures.** The opening streams forty textures. Use `r_texture_update` on a fixed set of handles; do not create and free per frame.
5. **Layout tricks vanish.** The game stores textures in the unused rows of its frame buffers' last pages. With handles there is nothing to preserve.

### 9.2 Effects that use the picture as an input

| Effect | How the PS2 does it | Native replacement |
| --- | --- | --- |
| Feedback blur | `SetFeedBack`, `StopFeedBack` (`003_system`), `g_FeedBackPCRTC`, `g_SetBlurPCRTC` (`164_effctlow`) program the display circuits to blend the previous picture | `r_post` pass: blend last frame's target over this one with the same weight |
| Crystals on the title and mode menu | Copy the buffer being drawn into a texture on each face | `r_copy_scene_to_texture`, at internal resolution (the host already has `texture_copy`) |
| Save, defocus and after-image | `CEffect2D` passes use a buffer as a texture | `r_copy_scene_to_texture` then a post pass per effect |
| The picture that turns grey | `154_GrayOut` reads the frame back with `sceGsExecStoreImage`, greys it in main memory and loads it back | Copy the scene to a texture, draw it with a desaturating fragment shader |
| Opening scenes | Built on the frame buffer as a texture and on destination alpha | Offscreen targets with an alpha channel; one note per scene (`101_Scene00` to `125_Scene08`) |
| Fades | Full-screen quads from `015_fade` | Already `r_sprite` with `FULL_WIDTH` after Step 4 |
| Display set-up | `sceGsSetDefDBuffDc`, `sceGsSwapDBuffDc`, `sceGsSyncV`, `sceGsSetHalfOffset`, `SetGraphicMode`, PMODE and DISPFB writes | `r_present`. There is no double buffer, field or half-line offset to manage |

### What to do

1. **Let the census find them.** Run the survey with all earlier families native and log every local-to-local transfer, every draw that samples a block a target owns, every `StoreImage`, and every write to a GS privileged register, with the game function on the stack. Each distinct line is one item for this step.
2. **Write a note per item** saying what the player sees and what the code does, before writing its replacement.
3. **Convert, compare, flip.** One item per commit.
4. **Interlace is gone for good.** The half-line offset the crystals get back today (`gstate.thalf`) is deleted with the field buffers.

### Exit test

- Picture diff passes on the title, the mode menu, the stage intro blur, a pause, the grey-out, the whole opening and the ending, at 640x448 and by eye at x6.
- The opening holds its pace, as fixed on 2026-11-30.
- The census is empty for a full survey run on all five releases: no DMA send, no VIF code, no GS primitive, no GS memory read or write, no privileged-register write.

## 10. Step 6: delete the graphics hardware

Once the census is empty, the DMA controller, VIF, VU1 and the Graphics Synthesizer are removed in one change, and the renderer stops imitating PS2 depth and coordinates.

**Entry test:** Step 5's exit test, on all five releases, with every graphics family native by default for at least one full survey run.

### What to do

1. **Tag the last build that has both paths:** `last-packet-renderer`. It is the reference for any picture regression found later.
2. **Replace the marker stream with the command list.** The per-frame list from Step 0 becomes the only path from game to renderer. Remove the VIF `MARK` hook.
3. **Delete** `port/src/dmac.c`, `gs.c`, `gs_gpu.h`, `gslib.c`, and the VIF and VU1 parts of `vu.c`. If Step 7 is not finished, `vu.c` keeps only the VU0 program until it is.
4. **Remove the build pieces.** `tools/pc_port/vu_compile.py` leaves the build. `pc_link.py` stops linking `.vutext` and the VU1 half of `.vudata`, and stops placing them at `0x1f50000`.
5. **Remove the game-side leftovers under the PC switch.** `InitVU`'s uploads, `stage_mpg_send`, `particle_mpg_send`, `InitDrawVU1`, the `sceVif1Pk*`, `sceGifPk*`, `sceDma*`, `sceGs*` and `sceDev*` calls in `003_system`, and the two packet buffers `gVif1Packet[2]`.
6. **Remove the host's GS-shaped API.** In `dw2_host.h`, `dw2_gpu_api` (targets by GS block, `read`, `write`, `texture_copy` with TA0/TA1/AEM) is replaced by the renderer interface. `gs.vert` and `gs.frag` go.
7. **Clean the projection.** Shaders no longer need the game's 2048 offset or its integer depth range. Give the renderer a plain view and projection matrix from `SetView`'s inputs and a reversed float depth buffer.
8. **Replace supersampling with MSAA** for the anti-aliasing option, if wanted; it is now possible because the renderer owns its targets.
9. **Drop the address-based frame pairing.** In-between pictures now come only from blending transforms by object id.
10. **Remove settings that no longer mean anything:** `renderer=software`, F8, `DW2_GDI`, the deinterlace options, and the diagnostics `DW2_VUC`, `DW2_VUCHECK`, `DW2_VUHLE`, `DW2_VIFCHECK`, `DW2_GSLOG`, `DW2_VRAMDUMP`, `DW2_VU1DUMP`, `DW2_DMATAGS`.

Item 10 has a consequence Daniel must accept first: without the software GS there is no fallback for a PC without a Vulkan 1.3 GPU (section 16).

### Exit test

- The survey passes by eye on all five releases, on Windows and on Linux.
- No symbol matching `sceDma`, `sceVif1`, `sceGif`, `sceGs`, `dw2_gs_`, `dw2_gif_` or `dw2_dma_` remains in the linked image (`nm`).
- Performance is no worse than `last-packet-renderer`: x6 at 120 fps holds on the reference machine.

## 11. Step 7: VU0 maths

VU0 is used only for arithmetic, so it can be replaced by ordinary C without touching the renderer. This step is independent of Steps 1 to 6 and can run alongside them.

Unlike VU1, VU0 results feed gameplay: unit movement, AI angles and the camera. The replacement must give the same numbers, and the tick digest is the judge.

### 11.1 The resident program: nine routines, 439 call sites

| Entry | Routine | Call sites | Replacement |
| --- | --- | --- | --- |
| 0x000 | `SIN_PROC` | 64 | `dw2_sin(x)` |
| 0x010 | `COS_PROC` | 60 | `dw2_cos(x)` |
| 0x020 | `SIN_COS_PROC` | 41 | `dw2_sincos(x, &s, &c)` |
| 0x030 | `ATAN2_PROC` | 83 | `dw2_atan2(y, x)` |
| 0x040, 0x050 | `ROTZYX_MATRIX`, `ROTZYX_TRANS_MATRIX` | 17 | `dw2_rot_zyx(m, angles, trans)` |
| 0x060, 0x070, 0x080 | `ROT_MATRIX_X`, `_Y`, `_Z` | 174 | `dw2_rot_x(m, a)` and so on |

1. Write each routine in C in a new `port/src/gamemath.c`, from `vu1_programs.md` section 5: the same range reduction by repeated 2 pi, the same 7th-order sine and 8th-order cosine polynomials with the coefficients `init_vu0_regs` loads, the same eight-term arctangent with its octant selection, and `atan2(0, 0) = 0`. Do not call libm.
2. Follow the VU's number rules inside these routines (results rounded toward zero, tiny values read as zero, overflow clamped), using a few inline helpers. This is what keeps the outputs bit-identical. Whether to keep this is a decision for Daniel (section 16).
3. **Mind the hidden state.** The rotation routines multiply into the matrix held in registers VF16 to VF19, so successive calls compose, and `ROTZYX_TRANS_MATRIX` parks a vector in VU0 memory. In C, make that matrix an explicit argument. Find each call sequence that relies on the carried matrix and thread a local variable through it.
4. Before switching, prove equality: a test that feeds 10 million random and edge-case inputs to both the interpreter and the C routine and compares every output bit. `DW2_VU0TEST` is the starting point.
5. Point the `ee_vu0_*` macros in `ee_macros.h` at the C routines under the PC switch.

### 11.2 Inline vector instructions

`ee_macros.h` holds 93 assembly statements (`ee_vsub_xyzw`, `ee_vadd_xyzw`, `ee_copy16` and the rest), and seven game units hold 16 more assembly statements of their own. On the PC, `ee_macros_pc.py` turns each into a replay of its instructions on a global register file.

1. **Classify every primitive** with a small tool, `tools/pc_port/vu0_liveness.py`: which registers it reads before writing, and which it leaves written. A primitive that reads nothing left by another and whose outputs all go to memory is *self-contained*. The rest are *stateful*.
2. **Self-contained primitives:** hand-write each as a plain inline function on `float[4]` in a new `port/include/ee_macros_native.h`. `ee_vsub_xyzw(out, a, b)` is four subtractions. The 128-bit copies become `memcpy`.
3. **Stateful primitives:** find the sequences in game code that pass values between primitives through registers (a load in one macro, an add in the next, a store in a third). Rewrite each sequence's PC branch with local variables. The original macro calls stay in the PS2 branch.
4. **The integer and status reads** (`cfc2`, 105 uses; `vclipw`, 65 uses) are clip tests and flag checks. Write each as the comparison it performs.
5. **Test each primitive** against the generated replay with random inputs before switching, then delete `ee_macros_pc.h`, `ee_macros_pc.py`, `dw2_vu0.h`, the VU0 state in `runtime.c`, and what is left of `vu.c`.

`port/src/vu0lib.c` (the 36 `sceVu0*` functions) is already plain C written to keep the library's operation order. It stays, and can lose its dependence on `dw2_vu0.h` helpers at the same time.

### Exit test

- Tick digest identical to the baseline over the whole survey on all five releases.
- The two equality tests pass and are kept as unit tests on the build guest.
- No `dw2_vu0` symbol in the linked image; `vcallms` appears nowhere in the PC build's preprocessed source.

## 12. Step 8: sound

Sound is close to native already; what remains is that sound effects and voices are played out of a copy of PS2 sound memory. This step is independent of graphics and can run at any time.

**Today:** music (`koeiAds*`) is a stream decoder over `BGM.BNS` and is fine as it is. For effects and voices, `audio.c` allocates 1 MB as IOP memory and 2 MB as SPU memory. `kesSndLoadToMem` reads a bank header (HD) to an IOP address, `kesSndLoadVoice` reads its samples (BD) to an SPU address, and `kesSndHSynLoad` binds the two by address. Voices then read ADPCM blocks from the SPU image as they play. Set-up arrives as batches of SPU register writes (`kesSndSdProcBatch`).

### What to do

1. **A bank object.** Parse an HD once into C structures: programs, splits (with their transpose and volume, which the 2026-11-29 audit added), sample sets, samples and their addresses in the BD. Decode each sample's ADPCM to 16-bit PCM once, with its loop start and end. Keep the bank in host memory.
2. **Handles, not addresses.** The game passes IOP and SPU addresses it got from `sceSifAllocIopHeap`. Under the PC switch in `045_msnd`, hold a bank handle instead, and change the three load calls to `snd_bank_load(disc sector, size)` returning it. Remove the IOP heap allocator from `platform.c`.
3. **A mixer with plain voices.** Each voice has a PCM pointer, a 16.16 position and step, left and right gain, a loop range and a release ramp. Every sample on the five discs uses the same envelope, so the envelope is two constants, not a general ADSR machine.
4. **Fixed set-up instead of register batches.** `InitSnd`'s register list becomes a small configuration: master volume, the reverb on, the reverb send chosen by bits 2 and 3 of the sample's attribute. `kesSndSdProcBatch` does nothing on the PC.
5. **Reverb.** Keep the current reverb code as an ordinary audio effect with the "studio B" constants built in, and drive it from the mixer. It is a filter network, not a chip model. If Daniel prefers a different room reverb, this is the place (section 16).
6. **Commands.** `kesSndProcessBatch` takes words that `045_msnd`'s own encoders produce. First keep the word format and decode it straight into mixer calls. Later, under the PC switch, have `045_msnd` call `snd_note_on`, `snd_note_off`, `snd_volume` and `snd_program` directly and delete the decoder.
7. **Status.** Character select waits on `kesSndHSynGetChStat` for a voice line to finish. Answer it from the mixer's voice state.
8. **Voice language** (`voice=`, the UNDUB image) chooses which disc a bank is read from. That logic sits above the bank object and does not change.

### Exit test

- `DW2_WAV` capture of the survey with a fixed seed matches the baseline: same events at the same sample positions, and a residual small enough to be rounding. Listen to ten voice lines, the menu sounds and one battle.
- No beep after a sound (the defect fixed on 2026-11-29 stays fixed).
- `iop_ram`, `spu_ram` and `sceSifAllocIopHeap` no longer exist in the PC build.

## 13. Step 9: the memory model

After Step 6 nothing reads packets at fixed addresses, so the PS2 address map can be taken apart piece by piece until the game is an ordinary program that runs at any address.

**Entry test:** Steps 6, 7 and 8 are finished. Taking the address map apart is far easier when nothing else is changing, and the tick digest and sound baselines must be stable to judge it.

**Today** `ps2mem.c` maps one 32 MB object at `0x00100000` and again at the two uncached mirrors, plus pages for the timers (`0x10000000`), DMA (`0x10008000`), interrupt controller (`0x1000f000`), VU memory (`0x11000000`), GS registers (`0x12000000`) and the scratchpad (`0x70000000`). The game's data is linked at `0x00200000` inside that window, its code at `0x13000000`. `malloc` for the game hands out the PS2's 27 MB from the window, and the game thread's stack sits inside it.

### What to do, in this order

1. **Hardware register pages.** Five functions read EE timers (`set_main_callback`, `init_comalgo`, `load_comalgo`, `get_can_use_demo`, `msPlayMovie`), mostly to seed `rand` and to time movies. Replace each read with `dw2_timer_count()` under the PC switch, keeping `DW2_FIXED_SEED`. The GS, DMA and VU pages have no readers left after Steps 5 to 7. Unmap them all and run the survey: any missed access now crashes with a clear address in the crash log.
2. **Scratchpad.** 101 functions in 36 units use it, nearly all as a place to build packets, which is gone. What remains is small: the double-buffer index at `0x70003FFC` (read as a literal in `draw_model_vu1` and others), the draw-link list of `037_stageclp`, and temporaries. Give each a named variable under the PC switch. Then unmap the page and run the survey.
3. **Uncached mirrors.** Eight units OR `0x20000000` or `0x30000000` into a pointer (15 places), and seven functions build kernel-segment addresses. Wrap each in a macro that is the identity on the PC. Remove the two mirror mappings. `FlushCache` and its relatives (95 uses) are already empty; delete the calls under the PC switch.
4. **Uninitialised reads.** The game stack was moved into PS2 memory because some functions read locals they never set, and a stale PS2 address reads as a harmless tiny float while a host stack address reads as a NaN. Fix the cause: compile game units with `-ftrivial-auto-var-init=zero`, then move the game thread to a normal host stack and drop `-Wl,--wrap=main`. Confirm with the tick digest; zero and 1e-38 should behave the same, and any place where they do not is a real bug to guard in source.
5. **Heap.** Replace the window allocator with an arena obtained from the host at any address. Keep its size at the release's PS2 heap size at first, so out-of-memory behaviour and `heap_check` stay comparable, then allow it to grow.
6. **Address independence.** Remove the fixed link addresses from `pc_link.py`'s linker script and link the image as an ordinary relocatable program. Before deleting `ps2mem.c`, prove nothing depends on the old addresses: link once with the data moved by `0x10000000`, run the survey, and compare the tick digest. Then turn address randomisation on.
   - The 59 data words that looked like pointers but were numbers were fixed on 2026-11-28 (`data_false_pointers.py`). Re-run that tool; it must report none.
   - Search for pointers used as numbers: comparisons against address ranges, pointers stored in 32-bit fields with flag bits, and pointer differences across objects.
7. **Delete** `port/src/ps2mem.c`, `port/include/ps2mem.h`, `host_linux/host.ld`, the address reservation in `dw2.exe`, and `DW2_WATCHPAGE`.

### 64-bit

A 64-bit build is not needed for "nothing emulated": a 32-bit program is still native. It is needed for Musou Mix, and this is the cheapest moment to do it because the address assumptions have just been removed. If Daniel wants it now (section 16), follow section 5.1 of `BUILD_PLAN.md`:

1. Add a size assertion for every structure that is read from a disc file or laid over a buffer, with the size from the PS2 build (`layout_audit.py` has them).
2. In those structures, store pointers as 32-bit offsets behind accessor macros that are the plain pointer on the PS2.
3. Keep `pc_model.py`'s data model (64-bit `long`, 4-byte C++ `bool`, GCC 2.9 alignment) for file-backed structures only.
4. Build with `-m64` and repeat the survey and the digest. The x87 float-return shim disappears on its own, because 64-bit code returns floats in SSE registers.

### Exit test

- The process map shows no mapping at a fixed PS2 address, and the game runs with address randomisation on, for the whole survey, on all five releases.
- Tick digest identical to the baseline.
- A 30-minute attract loop ends with the heap where it started (the 2026-11-30 leak check).

## 14. Step 10: the remaining layers

Four smaller layers are not hardware models, but each makes the program behave as if it were still compiled for and running on a PS2. They go last because they depend on the earlier steps.

### 14.1 The float trap

`eefpu.c` runs the game with SSE exceptions unmasked. When an instruction would produce infinity or NaN, a handler decodes it and writes the result the PS2's FPU would give: the largest finite value for a division by zero, the root of the magnitude for a negative square root, saturation for an out-of-range conversion.

1. Add a logging mode that records every trapping instruction with its function, without changing the fix-up. Run the survey and two long battles on each release. The result is a list of sites.
2. At each site, change the source under the PC switch to say what the game relies on: `ps2_div(a, b)`, `ps2_sqrt(x)`, `ps2_ftoi(x)` from a small header, or a plain guard such as "if the length is zero, skip". `SetView`'s `320 / tan(0)` is the known example.
3. When a full survey traps nowhere, mask the exceptions and delete `eefpu.c` and `nanstep.c`. Keep the logging mode as a test build for a few weeks.
4. Keep flush-to-zero and denormals-are-zero set. They are processor modes, not emulation.
5. `mathfix.c` (libm results kept finite at the edges) is game behaviour. Fold it into the same header.

### 14.2 The interrupt model

`platform.c` delivers a 60 Hz vertical blank by interrupting the game thread with a signal and running the game's handlers on its stack. `signals.c` reproduces that on Windows. The game does real work in those handlers: `main_callback` sends the frame, and the loading screen animates from there while the main thread reads the disc.

1. Call the handlers cooperatively instead: from the replacement for `sceGsSyncV` and `wait_vsync`, and from inside the port's blocking services (disc reads, movie frames), which are the only places the main thread waits for long.
2. Where the loading animation needs to run during a long computation, add explicit yield calls under the PC switch at the loop the profiler shows.
3. Remove the timer signal, the asynchronous delivery in `signals.c`, and the interrupt-controller bookkeeping. Keep `AddIntcHandler` only as "register a per-tick callback".

This is the riskiest small item, because timing bugs here are intermittent. Test with the opening, every loading screen, and the 20-minute attract loop.

### 14.3 Call and object-model shims

The matched source reproduces PS2 machine code, and some of it only works because of how that machine passes arguments. The link fixes this up today (`abi_shims.py`, `passthrough.c`, narrow-return and float-return shims), and `cxx_virtual.py` rewrites 61 files so that modern C++ uses GCC 2.9's object layout.

1. **Prototypes.** `abi_report.json` lists every call whose caller and definition disagree. Correct the declaration in the header under the PC switch so both sides agree, one pair at a time, until the report is empty. Then delete the shims and `passthrough.c`.
2. **C++ objects.** This is optional for the goal: the rewrite is a compile-time transformation, not something running. Leave `cxx_virtual.py` in place unless the 64-bit work or Musou Mix needs the compiler's own object model. If so, follow `docs/pc_port/cxx_abi.md`, starting with the five classes whose size differs (`CBaseObj`, `CFixModelObj`, `CEffect2D`, `CEffect3D`, `CLocus`).

### 14.4 The Windows loader

On Windows the game is a Linux program image that `dw2host.dll` loads and serves with about 65 Linux C library functions and Linux-style signals.

1. After Step 9 (no fixed addresses) and 14.1 and 14.2 (no signals needed), build the game for Windows directly with the MinGW-w64 compiler `build.sh` already uses for the host, linking the host code in.
2. Each release becomes an ordinary `dw2-us.exe`, `dw2-jp.exe` and so on, or one `dw2.exe` with a DLL per release. The launcher picks by the disc found, as now.
3. Delete `linux_abi.c`, the ELF loader in `host_main.c`, and the rest of `signals.c`. Crash logs come from a normal Windows exception filter.
4. The Linux build is already an ordinary program and needs only the same clean-ups.

### Exit test

- Survey and tick digest pass on all five releases with exceptions masked and no signal handlers installed.
- `abi_report.json` is empty.
- On Windows, the game starts from a single native executable per release, and a forced crash still writes a crash log.

## 15. Verification

Four standing tests run after every step, and one audit runs at the end. Each step's own exit test is in its section.

### Standing tests

| Test | Proves | Tool | Runs when |
| --- | --- | --- | --- |
| Survey run | Every screen still works | Scripted pad, `DW2_SHOTS`, per release | After every commit that flips a default |
| Picture diff | A native family draws what the packet path drew | `shot_compare.py`, family on against off | Steps 1 to 5. Not possible after Step 6 except against `last-packet-renderer` |
| Tick digest | Gameplay did not change | `DW2_FIXED_SEED=1`, per-tick hash | After every step. Must be identical, not close |
| Sound capture | The mix did not change | `DW2_WAV` | Step 8, and after 14.2 |

Keep the existing five-region PS2 proof running for any change that touches `src/` or `include/` outside a PC guard.

### Final audit

The migration is finished when every line below is true for all five releases, on Windows and Linux.

- [x] The files named in section 1, item 8, are gone, and nothing includes them.
- [x] `nm` on the image shows no symbol matching `sce(Dma|Vif|Gif|Gs|Dev|Vu0|Vpu)`, `dw2_vu`, `dw2_gs`, `dw2_dma`, `iop_`, `spu_` or `ps2mem`.
- [x] The image has no `.vutext` or `.vudata` section.
- [x] A search of the PC build's preprocessed game source finds no `0x1000`, `0x1100`, `0x1200` or `0x7000` address constant used as a pointer, and no `| 0x20000000` that makes an address (the uncached mirror; bit 29 of the sound driver's note word is a number, and `tools/pc_port/final_audit.py source` names each such site in its verdict).
- [x] The process map has no mapping at a fixed address; address randomisation is on.
- [x] No signal or exception handler is installed except the crash logger.
- [x] SSE exceptions are masked.
- [x] `abi_report.json` is empty.
- [x] On Windows the game is a native executable; `linux_abi.c` is gone.
- [ ] The survey, the tick digest and a hand-played battle pass.
- [x] `BUILD_PLAN.md`, `port/host_windows/README.md` and `port/host_linux/README.txt` describe the program as it now is, and the removed settings are gone from `dw2.ini`'s defaults and the launcher.

## 16. Order of work, risks and decisions

Graphics is one long chain; VU0 maths and sound are side tracks that can start any time; the memory model and the last layers come after everything else.

```
Step 0  Scaffolding (renderer interface, switches, census, tick digest)
  |
Step 1  Character models          Side tracks, start any time:
  |                                 Step 7  VU0 maths
Step 2  Stage geometry              Step 8  Sound
  |                                 (both finished before Step 9)
Step 3  Particles and 3D effects
  |
Step 4  2D layer
  |
Step 5  Textures and screen effects (census ends empty)
  |
Step 6  Delete DMA, VIF, VU1 and GS
  |
Step 9  Memory model (optional 64-bit)   <- also needs Steps 7 and 8
  |
Step 10 Last layers -> Final audit (section 15)
```

Read down the left column. Step 6 starts only when Step 5 leaves the census empty. Step 9 starts only when Step 6 and both side tracks are done.

### Risks

| Risk | Why it matters | What limits it |
| --- | --- | --- |
| The matched source is exact but not yet typed | Many routines reach into structures by raw offset (`M2C_FIELD(arg0, ..., 0x1C)`). Every family starts with recovering layouts before any drawing code can be written. This is the main cost of Steps 1 to 5 | The layout notes in rule 8; start with the functions the census ranks highest |
| Model and stage files hold data shaped for the VU | The loader must read those blocks. If the shapes vary more than expected the loader grows | Settle it first in Step 1, item 2, before writing shaders |
| Unknown number of GS memory tricks | Each is its own small investigation | The census in Step 5 turns "unknown" into a list |
| Mixed frames draw in the wrong order or depth | Flicker or missing objects while families are half converted | The marker design and the test triangle in Step 0 |
| The reference disappears at Step 6 | Later picture bugs have nothing to diff against | The `last-packet-renderer` tag; do not start Step 6 early |
| Cooperative vertical blank changes timing | Intermittent stalls on loading screens or in the opening | Do it last, alone, with the long attract run |
| Five releases | Japan's game is laid out differently; Europe's timing is scaled | Every exit test runs on all five before a default flips |

No effort figures are given here because none have been measured. By size, Steps 1 to 5 are most of the work, and Step 5 is the least predictable.

### Decisions needed from Daniel

| # | Decision | Options | Suggested |
| --- | --- | --- | --- |
| 1 | How close must a native picture be to the packet path's? | Pixel-identical, or within a small numeric threshold and identical to the eye | Threshold. Float shaders cannot reproduce the GS's integer blending bit for bit |
| 2 | May the software renderer and the GDI fallback be dropped at Step 6? | Drop them, or keep the GS model alive for PCs without Vulkan 1.3 | Drop. Keeping them means the goal is never reached |
| 3 | Must the VU0 maths stay bit-identical? | Same polynomials with the VU's rounding, or the same polynomials with ordinary rounding | Bit-identical. It keeps the tick digest and any comparison with the PS2 valid |
| 4 | Reverb | Keep the current effect with its preset, or a new room reverb | Keep. It is what the game sounds like |
| 5 | 64-bit | With Step 9, or later before Musou Mix | With Step 9, while the address work is fresh |
| 6 | C++ object model | Leave the compile-time rewrite, or convert the 61 files | Leave it until something needs the change |

**Decided by Daniel, 2026-11-30:** (1) pixel-identical: a family switches to native only when its pictures are
the same, pixel for pixel, as the packet path's at the same settings (so the native path hands Vulkan the same
vertices, states and blending the GS translator does); (2) drop the software renderer and the GDI fallback at
Step 6; (3) VU0 maths bit-identical; (4) keep the reverb; (5) 64-bit with Step 9; (6) leave the C++ object model.

### Start here

1. Commit the 43 open files, tag `pre-native-2026-11-30`, write the backup.
2. Add the authorization block to `AGENTS.md` and link this instruction from `BUILD_PLAN.md`.
3. Build the census, the tick digest and the survey recording (section 4.4). Their output is the measured to-do list for everything that follows.
