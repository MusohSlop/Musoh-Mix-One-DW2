# Toolchain reconstruction: classes B (short loops), S (branch swap) and the div.s prefix

Date: 2026-11-13. Branch `tool/toolchain-b`. Defaults are unchanged. Every new profile is opt-in and pinned by SHA-256.
Sources, patches, build commands and hashes are in `tools/ee-gcc-variants/PROVENANCE-990721-rebuilt.json`.
The scripts and patches are in `tools/ee-gcc-src/`. The binaries live in `tools/ee-gcc-variants/<variant>/` (gitignored like
the other variants).

## Summary

| Profile | What it is | Closes |
|---|---|---|
| `--compiler-version 2.9-ee-990721-divnop` | 990721 cc1 rebuilt from source. The 4 SF `div.s`/`sqrt.s`/`rsqrt.s` templates are taken verbatim from 991111-01 (`nop; nop; div.s`, length 3) | `ee_div_s` blockers: native `/` gives a real insn with latency and normal delay-slot use |
| `--compiler-version 2.9-ee-990721-shortloop` | divnop plus R5900 short-loop padding before sched1 (reconstructed pass) | class B |
| `--assembler-version 2.9-ee-991111-01-swap` | 991111-01 gas rebuilt from source with a one-character fix that turns its reorder-mode branch swap back on | class S, the "2.10 swap + 991111a short-loop padding + FP-compare hazard NOP" gap |

| Executable | SHA-256 |
|---|---|
| `ee-gcc2.9-990721-divnop/lib/gcc-lib/ee/2.9-ee-990721/cc1` | `b25eef592df5b9b13009d34263f629cc866d923503edd87b28b110d4e6bd00af` |
| `ee-gcc2.9-990721-shortloop/lib/gcc-lib/ee/2.9-ee-990721/cc1` | `66fa59e1f1e833135b96244979967bd69347e91c6949e7419674aa0887482304` |
| `ee-gcc2.9-991111-01-swap/ee/bin/as` | `763870773ae611bcb60110bc4508078a9bce0c5eeb00a8883d7c4f4b581dbff7` |
| `ee-gcc2.9-990721-rebuilt/.../cc1` (oracle only, not exposed) | `eef26505961273ff6b6f3493fa01930fda722a297a94e309457402ed00c0ffeb` |

## How they were built

- **Sources:** GirianSeed/ee-gcc on GitHub has the Sony/Cygnus GPL source releases as tags. I used `src-2.9-ee-990721`
  (commit `0c1831e7`) for cc1 and `src-2.9-ee-991111-01` (commit `3d6b34a8`) for gas. Each was fetched as a single shallow tag.
- **Host:** i386 (`gcc -m32`, gcc 13.3 multilib), static, stripped. compile.py runs them directly under `tools/ee-gcc/qemu-i386`.
  Configure arguments: `--target=ee --enable-c-cpplib --with-gnu-as --with-gnu-ld`. A stub `../gas/Makefile` is present so that
  configure takes the single-tree path, as Sony's combined build did; this gives `.p2align`. Without `--with-gnu-as`, cc1 emits
  `la`/`.set nobopt`. The tree's own bison 1.x generates `c-parse.c`. The only host patch is the obstack.h lvalue-cast fix
  (`01-host-obstack.patch`). Relative source paths keep the stripped binaries free of build paths.
- **Fidelity (hard requirement):**
  - The plain rebuilt cc1 gives `.s` byte-identical to the preserved `ee-gcc2.9-990721` cc1 (ignoring the `.file` line) on
    **all 1,304 C units in main**: 821 exact and 483 nonmatching, whatever their own profile.
  - The plain rebuilt gas gives objects identical to the preserved 991111-01 **and** 991111a assemblers on all 1,306 `.s` files,
    at `-G 8` and at `-G 0`.

## Class B: what the original compiler did (derived and verified)

`03-shortloop-early.patch` adds `mips_r5900_lengthen_loops_early`, which runs before sched1 (after regmove):

