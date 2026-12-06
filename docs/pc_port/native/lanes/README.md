# Native plan lanes

Daniel asked (2026-12-01) for the native conversion (docs/pc_port/NATIVE_PLAN.md) to run on its own until the final
audit (section 15) passes, with parallel lanes for the work that does not touch the graphics chain. Main (the
session that owns `main`) does Steps 5 and 6 and integrates the lanes.

| Lane | Branch / worktree | Brief |
| --- | --- | --- |
| native-vu0 | `native-vu0`, `..\worktrees\native-vu0` | [native-vu0.md](native-vu0.md): Step 7.2, the inline VU0 primitives |
| native-layouts | `native-layouts`, `..\worktrees\native-layouts` | [native-layouts.md](native-layouts.md): the raw-offset structures of the packet builders |
| native-tests | `native-tests`, `..\worktrees\native-tests` | [native-tests.md](native-tests.md): pad scripts and exit tests on five releases, then Step 8 and Step 10.3 |
| native-memory | `native-memory`, `..\worktrees\native-memory` | [native-memory.md](native-memory.md): Step 9 preparation (PS2 addresses, 64-bit) |
| native-effects | `native-effects`, `..\worktrees\native-effects` | [native-effects.md](native-effects.md): Step 5 preparation (screen effects, palettes; notes only) |
| native-stage | `native-stage`, `..\worktrees\native-stage` | [native-stage.md](native-stage.md): Step 6 for the stage and the models (natives on named state, builders without VIF codes); done, merged |
| native-vu1 | `native-vu1`, `..\worktrees\native-vu1` | [native-vu1.md](native-vu1.md): Step 6 for the arrows, particles and engines, then the frame parity word; done, merged |
| native-scenes | `native-scenes`, `..\worktrees\native-scenes` | [native-scenes.md](native-scenes.md): the opening's C++ scenes off VU1 and the VIF; done, merged |
| native-textures | `native-textures`, `..\worktrees\native-textures` | [native-textures.md](native-textures.md): Step 5's game side (decode at load, handles); done, merged |
| native-hw | `native-hw`, `..\worktrees\native-hw` | [native-hw.md](native-hw.md): Step 6's end: the command list; DMA, VIF, VU1 and the GS model deleted (two runs, native-hw and native-hw2); done, merged |
| native-gpu | `native-gpu`, `..\worktrees\native-gpu` | [native-gpu.md](native-gpu.md): Step 6's port side: the display set-up, dw2_gpu_api as the renderer interface, gs.c folded into render.c; every sceGs* call; owns the renderer files for its run |
| native-libs | `native-libs`, `..\worktrees\native-libs` | [native-libs.md](native-libs.md): Step 6's game side: the builders record renderer commands; no sceDma/sceVif1Pk/sceGifPk; owns those game units for its run |
| native-vu0b | `native-vu0b`, `..\worktrees\native-vu0b` | [native-vu0b.md](native-vu0b.md): Step 7.2's rest: pure VU0 entry points, INIT_REGS as a table, the VU0 interpreter deleted; owns vu.c and native_vu0.c for its run |
| native-lists | `native-lists`, `..\worktrees\native-lists` | [native-lists.md](native-lists.md): Step 6's last part: the opening's lists and the natives' jobs without packets; owns the renderer and natives for its run |
| native-map | `native-map`, `..\worktrees\native-map` | [native-map.md](native-map.md): Step 9 items 1-5 (32-bit): the PS2 address map taken apart; done, merged (items 6-7 are main's) |
| native-m64-data | `native-m64-data`, `..\worktrees\native-m64-data` | [native-m64-data.md](native-m64-data.md): 64-bit: the data units' pointer words typed, the file-backed structures behind offsets (first run merged at 77676a3d, second at 0b1a0149: vertex animations, water, cloth loader, maindata, group_info, the data units' x86-64 sizes); done, its leftovers are native-m64-types' third run |
| native-m64-types | `native-m64-types`, `..\worktrees\native-m64-types` | [native-m64-types.md](native-m64-types.md): 64-bit: one definition per object, the pointer casts in game code (runs 1-4 merged at 09ee4651, f7abc34d, 81e34a85, 9711c122); done, its leftovers are native-m64-run's |
| native-win | `native-win`, `..\worktrees\native-win` | [native-win.md](native-win.md): Step 14.4: the game as a native Windows executable per release; no ELF loader, linux_abi.c or signals.c; done, merged (a55fc1a7) |
| native-blur | `native-blur`, `..\worktrees\native-blur` | [native-blur.md](native-blur.md): the feedback blur (stage intro, opening scene 06) as the PS2 shows it; done, merged (d36f7c03) |
| native-m64-port | `native-m64-port`, `..\worktrees\native-m64-port` | [native-m64-port.md](native-m64-port.md): 64-bit: the `-m64` switch, the link's x86-64 checks, port/src for 64-bit, a digest across widths; owns port/ and the build tools for its run; done, merged (b7c663dd) |
| native-libm | `native-libm`, `..\worktrees\native-libm` | [native-libm.md](native-libm.md): the game's float maths as the port's own (newlib's), the same in the Linux and Windows programs; done, merged (8b534069) |
| native-initwords | `native-initwords`, `..\worktrees\native-initwords` | [native-initwords.md](native-initwords.md): section 1 item 1, game side: no VIF code or GIF tag written on the PC (a census tool, the init functions' and builders' packet words guarded out); done (737290f9, b602c3d6); the words still read are native-byname's |
| native-byname | `native-byname`, `..\worktrees\native-byname` | [native-byname.md](native-byname.md): section 1 item 1, port side: the natives and the renderer read their inputs by name (no VIF code or GIF tag read), the natives emit draws (no gif_scan), `native=` gone, a port-side census; done (runs 1-3 merged 22ae7f19, 3b2708a2, d484b2f0: both censuses PASS) |
| native-m64-run | `native-m64-run`, `..\worktrees\native-m64-run` | [native-m64-run.md](native-m64-run.md): 64-bit: the 64-bit program runs Free Mode, the soak and the opening (wide digest equal to the 32-bit runs), five releases, Linux and Windows; owns the 64-bit work everywhere; runs 1-2 merged cb2d72e3, 04f8f0d4; run 3 running |
| native-m64-rel | `native-m64-rel`, `..\worktrees\native-m64-rel` | [native-m64-rel.md](native-m64-rel.md): 64-bit: jp, eu, fr and de through m64_check, the five 64-bit Windows programs under wine64 (split from native-m64-run's third run) |

## Rules every lane keeps

- Daniel's decisions (NATIVE_PLAN section 16) stand: pixel-identical, no software renderer, bit-identical VU0 maths,
  the reverb kept, 64-bit with Step 9, the C++ object model left. Any other call: take the most reasonable reading,
  write it in the lane brief's log as "Decided (agent): ..." with the reason, and go on.
- Never push. Never delete the tags `clean-decomp-2026-11-29` or `pre-native-2026-11-30`. Never commit game data or
  output made from it (frames, dumps, disc bytes, extracted files).
- Game sources change only under `#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1`, and every edited unit still
  matches the PS2 in all five releases (`tools/pc_port/verify5.sh`). A release that failed before the edit may
  fail after it; show that with the same check at the parent commit.
- Main alone edits `port/src/gs.c`, `gs_gpu.h`, `render.c`, `render_pk.c`, `dmac.c`, `vu.c`, `native_*.c` and
  `port/include/dw2_render.h` (AGENTS.md). A lane that needs a change there describes it in its hand-back.
  `port/src/platform.c` and `runtime.c` are shared: keep a lane's hunks small and self-contained.
- Commit each finished change on the lane branch with its test results in the message, before any long run.
  No attribution trailers in commit messages.
- Stuck after a few attempts: write what was tried in the brief's log, move the item to the back, take the next.
- Keep the brief's "State" section current: what is done, what is next. A fresh session must be able to continue
  from it alone.

## The Linux build guest

One guest serves everyone (14 cores; the root disk is nearly full, so do not keep large copies there).

- `sh tools/pc_port/guest.sh LANE 'COMMAND'` copies the lane's checkout to `~/wt/LANE` and runs COMMAND there with
  `LANE` and `OUT=/tmp/LANE` set. Lane outputs go under `$OUT` only (`/tmp/lin`, `/tmp/ab`, `/tmp/pc-*` belong to
  main).
- Only runs whose result depends on time take the guest's lock (`flock /tmp/dw2-vm.lock COMMAND`): real-time game
  runs (soaks, the attract loop, stall hunts, speed measurements). Lockstep runs (`DW2_LOCKSTEP=1`: the same frames
  and digest at any speed), builds and `verify5.sh` run without it; a build uses `--jobs 6` at most so three can
  share the 14 cores. Hold the lock for one run at a time. (Changed 2026-12-01: locking everything made a queue an
  hour long.) (2026-12-03: runs of one program whose digests differed in short windows were the digest, not the
  game: the port's packet block, mapped where the system chose, lay over a game float in about one run in seven,
  and the digest took the number for a pointer. Since main's fix the port's blocks lie above the arena in digest
  runs; a window that comes and goes between runs of one program is a bug to report to main.)
- A build for a lane: `python3 tools/pc_port/pc_link.py --out $OUT/pc-us --evidence $OUT/link-us --region us
  --jobs 14` then `sh port/host_linux/build.sh $OUT/lin $OUT/pc-us us` (Windows host: `port/host_windows/build.sh
  $OUT/win $OUT/pc-us us`).
- A lockstep comparison: `sh tools/pc_port/tick_ab.sh TAG SECONDS "ENV"` (frames by tick and the tick digest into
  `$OUT/ab/TAG`), then `tools/pc_port/digest_compare.py` and `shot_compare.py`. The pad scripts are in
  `tools/pc_port/pads/` (`us_free.txt`: US Free Mode to a battle; `us_soak.txt`: a long battle).
- The US disc is on the guest (`~/gamefiles/us`). Other discs: copy `F:\Claude Decomps\DW2\pc-windows\gamefiles\<r>\disc.bin`
  to `$OUT/gf/<r>/disc.bin` for the run and delete the copy afterwards.
- Digests: since 2026-12-01 the tick digest hashes a pointer into the game heap as its offset, so builds whose
  port data differ in size compare. A difference that remains is a difference in the simulation.
- Before handing back, a lane stops every process it started on the guest (wait loops included: on 2026-12-02 four
  finished lane's `while ... ; do read -t ...` loops spun at 100% for seven hours).
- At most two heavy processes of a lane on the guest at a time (a build is one, a game run is one): the guest has 14
  cores for main and every lane. Its root disk is small and nearly full: delete a lane's `~/wt/<lane>-*` copies and
  bulky `/tmp/<lane>` files when done with them.
- Lockstep is repeatable since 2026-12-02 (main's commits e7af6b18 to the 64 KB heap start): two runs of one build
  give the same tick digest; frames can still differ where the game shows real time (the text crawl's help line).
- **Baselines are kept per main commit** (2026-12-02): `tools/pc_port/base_run.sh SHA`, run in a guest checkout of
  main at SHA (main keeps `..\worktrees\mainbase` for that), records the lockstep Free Mode run once in
  `~/dw2-baselines/main/<sha>/us_free/` and prints the folder; later calls reuse it. Lockstep repeats exactly, so a
  change is judged against that one run, not against the base run again (and twice) each time.
- Lockstep runs on this PC's GPU (`tools/pc_port/win_fetch.sh`, `tick_ab_win.ps1`, `ab_compare_win.ps1`) work but
  gain little (54 ticks a second against the guest's 43: the game and DMA threads are the limit, not the drawing),
  and Windows Defender blocks `dw2.exe` outside the folder Daniel excluded. Use the guest.
- The PS2 link evidence `pc_link.py --evidence` needs lives on the guest's disk as `~/regions/link-<r>`
  (`link_build.py --out ~/regions/link-<r> [--region <r>] --data`), with `/tmp/regions` a link to it. `/tmp` is a
  tmpfs and empties at every restart of the guest: after one, `ln -sfn ~/regions /tmp/regions` (2026-12-02: the
  guest has a 63 GB disk and 31 GB of memory since Daniel resized it).
- Python is on the guest only; on Windows use perl or sed.
- The session's scratchpad folder is shared by main and every lane: a lane keeps its scratch files in
  `scratchpad/<lane>/` only and never writes or deletes anything at the scratchpad's top level (main's helpers
  live there) or in another lane's folder. (On 2026-12-01 a lane's script replaced main's `g.sh` there and
  broke main's running tests.)
