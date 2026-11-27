# DW2 VU microprograms (phase 0, step 4)

Status: inventory, written 2026-11-27 from the US executable `SLUS_200.79`. Read-only; nothing
was run. Reproduce with:

    python -I tools/pc_port/vu1_programs.py inputs/extracted/SLUS_200.79 --summary \
        --vcallms config/regions/us/functions.csv --out <scratch>/vu_listing.txt

`--out` writes a full disassembly (3,281 lines). Keep it outside the repository: it is derived
from game code. The disassembler decodes every instruction pair in both sections (no undecoded
opcodes). It was written for this inventory and is checked only by reading its output for
consistency (branch targets land on the assembler's own labels, register use is coherent). Treat
it as a reading aid, not a reference for bit-exact emulation.

## 1. Where the code is

* **`.vutext`** (US 0x32db70, 0x3f60 bytes) and **`.vudata`** (US 0x3c9c00, 0x1e00 bytes) are
  byte-identical in JP, US and EU (sha256 prefixes `66d70dd5…` and `7451c74d…`), even though their
  load addresses differ. They hold no absolute EE addresses, so one implementation covers all
  five regions.
* Both sections are **dvp-as output: DMA chains with VIF codes and `MPG` uploads**, not raw
  microcode. Each chain starts at a 16-byte global symbol (`Stage_base_code1`, `FixEngine`,
  `MPG_Start`, …). The assembler's local labels survive in `.symtab` as `_$NAME`, so most
  entry points have their original names. `.DVP.ovlytab` has 21 rows: ELF address of each MPG
  payload and its VU load address in bytes.
* The **MPG address field and the `MSCAL`/`vcallms` immediates are in 8-byte units**. VU1
  addresses below are byte addresses (VU1 micro memory 0x0000-0x3fff). VU data-memory operands
  (`lq 99(vi00)`) are quadword indices.
* **Chain types.** Programs uploaded once use `end` tags. Programs uploaded on every draw call
  (the C++ "engines") end with `ret`: the game's packet does a DMA `call` to them
  (`0x50000000`/`0x50000001` tag + address, `include/131_StageRender.h` `Engine()`).
  `.vudata`'s two chains use `cnt` tags and are closed by `MPG_End`/`VU0_MPG_End` (an `end` tag
  followed by `refe` padding).

## 2. Classification: VU0 or VU1

The only VU0 program is **`VU0_MPG_Start`**. `InitVU` sends it on DMA channel 0 (VIF0), and all
439 game `vcallms` target it (section 5). Everything else goes to VIF1: `InitVU` sends
`MPG_Start` on channel 1, and `stage_mpg_send`, `particle_mpg_send` and `CBaseScene::Create`
call `sceDmaGetChan(1)`. The engines are DMA-called from the VIF1 render chain. The VU0 code is
in `.vudata` next to `MPG_Start`, not in `.vutext`.