- It looks at every conditional branch back to an earlier label. If the loop holds fewer than 6 insns, it inserts
  `ee_loop_nop` until the loop holds 6.
  - Counting: ordinary insns, jumps and calls count 1 each, an FP compare counts 2 (for its bc1 hazard NOP), and USE/CLOBBER
    count 0. Nothing resets the count; this is unlike 991111, which resets on jumps and calls.
- **Placement:** the NOPs go before the first active insn after the loop's `NOTE_INSN_LOOP_CONT`, or after the label if that
  note is not inside the loop. In other words, they sit between the loop body and the `for(...; ...; increments)` part.
- `ee_loop_nop` is `unspec_volatile`, printed `%(nop%)`, so no insn is scheduled across it in sched1 or sched2. dbr can still
  move an increment into the branch delay slot.

Evidence:

- Plain NOPs, at any position or pass, always pair with the first store (`sw N sw ...`). Barrier NOPs at the `LOOP_CONT`
  position reproduce the original exactly.
- The position has to be fixed before sched1, because haifa moves loop notes to the block head.
- Without the FP-compare weight, the 010 hazard loops (`IIIINBD`) get padded wrongly.

### B test set (main sources, `--compiler-version 2.9-ee-990721-shortloop --assembler-version 2.9-ee-991111a`)

| Unit | before | after | note |
|---|---:|---:|---|
| InitLocalLight, EraseLocalLight, InitItemResult, InitArrow | 2 | **0** | source unchanged |
| SetLocalLight | 14 | **0** | source unchanged |
| release_chara_data | 22 | **0** | source unchanged |
| set_situation_minimap | 4 | **0** | source unchanged |
| InitWeaponTexture, InitWeaponTexture2 | 2 | 16 / **0** | **0** with `for (...; i--, model++)` (increment moved into the for header) |
| get_lw | 10 | 4 / **0** | **0** with `for (n = 0; coord != 0; coord = coord->parent, n++) chain[n] = coord;` (sidecar is on 991111 cc1 today) |
| FreeDispBuffer | 17 | 8 / 6 | 6 with `i--, data++` in the second loop. The loop is exact; only the prologue order (gDData+55) differs |
| SetLocalLightType | 23 | 9 | loop exact; remaining store order is source |
| InitWeaponModel | 67 | 59 / 44 | 44 with `i--, sec++`; loop exact |
| set_u_info | 44 | 33 | source structure |
| InitDispList / InitDispData | 2 / 26 | 12 / 42 | **open:** the original has 1 cc1 NOP (the second comes from the assembler); every source tried gets 2 |
| FreeSelectCharaModels | 12 | 12 | **open:** needs 1 NOP; the pre-reload count includes the `a0` argument copy (6) |
| init_event_motion | 64 | 64 | source structure; its loop shape needs 2 NOPs on 6 real insns, also open |

Exact units of the 10 B TUs: **all 14 MATCH on the shortloop profile**. That includes DrawItem (049), which until now matched
only on 991111-01 because of its `nop; nop; div.s`. So 009, 011, 017, 024, 041, 049, 055 and 056 can each sit on one profile.
For 025, InitDispList/InitDispData must stay on 990721 until the open count case is solved.

The shortloop profile is **only for B TUs**. In A TUs and libraries, short loops are padded by the assembler before the
branch, so 121 of 807 exact 990721 units there differ on it. All B-TU exact units match.

## div.s prefix (second target)

The divnop profile changes no exact unit: no exact 990721 unit's `.s` changes. The 12 exact `ee_div_s` units **all still
MATCH with native `/`**.

On the 39 nonmatching `ee_div_s` units, I replaced `ee_div_s(a, b)` with `((a) / (b))` in scratch copies only:

| Unit | before | after |
|---|---:|---:|
| base_field_calc | 4 | **0** |
| CollisionDetectCobjCameraTrans | 16 | **0** |
| OptionEditAnime | 12 | **0** |
| kf_tan (`__kernel_tanf`) | 31 | **0** |
| SetRootMotion | 44 | 1 |
| run_frame_motion | 44 | 1 |
| check_circle_line | 4 | 2 |
| GetRootTrans | 158 | 124 |
| SetBoundingBox | 30 | 10 |
| DeadOfView_Target, with the swap assembler | 10 | **0** |

