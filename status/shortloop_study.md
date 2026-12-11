# R5900 short-loop NOP placement and floatuns delay-slot study

Date: 2026-11-12. Scope: the near misses that differ only in R5900 short-loop NOP placement, or in the
unsigned-to-float branch delay slot. I did not edit any compiler, checker, worktree, input or `functions.csv`.
Scratch work is in `/home/user/dw2/scratch-shortloop/`. Survey tool: `tools/shortloop_survey.py`.

## Verdict

- **None of the available or obtainable toolchains that can be run here reproduces the original placement.**
  I swept 5 cc1 builds × 9 frontend flags × 5 assemblers × 3 assembler flags on the near-miss sources:
  0 MATCH out of 2,700 checked builds. So there is no `compile.py` patch (`status/shortloop_compile_py.patch`
  was not written).
- The original binary shows **three toolchain signatures**, and they split cleanly by translation unit:
  - **A (reproducible today):** a cc1 with no short-loop pass (990721 codegen) plus an assembler that pads
    *before the back branch* (as 991111a / 991111-01). It covers 66 game TUs, 62.6% of game-C bytes and
    74.7% of game-C++ bytes.
  - **B (not reproducible):** the padding NOPs were inserted into the RTL **by cc1, before sched2 and dbr**.
    The scheduler then moved real instructions around them and dbr filled the delay slot. This covers the
    10 TUs listed below (58 KB, 7.1% of game C) and every listed short-loop near miss.
  - **S (not reproducible):** the assembler **swapped reorder-mode branches** (delay slot filled from the
    previous instruction) but kept the FP-compare→bc1 hazard NOP. This covers 6 TUs, including
    `021_frame.c` (`set_next_motion`, `set_motion`).

## What each available tool does (from binary inspection and diagnostic .s inputs)

| Tool | Short-loop fix | Where the NOPs go | Branch swap | mtc1→cop1 NOP | c.cond→bc1 NOP |
|---|---|---|---|---|---|
| cc1 990721 | none | – | – | – | – |
| cc1 991111 / 991111-01 / 991111a-cc1 / dtls13010 | `mips_r5900_lengthen_loops`, called from `machine_dependent_reorg` when target_flags has MASK_5900 (on by default) | Runs **after sched2**. Counts RTL INSNs from the label to the back branch, and any inner jump or call resets the count. Inserts `gen_nop` before the branch until the body has ≥7 insns; dbr then trims the NOPs. The branch ends up in reorder mode with an unfilled delay slot. Result: `I.. N N B nop` | – | – | – |
| cc1 2.96-ee-001003 | `mips_r5900_lengthen_loops`, called from `machine_dependent_reorg2` (after dbr) | NOPs before the branch, delay slot filled by dbr | – | – | – |
| as 990721, as 991111 (default) | none | never pads | never | yes | yes |
| as 991111a, 991111-01, dtls13010 | `check_branch_or_jump_insn` (in `append_insn`) | Pads the loop to 7 words, including the delay slot, **immediately before the back branch**, in both noreorder and reorder sections. Does **not** pad loops that contain a call. `-mcpu=4000` disables it; `-O0`, `-g`, `-O2`, `-no-m5900`, `-mips3/4` have no effect | never | no | yes |
| as 2.10-ee-001003-1 (the "001003" SDK-assisted assembler, `ee-gcc2.96/ee/bin/as`) | yes | Reorder sections: NOPs before the branch, delay slot NOP. Noreorder sections: hard error "problematic short loop for Emotion Engine in noreorder section" | **yes** | no | **no** |

None of the 2.9 assemblers swaps branches under any `-O`, `-g` or `-mcpu` flag. `--asm-flag=` therefore
cannot change placement except to turn padding off.

## Survey of the original .text (`tools/shortloop_survey.py`)

Rule used: an innermost backward conditional branch whose loop (target through delay slot) spans ≤9 words.
That gives 1,228 loops. Layout letters: I = instruction, N = NOP, J = inner jump or call, B = back branch,
D = filled delay slot, n = NOP delay slot.

| Class | All | game C | game C++ | library | Meaning |
|---|---:|---:|---:|---:|---|
| before_branch | 386 | 175 | 115 | 96 | `I.. N.. B D`. 990721 cc1 + as991111a reproduces it |
| one_insn_body | 76 | 41 | 1 | 34 | `I N.. B D`. Before-branch and after-first coincide, so it is ambiguous |
| interleaved | 18 | 18 | 0 | 0 | Real instructions sit between the NOPs and the branch (`INNNIBD`, `IINNIBD`, `IININBD`, `IIINIBD`, `IIIINNIBD`). **No toolchain reproduces this** |
| inner_padded | 5 | 5 | 0 | 0 | Call or inner-branch loops padded with NOPs (`JINNIBD`, `NNIJIIBn`); `FreeSelectCharaModels` `IJNJNNIBD` also belongs here. No available tool pads call loops |
| before_branch_dnop | 19 | 0 | 0 | 19 | `I.. N B n`. Matches the 991111-family cc1 `lengthen_loops`. It appears only in Sony and Koei libraries (`intr.c`, `sifrpc.c`, `mpc.c`, `libmc.c`, …) |
| hazard | 10 | 9 | 0 | 1 | The only NOP is the c.cond→bc1 hazard |
| natural / inner_unpadded | 713 | 416 | 145 | 152 | No padding needed |
| at_head | 1 | 0 | 0 | 1 | `crt0.s` (hand-written assembly) |

