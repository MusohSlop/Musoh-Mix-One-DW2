# Handoff: battles with EVERY UNIT DRAWN / NO FOG are slow and choppy (2026-12-10)

A fresh session takes this task from here. Read docs/pc_port/native/HANDOFF.md first (Daniel's standing rules, the
guest, the tests), then NATIVE_PLAN.md's Progress entries "Main, 2026-12-09" and "Main, 2026-12-10", then this file.

## The task

Daniel's word after trying 7aa738fd8's build (2026-12-10): "Framerates are still choppy and slow." He plays the
US release on Windows, 64-bit, with an RTX 4080 SUPER: `modifications.ini` all_units=1 (EVERY UNIT DRAWN), no_fog=1,
widescreen=1; `dw2.ini` resolution=5 (3200x2240), fps=60, vsync=1, aspect 16:9, window. The goal: a crowded battle
with those mods at a steady 60 pictures a second on his PC (at the least a steady 30, without the choppiness),
with the mods off still pixel-identical and digest-equal (the tests below).

## What his logs say

The timing lines (platform.c timing_line, every 10 s; the second line is render_gpu.c's share). His three battle
logs are in Downloads: `Dynasty Warriors 2\Windows\dw2.log` (7aa738fd8, GPU skinning), `Dynasty Warriors 2 - old
build 2026-12-10\Windows\dw2.log (2026-12-10)` and `... - old build 2026-12-09b\Windows\dw2.log (battle 2026-12-09)`
(older builds, CPU skinning). Figures are per picture:

| build | models | primitives | draws | pictures/s | game | waiting for its drawing | models and stage (of it: computing models; waiting for room) | recording the draws (of it: handing to the driver) | showing |
|---|---|---|---|---|---|---|---|---|---|
| CPU skinning | 138 | 389k | 8,873 | 16 | 18.0 | 32.0 | 30.7 (4.7; 3.3) | 32.6 (8.2) | 0.7 |
| CPU skinning | 226 | 513k | 12,772 | 16 | 19.4 | 32.1 | 30.7 (7.6; 5.6) | 40.8 (10.8) | 0.6 |
| CPU skinning | 852 | 1.94M | 49,088 | 5 | 36.8 | 150.3 | 147.8 (29.1; 52.3) | 158.3 (49.7) | 3.7 |
| GPU skinning | 160 | 434k | 10,069 | 21 | 14.3 | 24.6 | 23.3 (0.4; 2.9) | 22.6 (9.0) | 0.5 |
| GPU skinning | 93 | 214k | 4,905 | 42 | 11.3 | 7.3 | 6.2 (0.3; 0.0) | 10.2 (4.3) | 0.4 |

What the figures mean (platform.c, comment above timing_line):
- **the game**: the game's thread, less its vertical-blank handlers and sleeps.
- **waiting for its drawing**: r_send_settle (render.c). After each vertical blank the game waits until the render
  thread has played everything the last frame sent. The game keeps one copy of the buffers the render thread reads:
  the unit slots, the text printer's letters, the effect packets and the 2D buffers. It writes them again every frame.
- **models and stage**: the render thread's time playing a frame, i.e. dw2_times[0]: the native models and stage,
  VIF1's share and the packets' DIRECT/GIF data. Inside it, "waiting for room" is time spent waiting for room in the
  drawing thread's queue.
- **recording the draws**: the drawing thread (render_gpu.c render_cmd, g_*, into vk.c through dw2_host.h).
- **showing**: presenting the picture. The GPU itself is nowhere near the limit (under 1 ms).

### Reading the figures

1. **The game and the render thread run one after the other.** A picture costs roughly game + render thread
   (14.3 + 23.3 = 38 ms at 160 models). With vsync at 60 Hz, that rounds up to 3 refreshes (50 ms), hence about 20 a
   second. When the cost sits near a refresh boundary, the pictures alternate between 2, 3 and 4 refreshes: that
   is the choppiness Daniel sees.
2. **GPU skinning took the model computing away (7.6 ms to 0.4 ms), but the render thread still spends about 20 ms a
   picture on something else.** Find out what before changing anything: the native stage, VIF1/packet playing, the
   r_* recording calls and the queue are the candidates.
3. **The drawing thread records about 10,000 draws a picture (about 60 per model)** at 22.6 ms, 9 ms of it in the
   driver. It runs alongside the render thread. Once the two threads above stop running one after the other, it
   becomes the limit.
4. **The game thread alone is 11-19 ms with EVERY UNIT DRAWN** (more units' AI and motion). The game units are built
   at -O1 with `-fno-omit-frame-pointer -fno-optimize-sibling-calls -ftrivial-auto-var-init=zero` (pc_link.py
   PC_EXTRA and pc_syntax.py line 51). Port code is built at -O2.

## Directions, in the order I would take them

1. **Measure the render thread.** Use a real-time battle on the guest with both mods (`~/prof.sh TAG LIN both START
   SECS`; it perf-records the program, and `--sort pid` gives the per-thread split; thread names are in comm.txt).
   In the 32-bit build perf did not resolve the port's symbols on the threads other than the game's, so profile the
   64-bit Linux build (`pc_link.py --m64`, `port/host_linux/build.sh`), or add `--symfs`/check the build ID.
   The battle runs from about 90 s to 120 s after start on the guest. Guest timings use lavapipe (a software GPU),
   so drawing-thread and "showing" times there say nothing about Daniel's PC; the game and render threads' CPU work
   is comparable. Add finer timers to dw2_times if perf is not enough.
2. **Let the game run ahead of the render thread** (make game and render overlap instead of add). For example, copy
   the buffers the render thread reads (the list in r_send_settle's comment) at the vertical blank, or double-buffer
   them, so r_send_settle can return at once. The mod-off digest must stay equal: the lockstep runs
   (`DW2_LOCKSTEP=1`) can keep today's behaviour (that is what decides the digest), and the real-time path changes
   only with a mod on, or for everyone once it is proved equal.
3. **Cut the drawing thread's draws:** fewer state changes between models (sort or merge across models with the same
   texture and state), texture arrays or descriptor indexing so one draw covers many textures, or instanced draws.
   The skinned path already collects consecutive equal-state batches into one host call (render_gpu.c g_skin,
   g_skin_flush; vk.c gpu_skin_draw); "draws" counts those groups.
4. **Frame pacing:** whatever the rate, pictures should come at even intervals. If 60 cannot be held in the biggest
   crowds, consider pacing to 30 (fps=30 exists in dw2.ini) or a variable-refresh-friendly present mode, so it
   is not choppy.
5. **The game thread:** profile it in the same run. -O2 for game units is a lever, but the game units' compile
   must keep the floating-point results bit-identical (PC_FP flags), and every change there is checked by the
   digests (standing5, m64_check) before it can stay.

## What is already done (don't redo)

- 745d31a37: the battle's models and weapons are skinned on the GPU when EVERY UNIT DRAWN or NO FOG is on and fps
  is below 120 (native_model.c skin_ready/skin_send, render.c r_skin_unit/r_skin, render_gpu.c g_skin and the g_api
  wrapper that flushes waiting batches before any other host call, vk.c gpu_skin_draw, port/host_windows/skin.vert,
  dw2_host.h version 12). `DW2_SKIN=0` turns it off. Lockstep frames against the CPU path: 5 of 7 identical, the
  others a few hundred edge pixels.
- 2026-12-09: the second timing line, and models no longer vanish with the mods on (Progress, "Main, 2026-12-09").
- Downloads holds 4405247fa's build since Daniel's word (commit 7aa738fd8).

## Tests and rules for any change

- Mods off: `LIN=$OUT/lin32 BASE=$HOME/dw2-baselines/native-745d31a37 GF=/tmp/maingf sh tools/pc_port/standing5.sh
  check us "free soak"` (US records re-recorded at 745d31a37; jp/eu/fr/de records are older and will show a page
  shift: prove a shift with DW2_DIGESTDUMP dumps, every differing word off by one amount, before re-recording) and
  `GF=/tmp/maingf sh tools/pc_port/m64_check.sh us "free soak hfree"`. Growing port code moves the program's data
  by whole pages and breaks the 32-bit digest for that reason alone (2026-12-10 entry).
- Mods on: lockstep A/B with `region_run.sh` and a save folder holding `~/modsets/both/modifications.ini`
  (DW2_SAVES), frames with shot_compare.py; real-time runs with `~/shotrun.sh` (grep the log for "NOT DRAWN" and
  "more blocks": must be 0).
- Daniel's PC decides the speed: build the Windows programs on the guest, never run dw2.exe on Windows, and refresh
  Downloads only on his word (the last refresh: Progress "Main, 2026-12-10 (latest)", the copy and SHA-256 check).
- Game sources change only under `#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1`, with verify5 for each edited unit.
  Commit locally without attribution trailers; never push. Record decisions in Progress as "Decided (agent): ...".
