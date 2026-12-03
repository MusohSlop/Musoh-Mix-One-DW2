# Lane native-map: Step 9's first part (the PS2 address map taken apart, 32-bit)

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 1, 13 (Step 9) and 15 and its Progress
status block, AGENTS.md's last section, docs/pc_port/native/memory/ (README.md and every list: the to-do list of
this lane, written by native-memory), docs/pc_port/native/lanes/native-memory.md, `port/src/ps2mem.c`,
`port/include/ps2mem.h`, `port/host_linux/host.ld`, the Windows host's address reservation.

## Where things stand (main 462afce0)

Steps 6 (all but native-lists' last part), 7 and 8 are done: no game unit drives the GS, DMA, VIF or VU, and the
display and timers are named. ps2mem.c still maps the 32 MB window at 0x00100000 and its two uncached mirrors, the
register pages (timers, DMA, INTC, VU, GS: the GS page already unmapped by native-gpu) and the scratchpad; the
game's data is linked at 0x00200000 and code at 0x13000000; the heap is the PS2's 27 MB inside the window; the game
thread's stack is inside it. The frame parity word is `DW2_FRAME_PARITY` in the game's files already (native-vu1).
Regenerate the lists first (`tools/pc_port/memory_report.py`, read-only): many rows closed with Step 6.

## Goal (NATIVE_PLAN Step 9 items 1-6, 32-bit; the 64-bit build is a later lane)

1. The hardware register pages: no reader left (grep, the regenerated registers.md); unmap them; the survey runs.
2. The scratchpad: what remains gets a named variable under the PC guard; unmap the page.
3. The uncached mirrors: the identity on the PC; remove the mirror mappings; delete the 93 cache calls
   (FlushCache / SyncDCache / InvalidDCache, empty on the PC) under the PC guard.
4. Uninitialised reads: game units compiled with `-ftrivial-auto-var-init=zero`, then the game thread on a normal
   host stack and `-Wl,--wrap=main` dropped; the tick digest says whether zero and the old stale values behave the
   same (any place that differs is a real bug: guard it in source and log it).
5. The heap: an arena from the host at any address, the release's PS2 heap size at first (`heap_check` and
   out-of-memory behaviour comparable).
6. Address independence: no fixed link addresses in `pc_link.py`'s script; the proof link with the data moved by
   0x10000000 (survey + digest); `data_false_pointers.py` reports none; search for pointers used as numbers; then
   address randomisation on. Then delete `ps2mem.c`, `ps2mem.h`, `host_linux/host.ld`, the Windows host's address
   reservation and `DW2_WATCHPAGE` (Step 9 item 7), when native-lists has handed back (its packets may still hold
   addresses: coordinate through main).