| # | Program (chain symbol) | Unit | VU addr (bytes) | Instr | Uploaded by | Called by |
|---|---|---|---|---|---|---|
| 1 | `Stage_initialize_code` | VU1 | 0x2000-0x2028 | 5 | `stage_mpg_send` (067_stage_init), once from `InitVU` | `MSCAL 0x400`: `set_stage_draw_env`, `set_world_env`, `draw_stage_transparent` (020_stage), `CEffect3D::AddChunkAlphaPacket` (091_beffect) |
| 2 | `Stage_Giftag_trans` | VU1 | 0x2040-0x20c0 | 16 | same | `MSCAL 0x408`: `set_mipmap_off`, `set_alphatest_on/on2`, `set_draw_ministage_env`, `draw_general_object_one`, `draw_stage_by_link_object(_main)`, `draw_stage_transparent` |
| 3 | `Stage_initialize_matrix` (`MulMatrix`) | VU1 | 0x20e8-0x2220 | 39 | same | subroutine (`bal vi15`) of 4-8 |
| 4 | `Stage_base_code` | VU1 | 0x1c00-0x1f10 | 98 | same | `MSCAL 0x380`: `draw_briefing_object`, `draw_briefing_stage` |
| 5 | `Stage_base_code1` (`FIRST_*`) | VU1 | 0x2240-0x2618 | 123 | same | `MSCAL 0x448` from `init_env_packet`'s packet, then `MSCNT` per chunk (`draw_one_cell`, `draw_stage_by_link_base_main`, `close_stage_base_data`) |
| 6 | `Stage_base_code2` (`SECOND_*` + clipper) | VU1 | 0x2800-0x36d8 | 475 (2 MPGs) | same | `MSCAL 0x500` from `init_env_packet`, `MSCNT` as above; clipper routines called from 5 and 6 |
| 7 | `Stage_base_code3` (`THIRD_*`) | VU1 | 0x3800-0x3af8 | 95 | same | `MSCAL 0x700` from `init_env_packet` |
| 8 | `Stage_base_code4` (`FOURTH_*`) | VU1 | 0x3b80-0x3e30 | 86 | same | `MSCAL 0x770` from `init_env_packet` |
| 9 | `ParticleMpgStart` | VU1 | 0x1800-0x1b00 | 96 | `particle_mpg_send` (035_particle), from `InitVU` | `MSCAL 0x300` built by `set_vu1_part_data`, then `MSCNT` |
| 10 | `ParticleVu1` (`PARTICLE`) | VU1 | 0x2000-0x2320 | 100 | `CBaseScene::Create` (082_BaseScene), once per scene | `MSCNT` packets from `g_MakeParticlePacketCNT` (164_effctlow) |
| 11 | `NoLightEngine` | VU1 | 0x0000-0x0220 | 68 | DMA call from `SR::RenderStage` (131_StageRender), every frame | `MSCAL 0` (set-up), then `MSCNT` per object |
| 12 | `FixEngine` | VU1 | 0x0000-0x0368 | 109 | DMA call from `SR::RenderStage`, `SR::RenderObject` | `MSCAL 0` in `CS::AddChunkFixObj` (166_CoreShader), `SR::RenderFloor`, then `MSCNT` |
| 13 | `ShadowEngine` | VU1 | 0x0000-0x0498 | 147 | DMA call from `CBaseScene::RenderShadow` | `MSCNT` from the object packets (`CBaseObj::PostsetChunk`, `CLightModelObj::InitEnvelope`, `CClothObj`) |
| 14 | `ParallelEngine` | VU1 | 0x0000-0x0588 | 177 | DMA call from `CBaseScene::RenderScene` / `CScene07::RenderScene` / `CSceneManager::RenderScene` / `CScene06::RenderScene` when the light manager type is 0 | as 13 |
| 15 | `PointEngine` | VU1 | 0x0000-0x0a20 | 324 (2 MPGs) | same callers, light manager type 1 | as 13 |
| 16 | `MPG_Start` (`main`) | VU1 | 0x0000-0x0f58 | 491 (2 MPGs) | `InitVU` (002_main), channel 1 | entries via `MSCAL`/`MSCALF` (section 3.4) |
| 17 | `VU0_MPG_Start` (`main`) | **VU0** | 0x0000-0x0d28 | 421 (2 MPGs) | `InitVU`, channel 0 | `vcallms` from game C (section 5) |

The callers come from a scan of the US `.text` for code that builds the VIF words `0x14xxxxxx`
(MSCAL), `0x15xxxxxx` (MSCALF) and `0x17000000` (MSCNT) (`lui` + `ori`), mapped to functions with
`config/regions/us/functions.csv`. None of these words is a literal in `.data`, `.rodata` or
`.sdata`. The `MSCAL` that starts `MPG_Start`'s `DRAW_POLY`/`DRAW_POLY_NW` per model is not built
in code either. It must come from the per-unit packet (`MdlUnitPk`) or the model file's own VIF
packets that `draw_model_vu1` (008_mdlview) references; the phase 0 disc inventory should confirm
this.

