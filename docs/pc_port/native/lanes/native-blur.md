# Lane native-blur: the feedback blur (stage intro, opening scene 06)

Read first: docs/pc_port/native/lanes/README.md, docs/pc_port/native/HANDOFF.md ("The task" and "Tools"),
NATIVE_PLAN.md's Progress (Daniel's decision on the feedback blur, 2026-12-02, at its top) and section 15,
docs/pc_port/native/effects/feedback_blur.md (all of it: what the PS2 does, the registers, what was seen running,
the replacement proposed), effects/README.md, `port/src/display.c` (`r_display`: the feedback's write-back is kept
by name there, not drawn), `port/src/render_gpu.c` (the drawing thread, the frames shown, target copies),
`port/src/render.c`, `port/include/dw2_render.h`, `port/include/dw2_host.h`.

## Where things stand (main, 2026-12-03)

Steps 1-9 (Linux) and 10.1-10.3 are done. The game's display set-up is named renderer state (`r_display`,
display.c); the feedback's register writes reach it as `r_display_put` / `r_display_word` and are kept, not drawn:
the port has never shown the blur. **Daniel decided (2026-12-02): add it as the PS2 shows it, as its own change,
compared by eye.** Until now the native work kept it absent so that pictures stayed identical.

## Goal

1. Show the blur as the PS2 does: shown(t) = a x shown(t - k) + (1 - a) x drawn(t), a = ALP / 255 (232 in the stage
   intro, 190 in opening scene 06), k = 2 ticks in the stage intro (a history per field parity), 1 in the opening;
   the warm-up frames (write-back on, EN1 off) fill the history with the plain picture; EN1 off and write-back off:
   the frame as it is, the histories left alone. Read the game's own state for it (what `r_display` keeps of PMODE
   EN1/ALP, DISPFB1, EXTBUF/EXTWRITE, or a renderer call the game's `SetFeedBack` / `StopFeedBack` /
   `g_FeedBackPCRTC` make under the PC guard instead of writing registers: decide which is cleaner, and log it).
2. Do it with the renderer's own means, in `render_gpu.c` / `display.c` / `render.c`: a history target per field
   parity (and one for the opening) at the internal resolution, a copy of the shown frame into it, and a fixed-alpha
   blend of the history over the new frame before the frame is shown, so no change to the Vulkan host is needed
   (`port/host_windows/vk.c` and `render.frag` belong to lane native-win now; if a host change is unavoidable,
   describe it in the hand-back). The merge's rounding: the GS manual does not give it; choose the nearest the
   renderer's blend offers and log it.
3. `MOD_INTRO_BLUR_FIX` (the PC option "No Stage Intro Blur", cheat 11) keeps skipping the stage intro's
   `SetFeedBack(1, 232)`: with it set, the stage intro shows no trail, as before.
4. Test: (a) everywhere but the two places, pictures unchanged: lockstep Free Mode against main's baselines
   (`~/dw2-baselines/main/620c06595/us_free`, frames compared by shot_compare.py; the Free Mode script passes the
   stage intro: take frames there and expect them to differ only there), the opening (`opening`: only scene 06's
   frames may differ), the soak; the tick digest every tick equal (the blur is display only); (b) the blur itself by
   eye: frames of the stage intro and of scene 06 (DW2_TICKSHOTS at their ticks; convert to PNG on the guest and look
   at them) show the trails, the title drifting in with fading ghosts; compare with what feedback_blur.md says the
   PS2 shows; (c) with `MOD_INTRO_BLUR_FIX` on, the stage intro's frames equal the baseline's; (d) verify5 for every
   edited game unit; (e) the other four releases' stage intro (their discs: `/tmp/maingf/<r>/disc.bin` on the guest;
   pads/<r>_free.txt) show it too, and their pictures elsewhere are unchanged against builds of the branch point.
   Save the frames you judged by eye as PNG in your scratch folder (never in the repository) and name them in the
   hand-back so Daniel can look.

## Files

