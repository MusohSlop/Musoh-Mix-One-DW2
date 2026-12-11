# Phase 0.8 tool pilot: m2c and decomp-permuter

Date: 2026-11-12. Vendor code is in a sibling `thirdparty/` directory outside the repo and is not committed.
Pilot work files are in a sibling `pilot/` directory. Only `tools/check.py` MATCH counts. All
profiles below are explicit `tools/ee-gcc/compile.py` flags, checked with `--relocate`.

## Setup

| Tool | Status |
|---|---|
| m2c | **`pip install m2c` installs the wrong package.** PyPI `m2c` 0.4.7 is yangbinnnn/m2c, a Go/swagger code generator. It was uninstalled again. The real decompiler is `git clone https://github.com/matt-kempster/m2c` (commit c632946, pure Python, no install step). Run it as `python3 m2c.py -t mipsee-gcc-c FILE.s`. |
| decomp-permuter | `git clone https://github.com/simonlindholm/decomp-permuter` works (commit 860b6d9). It vendors its own pycparser, and `toml` was already installed. It runs our toolchain via `compile.sh` and our pinned objdump via `settings.toml` (`objdump_command`). |

New wrappers in `tools/`:
- `export_asm.py ADDR|NAME [-o F.s] [--bindings B.json]`: writes the original function as GNU-as text for m2c. It adds `$` registers, `.L` labels, symbolic `jal`, `%hi/%lo` pairs, and `%gp_rel` for `$gp` accesses. Symbol names come from `.symtab` plus `.mdebug` statics; unnamed targets become `D_<addr>`. Referenced `.rodata`/`.lit4`/`.lit8` is emitted as `.word`, so m2c can show float literals and jump tables. $8-$11 are written `a4-a7`, as m2c's `mipsee` EABI expects; without that rename m2c drops arguments 5-8. R5900 MMI, `lq/sq` and COP2 instructions pass through unchanged. `--bindings` writes a check.py `.lit4`/`.rodata` section binding hint.
- `export_target_o.py ADDR|NAME -o target.o`: reassembles the same export in canonical form (`-M no-aliases`) with the pinned binutils `as -march=r5900`. It then **verifies every `.text` bit against the original with only relocation fields masked**. In a sample of 150 random game-C functions up to 3 KB (COP2, MMI and jump tables included), all 150 passed after one fix to mnemonic spacing.
- `permute.sh FUNC SRC.c DIR [profile flags]`: creates a permuter directory containing base.c, a verified target.o, compile.sh and settings.toml. It runs the permuter when `PERMUTE_RUN` is set, which requires `DECOMP_PERMUTER=<checkout>`.

## m2c: 5 unmatched game_c functions (100-600 B, no COP2) plus one bonus

Method: export, run m2c, then mechanical cleanup only. That means `?`/`s32` changed to C types, extern declarations, padded structs at the offsets m2c reported (field widths read from the loads and stores), and `unkNN` turned into fields or byte-offset casts. Callee arity was taken from m2c, minus trailing junk registers. Each draft was compiled under the profile matrix: 991111/990721/991111-01, each with G0/G8 and default/991111a assembler.
m2c itself runs in under 0.4 s per function. Cleanup took about 3-6 min per function (about 12 min for the 464 B one). "Score" is the permuter scorer against the verified target.o (0 = identical).

| Address | Symbol | Size | m2c output | Best compiled draft | First diff | Score | Blocker seen in diff |
|---|---|---:|---|---|---|---:|---|
| 0x208378 | normalize_ang | 160 | clean, correct floats/literals | 164 (+4), 991111 G8 | 0x4 | 988 | fabs is an `mfc1/and/mtc1` with fixed t1/t2, which looks like an asm macro. The 3 NOPs before `div.s` match the 991111-01 profile |
| 0x200a70 | init_pad | 236 | clean; state machine as switch | 232 (-4), 990721 G8 | 0x0 | 1726 | store/prologue scheduling |
| 0x214138 | change_light_cof | 192 | lq/sq became `s128` copies; **dropped the 16 B rodata local initialiser** (shown only as `sp`) | 208 (+16) | 0x6 | 2330 | fixed-t0 128-bit copy macro (SDK-assisted track) |
| 0x258560 | set_pc_save_data | 136 | clean, clamp expressed as ternaries | **136 (0)**, all profiles | 0x2 | 1860 | load hoisting/aliasing; a permuter candidate |
| 0x25ffb0 | KPutsSeatXYWHT | 156 | correct only after the a4-a7 rename; loop emitted with `goto` | 140 (-16), G8 | 0x4 | 1594 | goto loop shape, repeated divisor load |
| 0x220348 | set_from_unit_group (bonus, 464 B) | 464 | correct structure and literals, about 25 struct fields | 460 (-4), 991111-01 G8 | 0x0 | 3486 | regalloc/scheduling throughout |

