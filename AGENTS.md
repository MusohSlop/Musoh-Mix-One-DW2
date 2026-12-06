# Japanese Dynasty Warriors 2 matching
User supplied the HW:DE fast-matching workflow. This new PS2 target has no inherited HW repository, compiler, checker or census. Bootstrap only what is needed for exact function matching; do not apply AArch64 flags or addresses to MIPS.
- Optimize exact functions/hour. Only tools/check.py exact byte comparison counts. Decompiler output and semantic similarity do not count.
- Six isolated slot worktrees/branches, nonoverlapping bands. Short working/matched/tried lines in docs/slot_X_claims.txt; one brief status per slot. No per-function prose, receipts, reservation/review machinery or semantic harnesses.
- Skip library/SDK functions and functions larger than 6000 bytes. Ten-minute cap per near miss, bounded runs. Never change already exact functions; rerun affected units on header changes.
- No inline assembly or byte emission to claim C matches. Tag intent-distorting tricks FAKEMATCH.
- No full game linking/builds, emulator work, additional asset extraction, or speculative data/vtable reconstruction. Compile function objects only.
- Local commits only, never push. Do not merge slots. Never commit game data, extracted binaries, vendor tools or absolute local paths.
- Original inputs remain untouched. Save all ongoing work and checkpoints on the PC. A Google Drive upload requires a new user request. Tooling agents finish minimal checker/compiler setup, then freeze shared checker and global flags for matching.
- Claims and statuses must distinguish exact, mismatch, invalid and blocked. Tool crashes are failures, never zero matches.
- The user requests sustained matching until usage runs out or they stop the work. A checkpoint or an exhausted short list is not a stopping point: move to another grounded candidate, missing compiler combination, or newly proven source family. Do not report quota exhaustion without an actual limit being observed.
- Screen for actual function definitions, not mentions in claims, declarations, or call sites. Match balanced parameter parentheses before the definition body; `if (function(...)) {` is not a function definition. A prior inspection without a retained complete body does not make a function fully attempted.

## User authorization after checkpoint 003
The user explicitly authorized whatever is necessary to continue decompilation. Focused checker improvements, supported object relocation/linking, address-qualified symbol selection, toolchain fixes and additional required tooling are now authorized. Preserve exact-byte proof, the existing exact sources, original inputs, honest failure states, local-only Git, and PC checkpoint backups. Never force a match by copying original instruction bytes or guessing unresolved bindings. New defaults require regression checks of all existing exact units. Six agents should be used whenever their tasks are independently productive.

## Local Codex workflow

Start with [the PC handoff guide](docs/LOCAL_HANDOFF.md). Keep six independently useful translation-unit lanes and reuse their sparse worktrees. Check candidate addresses against the latest committed ledger before assignment and integration. Start with a concrete source hypothesis backed by the original or a verified sibling. Use the rest of the bounded search when the first results narrow the remaining difference.

Use the local verifier to cache compiled objects and rerun byte comparison. Accept status only from the passing report for the current source commit. Keep reports and caches local. The handoff guide describes restoring historical Drive dependencies and supersedes the upload steps in older workflow notes.

## User authorization: linking (2026-11-18)

The user explicitly requested beginning to link the existing decompiled code.
The earlier function-objects-only restriction does not apply to this linking
work. `tools/link_build.py` and `docs/LINKING.md` describe the new GNU ld stage:
freshly rebuild/check accepted source functions, link them at their original
addresses, and verify an original-layout executable with retained reference
ranges explicitly accounted for. This is not a claim of complete source recovery.
Preserve existing source edits and the unchanged checker/profiles. Build from
isolated snapshots when other matching work is active; keep outputs, source
archives, hashes, and local commits on this PC. The user also instructed not to
stop work merely for checkpoints or milestone updates.

## User authorization: moving the PC port to fully native (2026-11-30)

The user asked for the PC port to stop emulating PS2 hardware (DMA, VIF, VU0/VU1, GS, IOP/SPU memory, the PS2
address map). Follow [docs/pc_port/NATIVE_PLAN.md](docs/pc_port/NATIVE_PLAN.md): it gives the steps in order,
each with its exit test, and the decisions still open with the user (section 16). Rewriting game routines for
the PC build behind `DW2_PLATFORM == DW2_PLATFORM_PC` is permitted for this work; the clean copy of the
decompiled sources stays the tag `clean-decomp-2026-11-29`.

## Native conversion: autonomous run and lanes (2026-12-01)

Daniel asked for the native conversion to continue without him until NATIVE_PLAN.md section 15's final audit
passes. His decisions in section 16 stand; every other call is made by the agent and recorded in the plan's
Progress as "Decided (agent): ...". Only an irreversible choice that could go either way, or one that would change
gameplay or the look against his decisions, waits: a "**Waiting on Daniel:**" line at the top of Progress, and work
moves on to something else meanwhile.