**native-blur owns** `port/src/display.c`, `port/src/render_gpu.c`, `port/src/render.c`, `port/include/dw2_render.h`
(small separate hunks if lane native-win needs `dw2_host.h`), docs/pc_port/native/effects/feedback_blur.md, and the
game units of the feedback (`003_system`'s InitFeedBack/SetFeedBack/StopFeedBack, `077_stgtitle` STGTL_Main if
needed, `164_effctlow` g_InitPCRTC/g_FeedBackPCRTC, legacy `slot_F216` g_SetBlurPCRTC, `120_Scene06` /
legacy `slot_A46` if needed). Must not edit: `port/host_windows/` (native-win's), `pc_link.py`, other game units.

## Hand-back

Commits on `native-blur` (merge main before the final tests), this file's State, a Progress entry in NATIVE_PLAN.md
on the branch (with the PNG paths for Daniel), and a final message: what was done, the tests with numbers, every
"Decided (agent)".

## State

- 2026-12-03: lane opened by main (branch `native-blur`, worktree `..\worktrees\native-blur`).
- 2026-12-03: **done.** The blur is drawn (commit 0191b8d2; notes 38989498; main merged): `display.c`
  `feedback_send` sends the feedback's state in order at each double-buffer turn (`render.c` `r_display_feedback`,
  `RC_FEEDBACK`); `render_gpu.c` `g_feedback` keeps a history per block written back and shows
  frame - [frame x F/128] + [history x F/128] in target 12. No game unit changed (no verify5 needed). Tests in the
  Progress entry of NATIVE_PLAN.md (native-blur, 2026-12-03). Nothing left for this lane; for lane native-win: the
  Windows host builds with it (no host change needed; the blur uses `texture_copy`, `target`, `draw`).
- Test method notes for whoever reruns them: run each lockstep run with `DW2_SAVES` at an empty folder of its own;
  a guest under load 40-60 gives 330 s runs of 7,700-12,500 ticks (all of us_free's 30 frames still come).
  Digest A/B of two builds: the soak's digest differs between two builds over stretches that come back equal
  (main's own baseline against a rebuild of the same code: ticks 5626-12904 and windows of 4-14 ticks from 11246).
  The dump of tick 8000 (DW2_DIGESTDUMP) shows why: 533 words, every one a pointer into one memory-mapped port
  buffer (probably the stage clipper's link list) that lies 0x42000 elsewhere when the renderer's maps differ; the
  digest does not take that buffer to a canonical word. Recorded for main in the Progress entry.

## Log

- 2026-12-03, Decided (agent): **the game's own state, no game unit changed.** `SetFeedBack`, `StopFeedBack` and
  `g_FeedBackPCRTC` already report screen 0 and the write-back by name (`r_display_word`) under their PC guards,
  and EN1/ALP come with every display record `r_dbuff_swap` puts; a renderer call made by those functions instead
  would say the same thing again and need verify5 on three units for nothing. The renderer reads `r_display_state`.
- Decided (agent): **the feedback's state goes to the drawing in order**, as a piece of its own sent at the double
  buffer's turn just before the drawing set-up (`r_display_feedback`, `RC_FEEDBACK`), only when it changed and never
  before the first feedback. `r_display_state` itself is written by the game thread ahead of the drawing still
  queued, so reading it at the frame's end could mix the wrong frame (the first and last frames of the intro).
- Decided (agent): **histories kept by the block the write-back names**, not by field parity or by place: the
  PS2's model (screen 0 reads a buffer, the write-back writes one), which gives k = 2 for the stage intro (four
  buffers, a pair per field) and k = 1 for the opening (one buffer) without telling them apart.
- Decided (agent): **the mix goes into a target of its own (12)**, shown and shot instead of the frame buffer; the
  game's frame buffer stays as drawn, as on the PS2 (scene 06's own zoom blur reads its targets).
- Decided (agent): **the weight** F = round(ALP x 128 / 255) (116 for 232, 95 for 190): the nearest the renderer's
  arithmetic in 128ths offers. (First with the host's fixed blend, rounded to the nearest: replaced, below.)
- Decided (agent): **no pictures between two ticks while the feedback runs** (120 pictures a second): the PS2 mixes
  once a field; in-between pictures without the mix would flicker against the mixed ones.
- Decided (agent), after the first test: **the mix truncates its products** (frame - [frame x F / 128] + [history x
  F / 128], three draws: the frame, then the two products by the texture function's modulate, which truncates,
  taken off and added exactly) instead of the host's one-pass fixed blend, which rounds to the nearest: with that a
  trail over black stuck at up to 5 / 255 (round(0.906 x 5) = 5) and the frame after the intro's fade-out showed a
  faint grey ghost of its streaks over every pixel (Free Mode tick 2550: 100 % of pixels off by up to 5). Truncation
  is the GS's own rule for its arithmetic; a still picture stays exact, the ghost goes (2550: 2 pixels off by 1).
- Decided (agent): **the histories are given back when the mix and the write-back are both off** (the game always
  fills them again in warm-up frames before it reads them), and the wide picture's side columns are mixed too.