Result: 6/6 drafts compiled after mechanical cleanup. 0 exact. 1 had equal size, and 4 more were within 16 B.
The drafts are complete, semantically plausible first versions. Their remaining differences are the usual
near-miss work (scheduling, register allocation, macro-only sequences).

## decomp-permuter: 5 legacy near misses (equal size, small diff)

Sources were copied read-only from slot artifacts. Before permuting, each stored check.py result was reproduced exactly
(size and first difference). All runs used 990721/G8/as991111a, which gave the lowest base score and is
the canonical game-C profile, with `-j2 --stop-on-zero` and a 900 s cap, one function at a time.
Throughput is 1.6-5.4 iterations/s, because each compile is about 0.8 s of cc1 under QEMU.

| Address | Symbol | Size | Legacy unit | Base score | Best score | Iterations / time | Outcome |
|---|---|---:|---|---:|---:|---|---|
| 0x216158 | isActuatorMoving | 84 | A375 | 230 | **0** | 9 / 7 s | **MATCH** (check.py, 990721 G0 and G8 with as991111a). The real change is hoisting `unsigned int index = 0;` above `if (count)`. The permuter also added a dead `new_var` temp, removed by hand; the clean source still MATCHes. Plain C, no asm or register vars. |
| 0x21cbd0 | init_player_for_algo | 284 | D421 | 60 | 60 | 1615 / 900 s | no improvement (adjacent `mul.s`/`addu` swap at 0x9c) |
| 0x28da78 | MMcSaveEnd | 88 | C275 | 260 | 170 | 2679 / 900 s | no match. The 180 candidate (88 B, first diff 0x18) gains only through a `do { } while (0)` wrapper, which is FAKEMATCH-style. The 170 candidate moves a store out of its branch, which changes semantics (92 B) |
| 0x22d0c0 | SetVibration | 100 | A394 | 130 | 130 | 4904 / 900 s | no improvement. Note: the original is gp-relative, so the legacy G0 profile was wrong. G8 raises the scorer result from 955 to 130, still 100/100 at first diff 0x15 |
| 0x2984d0 | InitWeaponTexture2 | 88 | E353 | 825 | 335 | 3578 / 900 s | no match. All improved candidates (335/530/625) are still 88/88 at first diff 0x20, and they get there only through nonsense loop conditions such as `((i--) - 1) >= (i = 0)` and dead temps (FAKEMATCH-style) |

`pilot/perm/isActuatorMoving.clean.c` is the matching source. It is not imported here, because the pilot did not touch src, functions.csv or the worktrees.

## Recommendation

- **m2c: keep, as the drafting tool for new functions** (wave steps 4-5 and large functions). It turns hours
  of hand-reading asm into minutes of type cleanup. Invoke it like this:
  `python3 tools/export_asm.py FUNC -o /tmp/F.s --bindings /tmp/F.bind.json &&
  python3 $M2C/m2c.py -t mipsee-gcc-c /tmp/F.s`. Add `--context ctx.c` (preprocessed headers) once
  `include/<file>.h` exists, so that struct fields come out named. Do not `pip install m2c`.
  Known gaps: stack-local aggregate initialisers copied from rodata can be omitted, loops sometimes come out as
  `goto`, and COP2 instructions become errors in the output and need `ee_macros.h`.
- **decomp-permuter: keep, as an automated last step for equal-size near misses**, queued by root (2 processes,
  at most 15 min). In this pilot it produced 1 real match in 5 runs, so the Phase 0.8 keep rule is met. It
  also produced nonsense "improvements" that agents must reject. Invoke it like this:
  `DECOMP_PERMUTER=$PERM PERMUTE_RUN="-j2 --stop-on-zero" timeout 900 tools/permute.sh FUNC src.c /tmp/perm_FUNC <profile flags>`.
  Then review `output-*/source.c`, reduce it to the minimal sensible change, and accept it only if check.py MATCHes
  the cleaned source. Any candidate that needs dead temps, `do{}while(0)`, odd loops or semantic changes is FAKEMATCH.
  Before permuting, always check the profile with the scorer: one legacy unit had the wrong `-G`.
