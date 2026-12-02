# Step 9 preparation: the PS2 address map and 64-bit (index)

Lane native-memory (brief: [../lanes/native-memory.md](../lanes/native-memory.md)), 2026-12-02. Native plan
section 13 (Step 9) and Daniel's decision 5 (64-bit with Step 9). This folder is the list main works through: every
use of a PS2 address left in the sources the PC build compiles, and everything a 64-bit (x86-64) build changes, one
row per site, each with the proposed change and when it can be made.

## The lists

| List | What | Sites | Open | Waits for Step 6 | Can be done now |
| --- | --- | ---: | ---: | ---: | ---: |
| [scratchpad.md](scratchpad.md) | the frame parity word 0x70003ffc, the stage clipper's draw-link list, other scratchpad addresses | 323 | 310 | 2 | 308 |
| [mirrors.md](mirrors.md) | uncached mirrors (\| 0x20000000, \| 0x30000000), physical and SPR-bit DMA addresses, 0x70000000 window tests | 30 | 2 | 2 | 0 |
| [registers.md](registers.md) | EE (0x10000000), VU (0x11000000) and GS (0x12000000) register pages | 320 | 162 | 159 | 0 |
| [cache.md](cache.md) | FlushCache / SyncDCache / InvalidDCache calls (empty on the PC) | 93 | 93 | 0 | 93 |
| [port.md](port.md) | the port's own address map: the mapping, heap, stack, link script, Windows host, the build's i386 ABI | 37 | 35 | 7 | see the rows |
| [files.md](files.md) | structures read from disc or laid over a buffer: PS2 size, pointer fields, asserted or not | 15 | 15 | 0 | 15 (64-bit only) |
| [pointers64.md](pointers64.md) | 64-bit: pointer/integer conversions in game and port code | 347 | 347 | 107 | 179 |
| [data64.md](data64.md) | 64-bit: pointer words in the data units (`(u_int)symbol` in `u_int` tables) | 644 lines, 1280 words | all | (packet tables only) | all |
| [layouts64.md](layouts64.md) | 64-bit: structures whose size or alignment moves; partial views of one object | 559 types | | | |

"Sites" counts every hit of the audit in the five releases' sources; rows marked done are PS2-only branches, SDK
library copies the port replaces, headers no PC unit includes, and what this lane changed. The counts are those of
the run on the commit this file was written at (see "Regenerate").

## What this lane changed (proof below)

1. **The stage clipper's draw-link list** (`include/037_stageclp.h`, `init_stglink_pointer.c`,
   `stage_clip_and_draw_transparent.c`, `port/src/ps2mem.c`): on the PC the 441-node list is in port memory outside
   the RAM window (`dw2_stage_link_start`, from `dw2_big_alloc`, so `_end` and the heap do not move), and "full" is a
   comparison with its last node instead of `(unsigned int)NowDtLink > 0x70002260`. The PS2 text stays in the
   `#else` branches. After this, the scratchpad holds only the frame parity word.
2. **gDBuff's pointer** (`set_main_graph.c`): `gpDBuffPtr` is `&gDBuff`, not its uncached mirror. After this no
   game code of the PC build forms a mirror address; ps2mem.c's two mirror mappings can go (Step 9.3).
3. **Size assertions** for the disc-file structures of `init_vertex_anim` (stage file: Chunk 16, Part 48,
   Animation 52, AnimationList 8), `init_briefing_object` (briefing objects: Command 56, Primitive 48, ObjectEntry 8,
   ObjectGroup 12, ObjectFile 8), `InitSelectCharaModels` (character select files: 4, 12, 16, 16, 16) and
   `init_event_motion` (4, 8, 12): `typedef char dw2_size_T[sizeof(T) == N ? 1 : -1]` under the PC guard (the
   form `unit_algo_one.c` already uses). They hold on the 32-bit PC; under -m64 the ones with a pointer member fail,
   which is their purpose.
4. **Tools**: `tools/pc_port/ps2_address_audit.py`, `m64_audit.py`, `memory_report.py` (read-only), and
   `data_false_pointers.py` now covers every release (US against EU, FR, DE besides JP against US) and every
   region conditional; it reports **0 words that are numbers, not pointers**, nothing skipped.

**Proof (2026-12-02, guest, lockstep Free Mode `<r>_free.txt`, 9000 ticks, base = the merge 8e56668b, each
release built from both trees with its own disc):** Read against two runs of the base where base and lane
differ (native-tests found that lockstep runs of one build still differ at character select and in some loading
windows on the busy guest).

- verify5: the 21 edited or header-dependent units match the PS2 in all five releases (21 of 21 each).
- `_end` of base and lane builds identical in every release (the heap starts in the same place).
- US: digest PASS (two lone one-tick shifts); 15 of 30 frames identical at ticks 200-6000 (the US run took no battle
  frames; the other four releases did, at 6400-8800). The others vary between
  two runs of one build: character select (2200, 2400), the help line's crawl at the bottom (2600-4600, y 176-213),
  and the briefing background's dither phase (5600-6000, blue +-1; a third pair: the lane's run identical to the
  base's, while two runs of the lane's build differ there).
