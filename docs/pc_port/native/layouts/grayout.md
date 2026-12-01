# The picture that turns grey (`CGrayOut`, the opening)

Native plan Step 5.2 ("the picture that turns grey"). Unit `154_GrayOut` (`CGrayOut::CGrayOut(int, int)`,
`Init`, `Clear`, `IsGrayStart`, `GrayGetScene(short)`, `GrayOut(short)`), driven by `RunOpening`
(`135_OpeningManager`).

What the player sees: in the attract opening, at a scene's last moment the picture freezes and its colours drain
to grey over about a second (`FR(70)` frames after it is complete), then the next scene starts.

## `CGrayOut` (20 bytes on `RunOpening`'s stack)

| Offset | Field | Type | Meaning |
| --- | --- | --- | --- |
| 0x00 | `width` | int | 640 (the constructor's argument) |
| 0x04 | `height` | int | the opening's screen height (`g_nScreenHeight`); `GrayGetScene` sets 224 |
| 0x08 | `state` / `count` | int | -1: inactive (`Active()` is `state != -1`); `GrayGetScene` sets 0; `GrayOut` counts it up to `maximum`, then sets -1 |
| 0x0c | `maximum` | int | the frames of the grey (`FR(70)` after the first run) |
| 0x10 | `image` / `pixels` | u8 * | `Init`: `memalign(16, width * height * 4)` (JP: width x 896): the picture, 32-bit RGBA |

`bGrayStart` (a global) asks for it; `IsGrayStart` reads it.

## What it does (no drawing packets: transfers)

- `GrayGetScene(buffer)`: `sceGsSetDefStoreImage` / `sceGsExecStoreImage` of the frame buffer `buffer` (the
  frame just shown: `Frame348(g_gsDBuff.Display(g_nActiveBuff).frame)`, the DISPFB's FBP x 32) as PSMCT32,
  `width` x `GRAY_SCENE_H` lines, into `image`: "read the shown picture back into main memory".
  `RunOpening` then sets bit 6 (TTE, tag transfer) of the VIF1 DMA channel's CHCR again (`g_pDmaVif[0] |= 0x40`;
  `InitOpening` set it first, the store path's reset clears it) and stops sending the display list while the grey
  runs (`if(!gray.Active()) sceDmaSend(...)`).
- `GrayOut(base)`, every frame while active: for every pixel, R and B step by `GRAY_STEP` toward G (G is taken as
  the grey level); then the picture is loaded back into the frame buffer `base` in two transfers (lines 0-199 and
  200-`height`), PSMCT32: "show the picture again, a step greyer".

So the census sees this as one `xfer dir 1` (local to host) and two `xfer dir 0` per frame, from the stack
(`LoadImage` / `store` are locals).

## Step 5 / 6

`r_copy_scene_to_texture` once at the start (the shown picture), then each frame a full-screen draw of that
texture through a shader that moves R and B toward G as the loop did `count` times: the same result
pixel for pixel, because the CPU loop is a per-pixel function of the start value and the count n. The shader must
keep the loop's exact arithmetic, which does not stop at G: each frame R (and B) moves by `GRAY_STEP` (2; 3 in the
50 Hz build) toward G when it differs; a difference that is not a multiple of the step overshoots and then flips
about G every frame (R0 = G + 1, step 2: G + 1, G - 1, G + 1, ...), and the byte wraps (R = 254, G = 255: 256
is stored as 0; R = 1, G = 0: 255). Simplest exact form: iterate n times per pixel in the shader (n is at most
`maximum`), or precompute a 256 x 256 x n table.

## Checked

- Field offsets: `Init` (`*(u32 *)self * ((u32 *)self)[1] * 4`, the pointer at +16), `Clear` (+16),
  `GrayGetScene` and `GrayOut`'s own struct views (width, height, state/count, maximum, pixels).
- The arithmetic of the grey: `GrayOut`'s loop (`unsigned` R/B, stored back to bytes; G never changes; no clamp).