Worse: swing_object 93→122, _EventCatapultExec 175→207, draw_sheet_light 620→632. Their sources were tuned around the asm.

Separately, result_refrection, which already uses a native `/`, goes 2→**0** on divnop.

## Class S / swap assembler (third target)

Every 2.9-ee gas has, in `append_insn`'s list of reasons not to swap a branch with the previous insn,
`|| (prev_pinfo && INSN_SYNC))`. With `&&` instead of `&`, it refuses to swap after any real instruction.

- `11-gas-swap-sync-test.patch` changes it to `&`. Everything else is the 991111-01/991111a gas: short-loop padding in
  reorder and noreorder sections (no 2.10 error), and the c.cond→bc1 hazard NOP.
- **Regression:** 874 of 885 exact units in main (all TUs) still MATCH when only the assembler is switched. That includes the
  2.10-ee-001003-1 units.
  - Failures: SearchHorse, MoveRearOfTarget and ef_fmod. All three use `ee_div_s`, and all three MATCH on divnop + `/` + swap.
  - Also failing: sceVu0Normalize, _sceVu0ecossin, _copyRefImage, _copyAddRefImage, dp-bit, fp-bit, dtoa, calloc_r. These
    keep their current assembler.
- **New MATCH with only `--assembler-version 2.9-ee-991111-01-swap`** (out of 538 nonmatching units tried):

| Unit | before |
|---|---:|
| ncmd_prechk | 12 |
| scmd_prechk | 12 |
| kputchar | 8 |
| sceSifSetRpcQueue | 8 |
| sceSifRegisterRpc | 8 |
| _doCSC2 | 26 |
| PlayBackDataOfView | 8 |
| Mc2InitData | 8 |
| init_thunder | 4 |
| set_next_motion | 8 |
| result_refrection | 2 |
| rotate_to_target_cavarly | 16 |

- **Improved:** DeadOfView_Target 10→2 (→0 with divnop + `/`), MusouMCardGameStartKakunin 30→18, LevelContOfView 66→51
  (→44 with divnop), MMcChDirSub 149→73, CheckInCobj 419→368, set_motion 212→205, and others.

## Recommended sidecar changes (for the owners; nothing here edits other agents' units)

- **B TUs:** switch to `--compiler-version 2.9-ee-990721-shortloop --assembler-version 2.9-ee-991111a`.
  - InitLocalLight, EraseLocalLight, InitItemResult, InitArrow, SetLocalLight, release_chara_data and set_situation_minimap
    become exact with no source change.
  - InitWeaponTexture/2 and get_lw become exact with the for-header rewrites above.
  - Exact B-TU units may move too (all 14 verified). Keep InitDispList/InitDispData on 990721.
- **`ee_div_s` units:** where the TU's other units allow it, use `--compiler-version 2.9-ee-990721-divnop` and native `/`.
  Matches: base_field_calc, CollisionDetectCobjCameraTrans, OptionEditAnime, kf_tan, plus result_refrection.
- **Swap-assembler units:** the 12 units listed above take `--assembler-version 2.9-ee-991111-01-swap`, and DeadOfView_Target
  takes it together with divnop + `/`.

## Commands

```sh
tools/ee-gcc-src/build_variant.sh <src-2.9-ee-990721> <out> plain|divs|shortloop
tools/ee-gcc-src/build_gas.sh <src-2.9-ee-991111-01> <out> swapfix
python3 tests/test_rebuilt_profiles.py        # probes + pin refusal
python3 tools/ee-gcc-src/verify/cc1cmp.py REF_CC1 CAND_CC1 OUT [--ref-native] SIDECAR...    # .s equality
python3 tools/ee-gcc-src/verify/ascmp.py REF_AS CAND_AS OUT [-G N] S...                    # object equality
python3 tools/ee-gcc-src/verify/proftest.py OUT [--cv X] [--av Y] [--only-exact] SIDECAR...  # compile.py + diff.py scores
```