- JP: base and lane differ at ticks 4789-4790; two runs of the base differ at 4789-4799, and a second pair passes
  (one lone tick). 36 of 37 frames identical (200-6000, 6400-8800); frame 4800 is in that window.
- EU: the lane's first run diverged for good at tick 6266; a second pair is identical tick for tick to 7107 (and
  its frames 6400, 6800), the lane's two runs differ from 6266 and the base's two at 2117-2128 and 2479-2490
  (character select). 30 of 37 frames identical in the first pair, the others after that run's divergence.
- FR: base and lane differ only at ticks 2114-2117 and 2476-2479 (character select); two runs of the base differ at
  2118-2133 and 2480-2495. 23 of 37 frames identical, all from 5000 on (the battle included); frames 2200-4800
  differ between two runs of the base as well (0 of 7 identical there).
- DE: digest PASS (two lone one-tick shifts); 25 of 37 frames identical (all from 4800 on, the battle included);
  the others are character select (2200, 2400) and the help line's crawl (2600-4600, y 176-242), as in the US.

## What waits for Step 6, and what main can do now

- **Now, one change for every site (Step 9.2):** the frame parity word. 0x70003ffc is read in about 140
  functions, as a literal (most) or through 7 header macros and about a dozen file-local ones. Proposal: a variable
  `dw2_frame_parity` (ps2mem.c) and a macro `DW2_FRAME_PARITY` (the variable on the PC, `*(int *)0x70003ffc` on the
  PS2) used by every game site, and the two natives (`native_model.c:104`, `native_stage.c:132`, main's files) in the
  same commit; then the scratchpad page can be unmapped once the DMA model's SPR bit is gone (Step 6). Many of the
  sites are packet code Step 6 rewrites anyway, but the parity itself stays (the units' double-buffered matrices,
  `check_hit`, `set_motion_effect*` read it), so doing it first is not wasted.
- **Now (Step 9.3):** delete the 93 cache calls under the PC guard; unmap the mirrors.
- **Step 6:** the GS privileged register writes (display set-up, feedback, CSR reads), the SDK library units built
  for the PC (graphdev, devvif0/1: their register pages), the DMA model's physical/SPR addresses, the VU programs'
  load (cdvd.c) and pc_link's `VU_RELOCATE`, and every packet word that holds an address.
- **64-bit, now (independent of Step 6):** the 179 conversions marked "now (64-bit)" in pointers64.md, the
  data units' pointer words (data64.md: a typed draft per table), and the file-backed structures (32-bit offset
  fields behind accessor macros, BUILD_PLAN.md 5.1).
- **64-bit, the big item:** layouts64.md. 186 type names have more than one EE size: a unit's partial view of an
  object, padded where it does not know the members. Such padding assumes 4-byte pointers; once the object's own
  pointers grow the views disagree. Every object that holds pointers needs one shared definition (or keeps 4-byte
  pointer fields) before -m64. This is the typing work of BUILD_PLAN.md phase 1 step 3 and the layouts lane, not a
  search-and-replace, and it is most of the 64-bit cost.

## The 64-bit list, in short

| Area | Size | Change |
| --- | ---: | --- |
| pointer/integer conversions in code | 347 lines (107 go with Step 6) | uintptr_t / pointer types / `(char *)p + n` |
| data-unit pointer words | 1280 words on 644 lines, 32 files | typed tables from the drafting tool |
| file-backed structures with pointer fields | the relocation sites in pointers64.md ("file offset made a pointer") and the asserted types | 32-bit offsets behind `DW2_FILE_PTR` |
| types that move | 559 type names, 186 with several views | one definition per object |
| failing size checks | `unit_algo_one.c` (Unit 0x250, UnitGroup 0x14e0), 146_EulerClothObj's pad arrays, the four loaders above | follow the types |
| build | pc_link `-m32` (7 places), build.sh, `elf_i386`, the i386 ABI check, narrow-return wrappers, pc_model | port.md "The link" |
| x87 float returns | none: x86-64 returns floats in SSE registers | - |

## Regenerate

On the build guest, in a checkout (`sh tools/pc_port/guest.sh LANE '...'`):

    python3 tools/pc_port/ps2_address_audit.py --out $OUT/audit
    python3 tools/pc_port/m64_audit.py casts --out $OUT/m64 --jobs 6
    python3 tools/pc_port/m64_audit.py layout --out $OUT/m64 --jobs 6 --region us
    python3 tools/pc_port/memory_report.py --audit $OUT/audit --m64 $OUT/m64
    python3 tools/pc_port/data_false_pointers.py

The audits are pattern scans and a compiler's diagnostics: the scan covers literal addresses and macros that name
them; an address computed some other way (an integer built at run time) would not show, which is what the
survey after each unmapping in Step 9 is for (a missed access then faults with its address in the crash log).