No loop anywhere is left unpadded at ≤6 words.

### TU correlation (game code)

The A, B and S sets do not overlap.

- **B (interleaved / inner_padded), 10 TUs, 150 functions, 58,108 B:** `009_gsfunc.c`, `010_motion.c`,
  `011_light.c`, `017_minimap.c`, `024_ddinit.c`, `025_dispunit.c`, `041_arrow.c`, `049_item.c`,
  `055_weapon.c`, `056_eventini.c`. None of these TUs contains a before_branch loop.
- **A (before_branch), 66 TUs, 1,363 functions, 509 KB game C + 141 KB C++:** none of these contains an
  interleaved loop or a padded call loop. Call loops in A TUs are left unpadded, as as991111a does (for
  example `cd_read` `JIBD`, `init_system` `JIBn`). Matched function `MMcFormat` (050_memcard.c, raw MATCH)
  has a swappable reorder-mode `lw; b` that the original left unswapped (`lw; b; nop`), so the A assembler
  does not swap.
- **S (floatuns `mtc1; b; cvt.s.w`), 6 TUs, 243 functions, 100 KB game C + 6 KB C++:** `004_view.c`,
  `021_frame.c`, `028_attack.c`, `029_effect.c`, `048_event.c`, `098_feffect.cpp`. These TUs contain no
  short loops that need padding. `021_frame.c` has an unpadded call loop (`attack_action` `JIIIBD`), so its
  cc1 is not the B cc1. In the whole binary, `mtc1; cvt.s.w; b; nop` occurs 0 times. Every other floatuns
  site (42) is `mtc1; cvt; b; X`, with the delay slot filled by dbr stealing from the target.

### Why B must be compiler-side, before scheduling

1. **Placement follows a scheduler, not a fixed rule.** For `InitLocalLight` the 990721 order is
   `sw; addiu; sw`, but the original has `sw; sw; NN; addiu`. `InitDispList` (`sw sw N addiu N bgez addiu`)
   even splits the NOPs. No assembler reorders real instructions.
2. **The count is in RTL insns before dbr, not words.** In every B loop, the real insns (including the one
   dbr later moves into the delay slot) plus the NOPs reach exactly 7 (or 6 + branch), and inner delay
   slots are not counted. `InitSelectCharaModels` and `init_event_motion` are already 7+ words without
   NOPs, yet they carry 2 NOPs (`IIIINNIBD`). An assembler sees words and would not pad them.
3. **Branch-likely suppression:** `SetLocalLight` and `SetLocalLightType` have the NOPs at the loop head,
   and the back branch is a plain `bnez` with a NOP delay slot. Ours is `bnezl`, which steals the target
   instruction. That difference only happens if the NOPs already existed when dbr ran.
4. **Call loops are padded** (`release_chara_data` `jal; move; NN; addiu; bgez; addiu`, `FreeDispBuffer`,
   `FreeSelectCharaModels`). No available cc1 or assembler counts across calls: the 991111 lengthen
   resets on CALL_INSN and as991111a skips loops with jal.

Diagnostic only, not a claim method: inserting `.set noreorder; nop×3; .set reorder` after the first loop
`sd` in the unchanged 990721 output of `slot-E/artifacts/slot_E416/b.c` makes `InitWeaponTexture2` MATCH
(88 B). The NOP position is therefore the sole remaining difference for that function.

### Why S is assembler-side

Our cc1 (every 2.9 build) emits `floatsisf2` as one 2-word insn, `mtc1; cvt.s.w`. dbr cannot put a 2-word
insn into one delay slot, so the `b $Lx` stays in reorder mode with an empty delay slot. The 2.10-ee-001003
assembler swaps it and gives `mtc1; b; cvt.s.w`, but it also drops the c.cond→bc1 NOP. So
`set_next_motion` comes out 128/132 B, first difference at 0x38. Diagnostic only, not a claim method:
990721 `.s` + 2.10 assembler, with just the one `#nop` after `c.lt.s` made explicit, gives **MATCH 132/132**.
The original assembler is therefore a swapping assembler with 2.9-style FP-CC hazard handling. Nothing
available behaves that way.

## Per near miss

All of these were checked under the profile sweep below; none matched.

