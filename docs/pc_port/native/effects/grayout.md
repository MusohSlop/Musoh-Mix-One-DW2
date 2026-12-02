# The picture that turns grey (`154_GrayOut`)

Native plan Step 5.2, fourth row. Unit `154_GrayOut` (`CGrayOut::CGrayOut`, `Init`, `Clear`, `IsGrayStart`,
`GrayGetScene`, `GrayOut`), driven by `RunOpening`; started by opening scene 07 (`CScene07::Update`, `bGrayStart =
1` at `SC07_GRAY_TICK` in cut 4). Structure and arithmetic: [../layouts/grayout.md](../layouts/grayout.md).

## What the player sees

At the end of opening scene 07 (the eighth scene counting scene 00) the picture stops: the officers and soldiers
are hidden, the last picture stays, and its colours drain to grey over 70 frames (58 at 50 Hz), the kept flash
picture of [effect2d.md](effect2d.md) still laid over it; then scene 08 starts.

## What the code does

- `RunOpening`, each step after the vertical blank: `if (gray.IsGrayStart()) gray.GrayGetScene(Frame348(
  g_gsDBuff.Display(g_nActiveBuff).frame))`: **StoreImage** (`sceGsSetDefStoreImage` / `sceGsExecStoreImage`, a
  local-to-host transfer) of the buffer the display shows, PSMCT32, 640 x 224 (Europe: the constructor's 256),
  into `image` (main memory, `memalign(16, 640 x h x 4)`). Then `g_pDmaVif[0] |= 0x40` (the VIF1 channel's tag
  transfer bit, which the store path's reset cleared).
- While `gray.Active()`: the display list is not sent (`if (!gray.Active()) sceDmaSend(...)`): the scene updates
  but draws nothing; `GrayOut(buffer shown)` every step: for each pixel R and B step by `GRAY_STEP` (2; 3 when
  `DW2_PAL`) toward G, as unsigned bytes with no clamp, then **two image loads** (lines 0-199 and 200-223) of the
  whole picture back into the buffer the display shows. After `maximum` steps (70 the first time, then `FR(70)`)
  `state` goes back to -1 and the display list is sent again.

The exact per-pixel result after n steps is a function of (R0, G, n) (and B the same): R moves by the step toward
G while it differs; a difference that is not a multiple of the step overshoots and then flips about G every step;
a step past 0 or 255 wraps the byte (R 254, G 255, step 2: 256 is stored as 0, which then climbs by 2 a step and wraps
again, never reaching 255; R 1, G 0: -1 is stored as 255).

GS features relied on: StoreImage of a frame buffer (GS memory to main memory, the only one in the game), image
loads into the displayed buffer, the displayed buffer kept on screen while no frame is drawn.

## How the port does it today

The game's own path runs (`port/src/gslib.c` `sceGsExecStoreImage` -> `gs.c` `dw2_gs_store_image`: drains the
queue, asks the GS thread to read the GPU's targets back into GS memory (`view_req`), copies the pixels out), and
the port adds a shortcut on top (`gs.c` `gray_take`, `gs_gpu.h` `g_gray`):

- At the StoreImage of a whole 640-wide PSMCT32 buffer while the opening runs, `g_gray(0, ...)` copies the
  target's picture into a host texture of 1024 x 256 at the internal resolution (`texture_copy`).
- `gpu_xfer`: each following host-to-GS load of the picture's first piece (`dy == 0`, width 640, PSMCT32) draws that
  texture over the buffer with the shader flag `DW2_GPU_GRAY` and `aref` = 2 x the number of steps so far, shows
  the frame at once, and drops the load (`g_xfer_drop`: GS memory is not written); the second piece is dropped too.
- The shader (`port/host_windows/gs.frag`): `t.r < t.g ? min(t.r + d, t.g) : max(t.r - d, t.g)`, the same for B.

So the port's grey **differs from the game's** in three ways: it stops at G (the game's overshoot and the flip of
odd differences do not happen), it never wraps (the game's R = 254, G = 255 pixel goes black for a step and climbs
back; the port's goes to 255), and the step is 2 in every region (the PAL opening's `GRAY_STEP` is 3). At x1 the
game's own loads, had they reached the target, would have shown the game's arithmetic; the shortcut trades that
for the internal resolution.

## Seen running

The whole US attract opening: one StoreImage in the run (`fx5`), at vertical blank 4,036, of buffer 0x8c0, 640 x 224,
PSMCT32, while the opening ran: the grey-out's start. The port's log line "the picture to turn grey is not the
renderer's" did not appear, so the shortcut took it. The grey steps' loads are not in the census: the shortcut
returns before the hook (`g_xfer_drop`). The arithmetic differences above are read off the code (gs.frag against
`GrayOut`), not seen in pictures.

## Replacement with the renderer

1. `GrayGetScene` under the PC switch: `r_copy_scene_to_texture(gray)` of the shown picture (the renderer's last
   finished frame), no StoreImage, no `image` buffer needed (keep `Init`'s allocation for the heap's layout, or
   drop it: nothing else reads it).
2. `GrayOut` under the PC switch: a full-screen draw of `gray` into the frame with a fragment shader computing the
   game's loop exactly: for each of R and B, n iterations of `if (c != g) c = (c < g ? c + s : c - s) & 255` (n at
   most 70; or a 256 x 256 table per step count), s = `GRAY_STEP` of the build. Then present. The CPU loop and the
   two loads go.
3. The display list is still not sent while it runs (no change), and `RunOpening`'s CHCR write goes (no DMA).

Pixel identity: with the exact loop, the native picture at x1 equals what the game's own loads would show (the
PS2's), and differs from today's port in the pixels where the shortcut clamps. **Decided (agent):** recommend the
game's loop, because the game's code defines these pixels and the shortcut's clamp was an approximation; main
should confirm before the A/B, since the A/B against today's port will show those pixels as differences (also
the PAL step).

Work: small. One copy, one shader mode (a loop with a uniform n and s), two game functions under the PC switch.

Needs in the renderer interface: `r_copy_scene_to_texture` of the last finished picture, and a material mode
for the grey loop (an `r_post`-style full-screen pass with a small shader, or a material flag as `DW2_GPU_GRAY` is
today).