**VU1 memory is time-shared.** Programs 11-16 all load at 0x0000. Stage programs 1-8 sit at
0x1c00-0x3e30, and program 10 (0x2000) overlaps the stage set. In-battle drawing (the C game:
stage, units through `MPG_Start`, particles) uses the resident uploads from `InitVU`. The C++
scene renderer (`CSceneManager`/`CBaseScene` and its `SR`/`CS` helpers) re-sends its engine
before each use. For the port, this means the "hash the MPG upload and select a C++ function"
design in BUILD_PLAN 6.2 sees the engine uploads on every frame. Cache by source address first.

## 3. What each VU1 program does

Common conventions: double-buffered input at `TOP` (`xtop`). Stage programs write their GS
output at `TOP+0x106`, the others into their input area. Every program ends a batch with one
`XGKICK` (PATH1) and `[E]`, and resumes at the next instruction on `MSCNT`. Coordinates leave as
`ftoi4` (12.4 fixed point) with the 2048 offset already in the matrix. Fog is
`ACC = vf30.z + vf30.w * Q` clamped to [0,255], written into XYZF's F. Colours are `ftoi0`,
clamped at 255. "ADC cull" means the program clips each new vertex with `clipw` against `w`, and
when the last triangle's three flags are all set (`fcand vi01, 0x3ffff`) it sets bit 15 of the
vertex's XYZ word. That is the GS ADC "don't draw" bit, so whole triangles outside the guard
band are skipped but nothing is cut.

### 3.1 Stage set (programs 1-8), uploaded together by `stage_mpg_send`

1. **`Stage_initialize_code` (0x2000).** Loads constants `vf31 = qw99`, `vf30 = qw98` (fog
   scale/offset), sets `I = 255.0`, stores qw67. A one-shot register set-up that later programs
   rely on: they read `vf30`/`vf31`/`I` without reloading.
2. **`Stage_Giftag_trans` (0x2040).** Copies four quadwords from `TOP` to `TOP+0x106` and
   `XGKICK`s them. Used to send a GIF tag plus A+D register writes (TEX1, ALPHA, TEST, FRAME/ZBUF
   environment) through PATH1, so they stay ordered with the geometry. Port: treat as "forward
   these GS register writes".
3. **`MulMatrix` (0x20e8).** A subroutine. Multiplies the 4x4 at qw100-103 by the matrix at
   qw0-3 into `vf01-vf04` (local→screen), and the matrix at qw8-11 by qw0-3 into `vf13-vf16`
   (local→clip, for `clipw`). Also loads qw4-7 into `vf05-vf08` (normal→light-direction matrix),
   qw12-15 into `vf09-vf12` (light colour matrix + ambient), and `vf30.x` from qw7.
4. **`Stage_base_code` (0x1c00, `PRE_CALC_`/`START`).** `MSCAL 0x380` runs `MulMatrix` and ends,
   and the following `MSCNT`s draw. Input group: qw `TOP+1` = counts (x = sets, y = "has 3-qw
   header"), optional three-quadword GIF/A+D header, then per set a GIF tag (NLOOP in x, low 15
   bits) followed by three arrays of N quadwords: positions, normals, vertex colours. Per vertex:
   screen transform, perspective divide, fog. Lighting is `max(0, L·n)` for three directional
   lights times the light colour matrix plus ambient, times the vertex colour. **Output is
   RGBAQ + XYZF2: untextured lit Gouraud**, ADC cull, no clipping. Used only by the briefing
   stage view (`draw_briefing_*`).
5. **`Stage_base_code1` (0x2240, `FIRST_*`).** Textured, **pre-lit** (vertex colour used as is,
   normals ignored), fogged. Input as 4, but the arrays are position / normal (unused) /
   colour / UV, and bit 1 of the GIF tag's w selects triangle list or strip. Output per vertex:
   STQ (UV·Q), RGBAQ, XYZF2. **Real clipping**: if a triangle crosses the near plane or the
   guard band (`FIRST_XYZ3` flag tests), it saves its registers (`PushStackIFRegs`, 0x3570),
   calls the polygon clipper in program 6 (`SCISSOR`, 0x2c20), restores (`PopStackIFRegs`,
   0x3620), and then marks the original vertex ADC.