| Function | Addr / size | TU (class) | Original loop | Best ours (990721 + as991111a) | Blocker |
|---|---|---|---|---|---|
| InitWeaponTexture2 | 0x2984d0 / 88 | 055 (B) | `sd NNN addiu bgez addiu` | `sd addiu NNN bgez addiu`, 88 B | cc1 pre-sched padding |
| InitWeaponTexture | 0x297fc8 / 340 | 055 (B) | `sd NNN addiu bgez addiu` | same as above | same |
| InitLocalLight / EraseLocalLight | 0x213cf8 / 0x213ea0, 52 | 011 (B) | `sw sw NN addiu bgez addiu` | `sw addiu sw NN bgez addiu` | same, plus the scheduling it causes |
| SetLocalLight / SetLocalLightType | 0x213d30 / 148, 0x213dc8 / 216 | 011 (B) | `NN addiu bgtz addiu lw bnez nop` | `addiu N bgtz addiu lw bnezl addiu` | same (loop with an inner branch, padded at the head) |
| release_chara_data | 0x22ece8 / 152 | 024 (B) | `jal move NN addiu bgez addiu` ×2 | unpadded, 136 B | call loops padded by cc1 |
| FreeSelectCharaModels | 0x22f130 / 112 | 024 (B) | `lw beqz nop jal nop N addiu bgez addiu` | unpadded, 104 B | same |
| ReadSelectCharaModels | 0x22edf0 / 296 | 024 (B) | `sw NN addiu slti bnez addiu` | NOPs before bnez | same |
| set_next_motion | 0x22d030 / 132 | 021 (S) | `mtc1; b; cvt.s.w` | `mtc1; cvt; b; nop`, 136 B | assembler branch swap |
| set_motion | 0x22a270 / 428 | 021 (S) | same floatuns sites | 436 B | same |

## Sweep (scratch, reproducible)

`/home/user/dw2/scratch-shortloop/sweep/sweep.py SRC OUTDIR SYMBOLS`.

- cc1 ∈ {990721, 991111, 991111-01, 991111a-cc1, 2.96}
- frontend flag ∈ {-O2, -fno-schedule-insns2, -fschedule-insns, -fno-delayed-branch, -O1, -O3, -Os,
  -fno-strength-reduce, -funroll-loops}
- assembler ∈ {991111, 990721, 991111a, 991111-01, 2.10-001003}
- assembler flag ∈ {none, -O0, -g}
- `-G 8`, `check.py --all --relocate`

Inputs: `slot-E/artifacts/slot_E416/b.c` (InitWeaponTexture2), `slot-D/src/slot_D559.c` (InitDispList,
InitLocalLight, EraseLocalLight), `slot-A/artifacts/slot_A270_profile_batch/free.c` (release_chara_data,
FreeSelectCharaModels), `slot-A/build/r5/snm1.c` (set_next_motion).

Result: **0 MATCH**. `release_chara_data` is never even the right size. Results are in
`sweep/{w2,lt,fr,sn}.jsonl`.

## Obtainable but not run

decomp.me `values.yaml` lists two EE 2.9 builds the repository did not have. I downloaded them into
`/home/user/dw2/scratch-shortloop/dl/`.

- **`ee-gcc2.9-991111b-r4`** (`ee-gcc2.9-991111.tar.gz`, sha256 `9ebbb042…f33583`). These are Windows PE
  binaries: cc1.exe reports `2.9-ee-991111b/r4`, as.exe reports `GNU assembler 2.9-ee-991111b`, and the
  archive also holds SN `Ps2EeAs.exe`. They are stripped. cc1 adds `-Wpromote-doubles` and `-fdevstudio`
  over 991111; there is no new short-loop option string.
  - This is the only later 2.9 revision available, so it is the **prime candidate for the B and/or S
    behaviour**: a revised RTL padding pass and/or an assembler that swaps branches.
  - It was **not executed**. Running downloaded external binaries was blocked by the session's permission
    policy, and it would also need wine.
  - To test it: assemble the unchanged 990721 `.s` of `snm1.c` with `as.exe`, looking for
    `mtc1; b; cvt` plus the c.cond NOP. Then compile `b.c` and `slot_D559.c` with `cc1.exe -O2 -G 8`,
    looking for NOPs after `sd` / after both `sw`.
- **`ee-gcc2.9-991111-01-dtls13010`** (sha256 `3ab52a7e…d9d586`). This is a Linux rebuild. Its
  `check_branch_or_jump_insn` and `mips_r5900_lengthen_loops` disassemble identically to 991111a and
  991111-01 apart from host-compiler noise, so it adds no new behaviour. Not executed.

Both need an explicit user decision before use: run external binaries under qemu or wine and add their
provenance. If either reproduces, expose it as a new opt-in `--compiler-version` / `--assembler-version`
choice, leaving the default unchanged.

## Commands

```sh
python3 tools/shortloop_survey.py [--list] [--json out.json]        # pattern counts, per-TU table
# baseline near miss (MISMATCH at 0x34 = NOP position only):
python3 tools/ee-gcc/compile.py /home/user/dw2/dw2-worktrees/slot-E/artifacts/slot_E416/b.c -o /tmp/w2.o \
  --compiler-version 2.9-ee-990721 --assembler-version 2.9-ee-991111a --small-data 8
python3 tools/check.py --original inputs/extracted/SLPM_620.05 --object /tmp/w2.o --all --relocate
```
