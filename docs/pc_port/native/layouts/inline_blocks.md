# Packets written into the frame's VIF1 packet directly: items, arrows, the far scene, fire, particles

Native plan Step 6. These builders do not hand a finished buffer to `sceVif1PkRef` (the port's 2D reader,
`port/src/render_pk.c`, sees only those): they write DIRECT blocks and their own DMA tags into the frame's packet
`gVif1Packet[*(int *)0x70003ffc]` with `sceVif1PkCnt` / `sceVif1PkAddDirectDataN` / `sceVif1PkReserve`. Units
`049_item` (`DrawItem`), `041_arrow` (`DrawArrow`), `052_farscene` (`draw_farscene`), `061_eveffect`
(`DrawFireRotateOne4`), `035_particle` (`send_myself_vu1`), and `003_system` (`main_callback`'s frame header,
[frame_display.md](frame_display.md)), `020_stage` ([stage_env.md](stage_env.md)).

## `DrawItem`: items lying on the field

Per frame: one DIRECT block (GIF tag `0x1000000000008002`, A+D) with TEST_2 = `0x5000d` (alpha GREATER 0, depth
GEQUAL) and TEXA = `0x8000008080` (TA0 0x80, AEM 1, TA1 0x80); then for each of `gItemBuf[64]` (`ItemBuf`: active
(a pointer to the item kind), holder, pos, timer, `f5e` = drawn this frame) that is active, not carried and inside
the view (`bInViewVolume`), a DIRECT block with ALPHA_2 = 136 (0x88: Cs x As, no destination: the model's own
alpha darkens it) or 68 (0x44: normal blend) while the item fades in (`timer < ITEM_FADE`, scale = timer x 128 /
ITEM_FADE), then `draw_model2(packet, pgItemModelData, kind, item, scale)` (a stage-format model, drawn by the
native stage programs). `disp_item_shadow` (legacy C166), called first, draws each item's shadow from the
`ItemShadow` packets inside `gItemBuf` (+0x70 of each 0x3e0-byte `ItemBuf`: matrix 0x00, pos 0x40 (w = scale), roty
0x50, vy 0x54, ground 0x58, timer 0x5c, active 0x60, holder 0x64): the census counts those kicks under `gItemBuf`. Intent: "item models at their places, fading in when dropped".

## `DrawArrow`: arrows in flight

Per arrow (`gArrowBuf[50]`, `Arrow` 0x40: pos at 0x10, frame, active, `pad3e` = visible) the visibility float of
its record in the arrows' VU1 data block `gArrowLW` (two frames of 0xfd0 bytes; the arrow's record is 64 bytes at
`frame * 0xfd0 + i * 64`, and its visibility is the float at +0x5c from there, i.e. in the next record's span:
the layout of the DRAW_ARROW program's input, `docs/pc_port/vu1_programs.md`) is set to 1 or 0 (inactive, older
than `FR(300)` frames, or out of view). Then one DIRECT block: CLAMP_2 = 5, ALPHA_2 = 0x48 (Cs x As + Cd:
additive), TEST_2 = `0x51ff9` (alpha GEQUAL 0xff else colour only, depth GEQUAL); then references to the arrow model
`gArrowModel` (0x85 qw) and to this frame's `gArrowLW` (0xfd qw), which the native DRAW_ARROW consumes. Intent:
"the arrow model at each visible arrow's matrix, additive where translucent".

## `draw_farscene`: the sky and the distant panorama

`Fscenes[2]` (`Scene152`, one per frame): `h0` + `sky` (`Gour152`: 3 tag words, 4 x (RGBAQ, XYZ2)), `h1` + `top[4]`
(`Sprite152`: 5 tag words (GIF tag, TEX0, ... RGBAQ at `tag[4]`), UV0, XYZ0, UV1, XYZ1), `h2` + `corner`, `h3` +
`bottom[4]`. Per frame: a reserved block with a DMA CNT (`0x10000003`), FLUSH, DIRECT 2, GIF tag (1 A+D), CLAMP_2 =
5; then, when the horizon is on screen (the camera's pitch `vertical` <= 0), DMA REF tags (`0x30000000 | qwc`,
address) to `h0` (the sky gradient: corners at the horizon line and above, colour `Sky_color`), `h3` (the bottom
strip, `bottom[]` sprites tinted `Sky_bright`, as many as fit: `h3.code[3]` = DIRECT of their size), `h2` (one
corner sprite, 1024 x 512 texels) and `h1` (the top strip). The horizontal offset is the camera's yaw (`(ry + pi) x
1024 / 2pi`, plus `FsOfsx`, wrapped at 1024): "the panorama texture scrolled with the camera's turn, the sky
gradient above it".

Patched after queued, in the same frame: the sky's corner colours are written after the REF tag to `h0` is
reserved; on the PS2 the chain is read after the frame is built, so they count.

## `DrawFireRotateOne4`: several flames per fire object

Like the other event effects ([effects_2d.md](effects_2d.md)), but its quads are added to the frame's packet by
value (`sceVif1PkAddDataN` of each `SheetPacket`'s body) after the shared register references.

## `send_myself_vu1`: particle blocks

`VuPart` (`count`, `block[]` of 56 qw each): each block added by value (`sceVif1PkAddDataN(pk, &block[i], 56)`) to
the frame's packet: the particle program's input (native, Step 3: `ParticleMpgStart`).

## Step 6

These are the builders a "replace `sceVif1PkRef`" approach does not reach: each must be rewritten to call the
renderer (items and arrows: model draws with the material above; far scene: a gradient quad and textured quads;
particles: the native program's output as draws).

## Checked

- Register values decoded with the GS manual (TEST, ALPHA, TEXA, CLAMP: all literal in the code).
- `gArrowLW`'s record arithmetic: `arrow_record(i)` = `gArrowLW + frame * 0xfd0 + (i << 6)`, visibility the 24th
  float (+0x5c).