6. **`Stage_base_code2` (0x2800 + 0x3000, `SECOND_*` + clipper).** As 5 but **lit** (normals →
   three directional lights → colour matrix → times vertex colour, clamped). The second MPG holds
   the shared clipper. `SCISSOR`/`PUSHTRIANGLE` converts the triangle's output back to floats,
   pushes it out 1.01x from its centroid, and clips it in turn against the z-minus, x-minus,
   x-plus, y-minus and y-plus planes (`CLIP_INTER`/`INTERPOLATE` interpolate position, colour
   and STQ linearly). `DrawScissorPolygon` then emits the resulting polygon as its own GIF
   packet (tags from qw104-107, scratch qw64-66) and `XGKICK`s it at once. Port: this is
   ordinary Sutherland-Hodgman clipping; on PC, let the hardware clip and drop these paths.
7. **`Stage_base_code3` (0x3800, `THIRD_*`).** The lit, textured, fogged shader of 6 with
   **ADC cull only** (no clipper calls). A fast path for chunks known to be inside the view.
8. **`Stage_base_code4` (0x3b80, `FOURTH_*`).** The pre-lit, textured, fogged shader of 5 with
   ADC cull only.

`init_env_packet` builds the four `MSCAL`s (0x448, 0x500, 0x700, 0x770). The stage cell code
picks between them by lit/pre-lit and needs-clip/inside, and continues with `MSCNT` per cell
(`draw_one_cell`).

### 3.2 Particles

9. **`ParticleMpgStart` (0x1800, `START0`).** `MSCAL 0x300` loads the view→screen matrix (qw0-3),
   two offset vectors (qw4-7: the corner offsets), the clip matrix (qw8-11), four ST corner
   values (qw12-15) and a GIF tag (qw16), then ends. Each `MSCNT` batch takes 4 particles (start
   position, step vector, colour with a per-particle alpha step in w). For each particle it draws
   **10 screen-facing quads along the step vector**, alpha summed over 10 steps (`FORALPHA`) and
   decremented per quad. Output per quad is 9 qw: RGBAQ + 4 x (ST, XYZ2), with ADC set on a
   quad's corners when `clipw` reports it outside. One `XGKICK` per batch. These are the battle
   effects' streaks and sparks (035_particle).
10. **`ParticleVu1` (0x2000, `PARTICLE`).** Used by the C++ effects (`g_MakeParticlePacketCNT`).
    Each `MSCNT` item at `TOP` is a 4x4 local matrix (qw0-3), a GIF tag (`TOP+4`) and a
    four-corner quad (corner positions and ST at qw8-11 + 4). It multiplies by the camera matrix
    in VU qw0-3 and the projection in qw4-7, clips each corner (`clipw`, four `div`), and writes
    ST/RGBA/XYZ2 per corner. `KICK` sends the buffer. Billboards and sprites for the 3D effect
    system.

### 3.3 C++ scene engines (programs 11-15)

All five read the same fixed VU memory block, filled by the scene manager's packet before the
call:
* qw0-3: world→view matrix.
* qw4-7: projection to screen (with the 2048 offset).
* qw8-14: light block (directions, colours, ambient: 3 rows + 3 rows + ambient).
* qw15-18: object local→world matrix.
* qw19: flags (`ilw.x vi12, 19`: envelope/skinning on).

Per-object `MSCNT` items at `TOP` hold a GIF tag, a vertex count and interleaved vertex data.
Every engine clips with `clipw` (ADC cull, no polygon clipping), divides, and outputs
ST/RGBAQ/XYZF2 or XYZ2.

11. **`NoLightEngine`.** Concatenates the matrices at `MSCAL 0`. Per vertex: transform, divide,
    ST, the vertex colour converted int→float→int unchanged. **Unlit textured**: stage
    backgrounds (`SR::RenderStage`).
12. **`FixEngine`.** As 11, plus the light block applied to the vertex normal through the
    local→world rotation (`vf29` = rotated normal), `colour = vertex colour x light`, clamped at
    255, and a depth-based fog/Z term (`ftoi4.z`, `loi 5.757e-10` scale). **Statically lit
    objects** ("fix" models: stage props, floor via `SR::RenderFloor`, `CS::AddChunkFixObj`).