7. Exit test (Step 9's): the process map shows no mapping at a fixed PS2 address and the game runs with address
   randomisation on, Free Mode and soak, all five releases; the tick digest identical to main's baselines of 68b20760
   (`~/dw2-baselines/main/68b20760/{us_free,us_soak,opening}`), or differing only by proved pointer moves (dumps of
   one tick: every differing word by the same amount, per object) while the data still moves; once the data no
   longer lies at fixed addresses, judge by frames (30/30, 55/55) and record new baselines with main; a 30-minute
   attract loop ends with the heap where it started; every edited unit matching the PS2 in five releases.

Work in steps that each keep the pictures identical, one item per commit; record the order. Pointer shifts in the
digest are expected here: prove each one, never wave it through.

## Files

For this lane's run, **native-map owns** `port/src/ps2mem.c`, `port/include/ps2mem.h`, `port/host_linux/host.ld`,
the hosts' build scripts and address reservation and the image loader's address handling
(`port/host_windows/host_main.c`, `linux_abi.c` where they map memory), `tools/pc_port/data_false_pointers.py`,
`memory_report.py` and docs/pc_port/native/memory/, and the game units of its items (cache calls, mirrors,
scratchpad, register reads). Shared: `pc_link.py` (with native-lists: small hunks), `platform.c`, `runtime.c`,
`services.c`. Must not edit the renderer and natives (`render*.c`, `display.c`, `draw2d.c`, `native_*.c`) or the
opening's C++ units (lane native-lists); where a unit has both, edit only your lines.

## Hand-back

Commits on `native-map` (merge main before the final A/B), this file's State updated, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message to main: what is unmapped and deleted, the exit test item by
item, what is left for the 64-bit lane.

## State

- 2026-12-02: lane opened by main (branch `native-map` from 462afce0, worktree `..\worktrees\native-map`).
- Handed back 2026-12-03 (main merged at af213b52). Done: 9.1 (no register page), 9.2 (no scratchpad;
  `port/src/named_memory.c`), 9.3 (no mirror; no cache call in any object of the link; platform.c's FlushCache
  gone), 9.4 (game units zero-initialised; CollisionDetectUnitLine's stale `up` guarded: see the Log; the stack
  stays in PS2 RAM), 9.5 (the heap is `heap_arena`, in the window by default), the Windows loader for a PIE image,
  `pc_link.py --pie` (off), dump_compare.py, data_false_pointers.py (0 numbers), the address lists regenerated.
- Left, all waiting for the renderer to name what it draws by whole addresses (render.c `r_list_entries` and
  `list_sent` `& 0x0fffffff`; draw2d.c `d2_name` `& 0x01ffffff` and bit 31 as the scratchpad; main's files): the
  game thread on the host's stack (delete runtime.c's __wrap_main and `--wrap=main`), HEAP_ANYWHERE 1 and
  dw2_big_alloc without its hint, the frame's packet buffers off 0x100000 (code in the Log), the VU sections and
  `dw2_abs_*` aliases off the window (pc_link VU_RELOCATE, cdvd.c), `--pie` by default and address randomisation
  (then the data-moved proof and a DW2_DIGESTREL comparison), then 9.7's deletions. Main's soak baseline needs
  re-recording after the merge (the 9.4 guard changes the soak from tick 32436).
- The 64-bit lane: everything in port.md's "64" rows and the memory lists' 64-bit lists is untouched; this lane
  added `(u_int)dw2_enemy_check` in 016_comalgo's data (a 32-bit pointer word: data64.md's kind) and the ELF32
  loader paths in host_main.c.

## Log

- Lists regenerated (guest, 2026-12-02): registers.md 108 sites, 8 open (6 GS defines of PS2 branches and unused
  SDK headers, 2 the mappings); scratchpad.md 48 / 5 (check_hit_part's matched copy, overridden; render.c's SPR
  bit); mirrors.md 12 / 0; cache.md 114 / 74. Not committed as regenerated: the audit scans the guest copy, which
  links `artifacts/` from mainscratch; regenerate at hand-back.
- Order of work: 9.1 registers, 9.2+9.3 scratchpad and mirrors unmapped, 9.3 cache calls, 9.4 zero-init and host
  stack, 9.5 heap arena, 9.6 (packet buffers named, ...).
- 9.2: the audit missed a data word: `enemy_for_check_org` (016_comalgo `_data.c`) is 0x70000000 on the PS2
  (move_comalgo's snapshots). Unmapped, US Free Mode faulted at the first battle tick. Now `dw2_enemy_check`
  (port/src/named_memory.c). A pattern audit cannot see such words; the survey after each unmapping is the test.
- 9.3: `nm -u` on every object of the link is the check for cache calls: the audit marked calls inside PC branches
  as done (StartOpening.c, movie_endingfunc.c, slot_D296, advance_compare, slot_A135/A92/C311/F142).
- Decided (agent): the cache calls of the opening's C++ units (082_BaseScene, 101_Scene00, 135_OpeningManager,
  168_SceneManager, 182_TextureManager) stay until lane native-lists hands back: they are its files and the calls
  are empty functions; editing them now would only make merge conflicts.