The session on `main` does Steps 5 and 6 and integrates the lanes (docs/pc_port/native/lanes/README.md):
native-vu0, native-layouts and native-tests, each in `..\worktrees\<lane>` on branch `<lane>`. **Only main edits**
`port/src/gs.c`, `port/src/gs_gpu.h`, `port/src/render.c`, `port/src/render_pk.c`, `port/src/dmac.c`, `port/src/vu.c`,
`port/src/native_*.c` and `port/include/dw2_render.h`. Lanes keep to the files their brief allows; `platform.c` and
`runtime.c` are shared with small separate hunks. Long runs on the Linux build guest take its lock
(`flock /tmp/dw2-vm.lock`); lane outputs stay under `/tmp/<lane>`.
- 2026-12-02: for the run of lane native-stage, `port/src/native_stage.c`, `port/src/native_model.c` and the stage and
  model game units of its brief belong to that lane, not to main; main keeps the other files listed above.
- 2026-12-02: lane native-stage has handed back (merged at 7d6f3111); `port/src/native_stage.c`, `native_model.c` and
  those game units are main's again.
- 2026-12-02: for the run of lane native-vu1, `port/src/native_stage.c`, `port/src/native_model.c`,
  `port/include/dw2_native.h` and the game units of its brief belong to that lane; main keeps gs.c, gs_gpu.h, render.c,
  render_pk.c, dmac.c, vu.c and dw2_render.h (Step 5).
- 2026-12-02: lane native-vu1 has handed back (merged at 3cc9422c). For the runs of lanes native-scenes and
  native-textures: native-scenes owns `native_stage.c`, `native_model.c`, `port/include/dw2_native.h` and the C++ scene
  and model units of its brief; native-textures owns `render.c`, `port/include/dw2_render.h`, `gs_gpu.h`,
  `texstore.c` and the texture loaders and TEX0 users of its brief. Main keeps `gs.c`, `dmac.c`, `vu.c`, `render_pk.c`
  and `platform.c`, integrates both, and does the frame's command list once both are in.
- 2026-12-02: lane native-textures has handed back (merged at f50ff6e3); `render.c`, `dw2_render.h`, `gs_gpu.h`,
  `texstore.c` and the texture loaders are main's again. native-scenes keeps its files until it hands back.