13. **`ShadowEngine`.** Two paths chosen per object: `START` (rigid) and `ENVELOPE_START`
    (two-matrix skinning, `1-w` blend of two bone matrices). Vertices go through the shadow
    projection in qw0-3 and the screen matrix in qw4-7. Output is position and a constant shadow
    colour: **projected planar shadows of characters** (`CBaseScene::RenderShadow`).
14. **`ParallelEngine`.** Rigid (`PARALLEL_START`) and enveloped (`PARALLEL_ENVELOPE_*`, bone
    matrices fetched from `TOP+281`) paths. **Directional lights** (`max(0, n·L)` x colour +
    ambient), times the vertex colour. Characters and objects in the C++ scenes when the light
    manager is in parallel mode.
15. **`PointEngine`.** As 14 but with **three point lights**: per vertex it computes the
    light-to-vertex vectors, normalises them with three `rsqrt`, and attenuates by distance.
    The envelope path continues into the second MPG at 0x0800. Chosen when the light manager
    type is 1.

### 3.4 `MPG_Start` (program 16): unit models, arrows and weapon trails

Resident from `InitVU`. The entry table at 0x0000 (one branch per 16 bytes) gives these MSCAL
immediates:

| MSCAL imm | VU addr | Target | Caller |
|---|---|---|---|
| 0x00 | 0x0000 | `INIT_POLY` | model packets |
| 0x02 | 0x0010 | `DRAW_POLY` | model packets |
| 0x04 | 0x0020 | `DRAW_ARROW` | `InitArrow` (041_arrow) builds `0x14000004` |
| 0x06 | 0x0030 | end (no-op) | |
| 0x08 | 0x0040 | `INIT_POLY_NW` | model packets |
| 0x0a | 0x0050 | `DRAW_POLY_NW` | model packets |
| 0x0c | 0x0060 | `INITIALIZE_EVENT` (far = 4,185,600) | `InitDrawVU1` (008_mdlview), `MSCALF 0x0c` |
| 0x0e | 0x0070 | `INITIALIZE_NEAR` (4,192,000) | `InitDrawVU1`, `MSCALF 0x0e` |
| 0x10 | 0x0080 | `INITIALIZE_NORMAL` (4,166,400) | `InitDrawVU1`, `MSCALF 0x10` |

* **`INITIALIZE`** stores the depth/fog scale chosen by the entry into qw383.w, loads the camera
  matrices from qw0-11 into registers, and ends. The three values are the near, normal and event
  camera depth ranges.
* **`INIT_POLY`** builds the per-bone matrices. `LS_LOOP` runs over the bone count (qw12.z) and
  multiplies each local matrix by the camera. It also prepares the light set and loads the
  guard-band window (`loi 2048 / 2388 / 1708`, i.e. 2048±340) and the fog constants (qw203).
* **`DRAW_POLY`** is the **skinned unit renderer**. Each vertex carries two bone indices
  (`ilwr.z/.w`) and a weight, and its position and normal are blended from the two bone
  matrices (`13(vi03)`). Then lighting (three directional lights + ambient, clamped), fog, and
  the guard-band test with ADC cull (`CLIP`/`NOT_CLIP`). Output ST/RGBAQ/XYZF2, one `XGKICK`
  per batch.