- Decided (agent): the scratchpad and mirror unmappings went into one commit (two-line host changes, one survey).
- 9.4: zero-init alone and zero-init with the host stack each gave every tick equal to main's baseline (US Free
  Mode, 13k ticks): no uninitialised read changes the game, so no source guard was needed.
- Decided (agent): the tick digest hashes a pointer into the moved memory (the heap arena, the packet buffers) as
  the address it had in the window build (`dw2_canon_word`, ps2mem.c; `fnv_canon`, platform.c). A build whose
  memory lies elsewhere then hashes exactly as main's baselines do, tick for tick, instead of being judged by one
  tick's dump. (The 2026-12-01 problem, numbers in the heap's range taken for pointers, came from the window's low
  range; the arena lies high, where no game number falls.)
- Decided (agent): the heap arena is the release's PS2 heap size, 64 KB aligned (as the window heap was, so
  memalign's padding and every block's offset stay as they were). It is 0.5 MB larger than the window's heap was.
- 9.5 finding: the canonical digest cannot tell a pointer from a number that falls into the arena's range. Seen:
  0x90009109 and 0xa5000300 in the units' and groups' state; and a 32-bit process's own mappings lie at
  0xc0000000-0xf7ffffff, where the game's negative floats are (-113.5 is 0xc2e30000). So the digest is exact only
  while the heap lies where it did; for a heap elsewhere the proof is dumps of single ticks
  (`tools/pc_port/dump_compare.py`, every differing word a heap pointer at the same offset) plus frames. With the
  arena at 0xa4000000: dumps at ticks 2600, 5040, 12710 pass (596-937 words each, all heap pointers at equal
  offsets), 30/30 frames identical; the canonical digest differs only at ticks 11732-11738 and 12708-12940, each
  traced to such a number (0xa5000300 at group_info+0x1a70 at 12710).
- 9.5/9.6 blocker (lane native-lists' files): the renderer names and finds what it draws by PS2-masked addresses.
  render.c `list_sent` (`tag &= 0x0fffffff`), `r_list_tag` (`t[1] & 0x01ffffff`, bit 31 as the scratchpad),
  `list_events` (`e->a & 0x01ffffff` twice), draw2d.c `d2_name` (`a & 0x01ffffff`, bit 31 as the scratchpad).
  Observed: the frame's packet buffers moved out of 0x100000 (named, mmap'd): "lists: a packet sent without its
  list, not drawn", no frame at all; the data linked 0x10000000 higher: frame 5400 of Free Mode differs (12.7 %);
  a heap above 0x80000000 gives every heap object the name 0x7000xxxx (the interpolation pairs runs by name).
  Until those lines use whole addresses the heap stays in the window by default (`HEAP_ANYWHERE 0`, ps2mem.c),
  the packet buffers at 0x100000 and the data at 0x00200000.
- Decided (agent): the heap code is the arena's now (heap_arena), placed in the window by default and anywhere with
  DW2_HEAPAT (tests) or HEAP_ANYWHERE; flipping it is one line once render.c and draw2d.c use whole addresses.
- Search for pointers used as numbers (game sources the PC build compiles): signed casts of pointers compared with
  0 are FAKEMATCH dead stores (`(int)it > 0` in 141_ClothObj, `& 2` of a bool) or identical arms (set_leader_name);
  `(int)p < (int)end` loops compare within one object (no object straddles 0x80000000); no pointer is hashed,
  divided or taken modulo. The PS2-masked addresses are all in the port's renderer (above). data_false_pointers.py:
  0 words are numbers (it now reads the PS2 text of a PC guard in a data unit).