- 2026-12-02: lane native-scenes has handed back (merged at 77e51cba). For the run of lane native-hw (Step 6's end),
  that lane owns `gs.c`, `gs_gpu.h`, `render.c`, `render_pk.c`, `dmac.c`, `vu.c`, `gslib.c`, `texstore.c`,
  `native_stage.c`, `native_model.c`, `dw2_render.h`, `dw2_native.h`, `dw2_host.h`, the host's renderer and the game
  units of its brief; main only merges and tests until it hands back.
- 2026-12-02: lane native-hw's first part is merged (c856ccd4: dmac.c, the VIF and VU1 gone). Its second part runs as
  branch `native-hw2` (`..\worktrees\native-hw2`) with the same ownership as above until it hands back.
- 2026-12-02: lane native-hw2 has handed back (merged at 40b703d4); its files are main's again.
- 2026-12-02: lanes native-gpu, native-libs and native-vu0b open from 8ffe73f5 (briefs in docs/pc_port/native/lanes/).
  For their runs: native-gpu owns `gs.c`, `gs_gpu.h`, `render.c`, `render_pk.c`, `gslib.c`, `texstore.c`,
  `dw2_render.h`, `dw2_host.h`, the hosts' renderers and the display set-up's game units (every `sceGs*` call);
  native-libs owns the game units' `sceVif1Pk*`/`sceGifPk*`/`sceDma*` calls, those library units and a new
  `draw2d.c`; native-vu0b owns `vu.c`, `native_vu0.c`, `vu0lib.c`, the VU0 macro layer and the VU0 sequences'
  units. `pc_link.py`, `platform.c`, `runtime.c`, `ps2mem.c`, `include/ee_macros.h`: shared, small separate hunks.
  Main merges and tests until they hand back.
- 2026-12-02: lane native-vu0b has handed back (merged at 4948e5f5); `vu.c` (now only under port/tests/ref/), `native_vu0.c`, `vu0lib.c` and the VU0 macro layer are main's again. Main's baselines of 4948e5f5 replace 40b703d4's (the heap moved -64 KB).
- 2026-12-02: lane native-gpu has handed back (merged after native-vu0b); the renderer files and the display units are main's again; native-libs keeps its files.
- 2026-12-02: lane native-libs has handed back (merged); its game units and draw2d.c are main's again. No lane runs.
- 2026-12-02: lanes native-lists and native-map open from 462afce0. For their runs: native-lists owns `render.c`,
  `render_gpu.c`, `display.c`, `draw2d.c`, `native_stage.c`, `native_model.c`, `dw2_render.h`, `dw2_draw2d.h`,
  `dw2_native.h` and the opening's C++ units; native-map owns `ps2mem.c`, `ps2mem.h`, `host_linux/host.ld`, the
  hosts' address handling, the memory tools and lists, and the cache-call, mirror, scratchpad and register-read
  sites. `pc_link.py`, `platform.c`, `runtime.c`, `services.c`: shared, small separate hunks.
- 2026-12-02: lane native-lists has handed back (merged at e33f1882); the renderer, natives and opening units are main's again. native-map runs.
- 2026-12-03: lane native-map has handed back (merged at e300363f); ps2mem.c, the hosts' address handling and the
  memory tools are main's again (main finishes Step 9 items 6-7 and the `-m64` switch). Lanes native-m64-data and
  native-m64-types open from e300363f: native-m64-data owns the data units (`src/**/_data.c`), their readers' PC
  branches, the loaders of memory/files.md and `tools/data_units.py`; native-m64-types owns the game's structure
  definitions and views and the pointer casts in game code (memory/layouts64.md, pointers64.md). `include/*.h`,
  `memory_report.py`, `m64_audit.py`: shared between the two, small separate hunks. Neither edits `port/`,
  `pc_link.py` or the hosts (main's).
- 2026-12-03: lane native-win opens from main after Step 9 (Linux) is committed: it owns `port/host_windows/` (all of
  it), the Windows parts of `pc_link.py` (the target switch and the Windows link: small separate hunks; main edits
  pc_link.py too, for the -m64 switch), `dw2_host.h`'s thread-block part and port/src hunks under
  `#ifdef DW2_HOST_WINDOWS`; `runtime.c` and `platform.c` shared (small separate hunks). It edits no game source and
  no renderer file.
- 2026-12-03: lane native-blur opens (the feedback blur, Daniel's decision of 2026-12-02): it owns `display.c`,
  `render_gpu.c`, `render.c`, `dw2_render.h` and the feedback's game units (InitFeedBack/SetFeedBack/StopFeedBack,
  g_InitPCRTC/g_FeedBackPCRTC, g_SetBlurPCRTC, and scene 06's or the stage title's if needed); not the Vulkan host.
- 2026-12-03: lanes native-win (merged at a55fc1a7) and native-blur (merged at d36f7c03) have handed back: the
  Windows host, the renderer files and the feedback's units are main's again. Lanes native-m64-data and
  native-m64-types run a second time from 09ee4651 with the same ownership as above, except that maindata and
  Group/group_info are native-m64-data's this run, and the cloth classes' views native-m64-types' (CClothData::Create's
  loader native-m64-data's).
- 2026-12-03: lanes native-m64-port and native-libm open from bc6c9a2b. native-m64-port owns `port/` (all of it),
  `pc_link.py`, `pc_win.py`, `abi_shims.py`, `pc_model.py`, the hosts' build scripts and the A/B tools, for the
  `-m64` switch and the port's 64-bit work; native-libm owns `port/src/mathfix.c`, a maths file beside it and its
  test tool, with small separate link-order hunks in pc_link.py / pc_win.py / the build scripts. Neither edits game
  sources.
- 2026-12-03: native-m64-data done (second run merged at 0b1a0149); native-m64-types' second run merged at f7abc34d and
  its third run opened from d86ee5ce with the same ownership, plus `PC_SDK_PATCH` entries in `tools/pc_port/pc_syntax.py`
  for the SDK-assisted units' views and `tools/pc_port/cxx_virtual.py` (HorseObj's vtable entries). Lane
  native-initwords opens: it owns the function bodies (PC branches) of the game units whose VIF codes and GIF tags it
  guards out, `tools/pc_port/packet_words.py` and `docs/pc_port/native/memory/packetwords.md`; it shares game units
  with native-m64-types (that lane: the structure views and casts; small separate hunks) and edits nothing in port/.
- 2026-12-03 (night): lanes native-m64-types, native-m64-port, native-libm and native-initwords are done and merged
  (9711c122, b7c663dd, 8b534069, b602c3d6); port/ is main's again. Two lanes open from main's commit that opens them:
  native-byname owns port/src/render.c, render_gpu.c, draw2d.c, display.c, native_stage.c, native_model.c,
  native_dev.c, the renderer headers (dw2_render.h, dw2_draw2d.h, dw2_native.h), include/dw2_setprim_rec.h, the game
  units' PC branches of the item-1 sites, packet_words.py and packetwords.md, and host_linux.c's `native=` lines;
  native-m64-run owns the 64-bit work everywhere (game views, casts and 64-bit PC branches, the data units' 64-bit
  sizes, include/dw2_fileptr.h, PC_SDK_PATCH, the m64 tools, digest_map.py, abi_shims.py, pc_link.py, pc_win.py,
  pc_model.py, the build scripts, digest64.c, heap.c, small 64-bit hunks elsewhere). Main keeps posix.c, runtime.c,
  frame_parity.c, settings.c and the rest.
- 2026-12-03 (evening): native-byname is done (three runs merged, last d484b2f0); its files are main's again.
  native-m64-run keeps the 64-bit work everywhere.
- 2026-12-06: native-m64-run's third run is split: native-m64-run finishes US (the full US m64_check, its fixes, the
  64-bit CPU measurement); lane native-m64-rel opens from native-m64-run's 04229db12 for jp, eu, fr and de (m64_check)
  and the five 64-bit Windows programs under wine64. native-m64-rel owns the release-specific 64-bit fixes; units both
  releases use, the m64 tools and port/ stay native-m64-run's (native-m64-rel changes them only when a check cannot
  pass otherwise, in small separate commits).