* **`INIT_POLY_NW` / `DRAW_POLY_NW`** are the same without weights (`NW` = no weight): one matrix
  per batch, for rigid models (weapons, horses' rigid parts, items). Window ±320 (`2368/1728`).
* **`DRAW_ARROW`** draws arrows: `MODEL_LOOP` draws the arrow model and `LOCUS_LOOP` a fading
  trail quad strip behind it (alpha 128), per arrow in the batch (`ARROW_LOOP`).

BUILD_PLAN 6.3's native mesh path replaces `DRAW_POLY`/`DRAW_POLY_NW` with a GLSL vertex shader.
Their inputs (bone indices, weights, positions, normals, UVs, colours) are the vertex format of
the unit model files.

## 4. `.vudata`

`.vudata` holds no data tables. It contains exactly two upload chains:
* `MPG_Start` (0x3c9c00) to `MPG_End` (0x3caba0): the VU1 unit model program (3.4).
* `VU0_MPG_Start` (0x3cac00) to `VU0_MPG_End` (0x3cb970): the VU0 maths program (section 5).

Each chain starts with a `cnt` tag carrying VIF `STCYCL 4,4`, `STMASK 0` and `STMOD 0` (a reset
of the unpack state), then the MPG data, and ends with an `end` tag and `refe` padding.
**Uploader: `InitVU`** (002_main, matched source in `src/legacy/slot-A/src/slot_A247.c`):
`sceDmaSend(ch1, MPG_Start)`, `sceDmaSend(ch0, VU0_MPG_Start)`, `sceGsSyncPath`,
`stage_mpg_send()`, `particle_mpg_send()`, `init_vu0_regs()`. The engine chains in `.vutext`
carry the same reset plus `BASE 0x14` / `OFFSET 0x1f6` (double buffer at qw20 and qw20+502).

## 5. VU0 program: `VU0_MPG_Start` and the `vcallms` entries

The game calls VU0 microcode with `vcallms imm` (the VU0 address is imm x 8). A scan of US
`.text` finds 440 VU0 micro calls: **439 `vcallms` in game C** and one `vcallmsr` (address from
CMSAR0) in the library unit `216_devvu0`. None are in game C++. The 439 all land on the branch
table at the start of `VU0_MPG_Start`:

| vcallms (VU0 addr) | Routine | Calls | Calling units (count) |
|---|---|---|---|
| 0x000 | `SIN_PROC` | 64 | 004_view 18, 059_evefunc 12, 061_eveffect 7, 081_title 7, 060_briefing 6, 035_particle 5, 029_effect 3, 063_evefcty 2, 019_stage2, 036_collisionf, 048_event, 058_mobcon 1 each |
| 0x010 | `COS_PROC` | 60 | 004_view 18, 060_briefing 8, 059_evefunc 7, 061_eveffect 7, 081_title 7, 029_effect 6, 035_particle 5, 048_event 1, 063_evefcty 1 |
| 0x020 | `SIN_COS_PROC` | 41 | 021_frame 9, 026_unitalgo 9, 017_minimap 8, 054_charsel 5, 009_gsfunc 3, 034_horse 3, 025_dispunit 2, 039_shadow 2 |
| 0x030 | `ATAN2_PROC` | 83 | 004_view 53, 009_gsfunc 6, 021_frame 4, 045_msnd 3, 022_object 2, 028_attack 2, 029_effect 2, 035_particle 2, 048_event 2, 059_evefunc 2, 016_comalgo, 023_gamepad, 026_unitalgo, 034_horse, 058_mobcon 1 each |
| 0x040 | `ROTZYX_MATRIX` | 1 | 041_arrow 1 |
| 0x050 | `ROTZYX_TRANS_MATRIX` | 16 | 059_evefunc 8, 009_gsfunc 6, 021_frame 1, 025_dispunit 1 |
| 0x060 | `ROT_MATRIX_X` | 46 | 004_view 17, 029_effect 10, 058_mobcon 5, 020_stage 2, 031_vu0lib 2, 039_shadow 2, 035_particle, 040_cobcon, 043_miyalist, 061_eveffect, 072_mainknj, 073_itemmess, 075_etcinfo, 079_crystal 1 each |
| 0x070 | `ROT_MATRIX_Y` | 79 | 004_view 19, 061_eveffect 13, 026_unitalgo 10, 029_effect 10, 058_mobcon 5, 048_event 3, 020_stage 2, 031_vu0lib 2, 039_shadow 2, 11 more units 1 each |
| 0x080 | `ROT_MATRIX_Z` | 49 | 004_view 15, 029_effect 9, 017_minimap 7, 058_mobcon 5, 061_eveffect 3, 031_vu0lib 2, 008_mdlview, 035_particle, 040_cobcon, 059_evefunc, 072_mainknj, 073_itemmess, 075_etcinfo, 079_crystal 1 each |
| vcallmsr | (CMSAR0) | 1 | 216_devvu0 [library] |

(Full lists: `--vcallms`. The total matches the coordinator's COP2 scan, form `vcallms` = 439.)

**What the routines do.** Constants live in VF21-VF31, set once by `init_vu0_regs` (031_vu0lib)
through `EE_VU0_INIT_REGS`:
* VF28: Taylor sine coefficients 1, -1/6, 1/120, -1/5040.
* VF10 (copied from VF29): cosine coefficients -1/2, 1/24, -1/720, 1/40320.
* VF31: -1.
* VF11-VF13: eight atan polynomial coefficients and pi/4.
* VF21: 2pi. VF22: pi. VF23: -pi. VF24: pi/2.

Arguments go in VF1 (and VF2), results come back in VF1 (`ee_vu0_*` macros in
`include/ee_macros.h`, transfer register t1).

* **`SIN_PROC` / `COS_PROC` / `SIN_COS_PROC`.** Range-reduce the angle in vf1.x into [-pi, pi]
  by repeated ±2pi, using `clipw` against the VF21-VF24 constants as a cheap compare (`fcand
  vi01, 1|2` tests the ±x flags), then fold into [-pi/2, pi/2]. A 7th-order odd polynomial gives
  sine and an 8th-order even polynomial gives cosine. `SIN_COS_PROC` returns sin in vf1.x and cos
  in vf2.x. Port: these are not libm-exact. To keep AI and motion bit-identical, re-implement
  this exact polynomial and reduction in C (BUILD_PLAN 5.4/11).
* **`ATAN2_PROC`.** atan2(y, x) of vf1.x/vf2.x. Sign tests use the MAC flags (`fmand`) to choose
  the octant, then a `div` and the 8-term polynomial in VF11-VF13 plus a pi/4 offset. Result in
  vf1.x. The single most used entry (83 sites, 53 in 004_view for camera angles).
* **`ROT_MATRIX_X/Y/Z`.** sin/cos of the angle (one `_SIN_COS_PROC`), then build a 4x4 rotation
  about one axis, multiplied into the matrix held in VF16-VF19 (so successive calls compose).
* **`ROTZYX_MATRIX`.** Three sin/cos evaluations of the angle vector in vf1 (x, y, z) build the
  full Z·Y·X rotation into VF16-VF19, with the translation row cleared.
* **`ROTZYX_TRANS_MATRIX`.** As `ROTZYX_MATRIX`, but saves vf2 to VU0 data qw0 first and puts it
  back as the translation row (vf19.xyz).

The remaining 0x0800-0x0d28 is `CALC_ATAN2`, `END_OF_ATAN2` and the matrix code above. There is
no other VU0 microcode in the executable. The library's `vcallmsr` (216_devvu0) runs whatever
address CMSAR0 holds. It belongs to the SDK's `devvu0` support and is not reached from game code
through any of the entries above.

## 6. Consequences for the port

* **One C++ (or C) function per entry, 17 programs.** VU1: the stage set has 4 shaders (lit
  untextured, pre-lit textured, lit textured, each with or without clipping) plus the register
  forwarder and the matrix set-up. Then 2 particle programs, 5 scene engines, and the model
  program with 9 entries. VU0: 9 maths routines. Key them by (program, entry address) and select
  them from the MSCAL/MSCNT state, as BUILD_PLAN 6.2 proposes.
* **What can be dropped on PC:** the polygon clipper (program 6's second MPG), ADC culling
  (replace with hardware clipping), the guard-band constants, and `ftoi4` fixed-point output.
  These are PS2 rasteriser workarounds. Exact pictures need only the transform, lighting and fog
  formulas.
* **What must stay exact:** the VU0 maths routines. They feed gameplay (unit movement, AI angles,
  camera) and replay comparison, so implement the same polynomials, not libm. The VU1 maths
  affects only pixels.
* **Open items for later phase 0 steps:** where the model `MSCAL 0x00/0x02/0x08/0x0a` words come
  from (model file packets, disc inventory), and the exact VU data layout of each `MSCNT` item.
  Both are visible in the matched packet-building code (`draw_model_vu1`, `init_env_packet`,
  `set_vu1_part_data`, `g_MakeParticlePacketCNT`) and can be documented when the renderer is
  written.