- 9.4, the soak: with every local zeroed the US soak differed from main's baseline from tick 32436 (one unit found
  an enemy in reach: range 173196 instead of 1e6). Bisected on the pre-9.4 tree, zero-init given to unit groups
  (each run past tick 32436 in 900 s): 026_unitalgo+036_collisionf differ, 016_comalgo+legacy slot-B+021_frame do
  not; 036_collisionf differs, 026_unitalgo not; CollisionDetectUnitLine.c alone differs. Its `up` has x and y set
  only; the outer product multiplies direction.y (exactly 0) by up.z. On the EE that is 0 whatever the stack held;
  on the PC a stale NaN or infinity pattern (an int -1) made normalUL a NaN. A copy of the function with a logging
  block diverged already at tick 4646: its result depends on the stack's leftovers.
- Decided (agent): CollisionDetectUnitLine sets up.z = up.w = 0 under the PC guard (what the EE computes with), and
  the game units keep -ftrivial-auto-var-init=zero. The soak therefore differs from main's soak baselines from tick
  32436: a correction toward the PS2, not a pointer move; main's soak baseline needs re-recording after the merge.
  Reason: NATIVE_PLAN 13 item 4 says a place where zero and the stale value differ is a real bug to guard in source;
  the stale value was a host-stack accident the PS2 cannot produce.
- Main merged (af213b52): three conflicts were cache calls inside PC branches native-lists rewrote; main's lines
  without FlushCache. The opening's C++ units' cache calls deleted afterwards (their owner has handed back).
- The packet-buffer move, ready for when the renderer uses whole addresses: set_main_callback's PC branch calls
  `dw2_packet_buffer(0x100000)` etc. (named_memory.c: a 1 MB `dw2_big_alloc` block with the PS2 offsets), and
  dw2_canon_word maps that block to 0x100000. Tried on this branch: "a packet sent without its list" (render.c
  masks the sent address to 28 bits), so taken out again.
- The 9.4 guard confirmed: e33f1882's own Free Mode runs of EU, FR and DE (recorded for this lane's comparison)
  trap floats at two sites, both in dw2m_OuterProduct (vu0lib.c:106-107, x and y of the cross product): the NaN
  that CollisionDetectUnitLine's stale up.z fed in. This branch's runs of the same releases have no float trap.
- Final A/B after the merge (guest, lockstep, against main's e33f1882 baselines): US Free Mode every tick equal,
  30/30 frames; the soak equal to tick 32435, then the 9.4 guard (from 32436), 30/30 frames, no fault to 49327
  ticks; JP, EU, FR, DE Free Mode (`standing5.sh check` against e33f1882 builds recorded by this lane): digest the
  same, 30/30 frames each, no float trap (the base has two in EU/FR/DE); the attract loop (30 minutes real time,
  under the lock, movies on): no fault, the opening returned five times "with everything it allocated freed", no
  "still allocated", no out-of-memory. Open: the opening's lockstep frames, 25 of 55 identical (digest equal; main's
  own e33f1882 build gives 55 of 55 in the same run conditions). Not the zero-init (off everywhere: still 25), not
  dw2_big_alloc's hint (restored: still 25). Being bisected over the lane's commits.
- The opening (2026-12-03): after the merge its lockstep frames were 25 of 55 identical against main's e33f1882
  baseline (digest equal), while main's own build gave 55/55 in the same conditions. Bisected over the lane's
  commits (opening runs alone, against 68b20760's baseline): 9.1-9.3 55/55; 9.4 25/55; not the zero-init (off
  everywhere: 25), not dw2_big_alloc's hint (restored: 25). The host stack: draw2d.c's d2_name names a recording by
  its object's address, bit 31 taken for the scratchpad; the opening builds some packets in locals, which on a
  stack near 0xff000000 all got scratchpad names. Decided (agent): the game's stack stays in PS2 RAM
  (`__wrap_main`, `--wrap=main`) until the renderer names by whole addresses; the zero-init stays (it is what
  removed the stale values' effect). With it: the opening 55/55, digest equal.
