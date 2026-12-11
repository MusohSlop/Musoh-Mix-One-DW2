# Toolchain reconstruction: classes B (short loops), S (branch swap) and the div.s prefix

Date: 2026-11-13. Branch `tool/toolchain-b`; the C++ frontends were added on `tool/toolchain-cxx` (see [C++](#c-cc1plus)). Defaults are unchanged. Every new profile is opt-in and pinned by SHA-256.
Sources, patches, build commands and hashes are in `tools/ee-gcc-variants/PROVENANCE-990721-rebuilt.json`.
The scripts and patches are in `tools/ee-gcc-src/`. The binaries live in `tools/ee-gcc-variants/<variant>/` (gitignored like
the other variants).

## Summary

| Profile | What it is | Closes |
|---|---|---|
| `--compiler-version 2.9-ee-990721-divnop` | 990721 cc1 (and, with `--language c++`, cc1plus) rebuilt from source. The 4 SF `div.s`/`sqrt.s`/`rsqrt.s` templates are taken verbatim from 991111-01 (`nop; nop; div.s`, length 3) | `ee_div_s` blockers: native `/` gives a real insn with latency and normal delay-slot use |
| `--compiler-version 2.9-ee-990721-shortloop` | divnop (cc1 and cc1plus) plus R5900 short-loop padding before sched1 (reconstructed pass) | class B |
| `--assembler-version 2.9-ee-991111-01-swap` | 991111-01 gas rebuilt from source with a one-character fix that turns its reorder-mode branch swap back on | class S, the "2.10 swap + 991111a short-loop padding + FP-compare hazard NOP" gap |

| Executable | SHA-256 |
|---|---|
| `ee-gcc2.9-990721-divnop/lib/gcc-lib/ee/2.9-ee-990721/cc1` | `b25eef592df5b9b13009d34263f629cc866d923503edd87b28b110d4e6bd00af` |
| `ee-gcc2.9-990721-shortloop/lib/gcc-lib/ee/2.9-ee-990721/cc1` | `66fa59e1f1e833135b96244979967bd69347e91c6949e7419674aa0887482304` |
| `ee-gcc2.9-991111-01-swap/ee/bin/as` | `763870773ae611bcb60110bc4508078a9bce0c5eeb00a8883d7c4f4b581dbff7` |
| `ee-gcc2.9-990721-rebuilt/.../cc1` (oracle only, not exposed) | `eef26505961273ff6b6f3493fa01930fda722a297a94e309457402ed00c0ffeb` |
| `ee-gcc2.9-990721-divnop/lib/gcc-lib/ee/2.9-ee-990721/cc1plus` | `9e95295a9fa9b6aab8bdf172cce0b5afbf3ad1f9f1e2d9f5c848c607a7a32fa3` |
| `ee-gcc2.9-990721-shortloop/lib/gcc-lib/ee/2.9-ee-990721/cc1plus` | `5675451933a52e975cc59286d4ad5b46eaee455f2cae1b741cc9833f31aae000` |
| `ee-gcc2.9-990721-rebuilt/.../cc1plus` (oracle only, not exposed) | `54b666b1915707d0570ad2b2d22caa6ef8cb1fd45905ab1960de7e9779ca8de9` |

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

## C++ (cc1plus)

The same tree, configure and patches build cc1plus (`build_variant.sh SRC OUT VARIANT "cc1 cc1plus"`). `cp/parse.c` is
generated by the tree's bison 1.x (36 shift/reduce and 42 reduce/reduce conflicts, which is what `cp/Makefile` expects).
cc1 is unchanged: same pinned hashes.

### One host-behaviour patch: `04-host-typeid-nonnull.patch`

The first plain cc1plus differed from the preserved one on one exact unit, `exception` (306): two label numbers in
`what__C9exception`. The cause is `build_x_typeid` in `cp/rtti.c`. Its local `int nonnull` is never initialized, and
`resolves_to_fixed_type_p` only ever sets it to 1. When the read value is 0, `typeid (*p)` gets a `p ? ... :
__throw_bad_typeid ()` guard.

- The preserved 990721, 991111 and 991111-01 cc1plus were built with host GNU C 2.7.2.3. Their disassembly has the same
  uninitialized `-4(%ebp)` read. In practice all three build no guard: no `__throw_bad_typeid` in six `typeid` contexts I
  probed (`*this`, a parameter, a loop, `==`, a reference).
- The modern host build read 0, so it added the guard.
- The patch initializes the variable to 1, which matches the original behaviour. It touches only `cp/rtti.c`, so cc1 does not
  change.

`exception.cpp` already writes this guard out by hand ("the preserved 2.9-ee frontends predate that guard"). The comment
there is right about the result; the cause is this uninitialized read, not an older source.

### Fidelity

I compared the plain rebuilt cc1plus with the preserved 990721 cc1plus (`cc1cmp.py --lang c++`, main at `6f52fdf0`). In
the comparison, the 6 random characters at the end of `_GLOBAL_$F$` EH-table names are masked; they differ even between two
runs of the same binary.

- **All 83 C++ sidecars,** each with its own flags: 80 give byte-identical `.s` (22 exact, 58 nonmatching).
  - The other 3 are vu0LoadMatrix__16CCollisionObject and the two CEuler*Interaction::Calculate. These sit on 991111, and
    both binaries hit the same ICE on them (`emit_move_insn`).
  - The two ICE messages differ only in their `__FILE__` prefix: `../../src/gcc` in the preserved binary, `../src/gcc` in
    ours.
- **All 127 `.cpp` files without a sidecar** (legacy and library; `-O2 -G 8 -fno-exceptions`): 127 identical.
- **Every `.cpp` again at `-O2 -G 0`** with exceptions on (210 files): 196 identical, 14 the same ICE in both.

**divnop vs plain cc1plus:** `.s` changes in 13 of the 83 sidecars, and only where there is a native float divide or sqrt.
None of them is an exact 990721 unit. The 2 exact units that change, CorrectScale and CreateFixedNormalInteraction, are
built on 991111-01, which already has the `nop; nop` prefix. Both still MATCH on divnop.

The build-id note is the only part of the executables that depends on the build directory (see `build_variant.sh`). A fresh
build of divs elsewhere gave identical cc1 and cc1plus once `.note.gnu.build-id` was removed.

### C++ test set (main `6f52fdf0`, `proftest.py`, diff.py score; the sidecar profile with only the frontend swapped)

| Unit | own profile | divnop | divnop + swap as |
|---|---:|---:|---:|
| **Calculate__28CEulerFixedNormalInteractionR14CEulerClothObj** (991111-01) | 34 | **0** | **0** |
| MakeLocusPacket | 247 | 211 | 211 |
| Update (112) | 452 | 428 | 428 |
| InitGraphics__16_GLOBAL_$N$g_padbib | 234 | 226 | 226 |
| SetAutomaticLightInfo | 1564 | 1558 | 1558 |
| Update__13CBaseModelObj | 297 | 293 | 293 |
| Init__8CScene02 | 1044 | 1042 | 1042 |
| Create__10CBaseSceness (still `ee_div_s`) | 16 | 14 | 16 |
| g_FeedBackPCRTC__Fi | 257 | 257 | 245 |
| AddChunk__9CModelObj... | 1180 | 1180 | 1182 |
| worse: AddTextureFromDIB | 835 | 894 | 844 |
| worse: RenderTriangle3 (991111-01) | 2086 | 2104 | 2104 |
| worse: ScissorTriangle (991111-01) | 1033 | 1137 | 1137 |

- **Exact units:** all 22 exact C++ units that compile on 990721 still MATCH on divnop, under either assembler.
- **Shortloop:** C++ is not class B. On `-shortloop`, 9 exact units break (exception, the four `__builtin_*` units,
  `Open__Q22FU5CFilePCc`, SelectUseData, Init__8CScene06, Cut3Change__8CScene07). The profile exists only for completeness.

### `ee_div_s` → native `/` (scratch copies only: `#define ee_div_s(a, b) ((a) / (b))` after the include)

| Unit | own profile, `ee_div_s` | 990721, `/` | divnop, `/` | divnop + swap, `/` |
|---|---:|---:|---:|---:|
| Create__10CBaseSceness | 16 | 38 | **0** | **0** |
| DisplayDebugInfo__16_GLOBAL_$N$g_padv (as 2.10-ee-001003-1) | 4 | 19 | **0** | **0** |
| Init__8CScene01RC13_SOpeningInfo | 115 | 72 | 56 | 56 |
| CreateFlagData__10CClothDataiiffib | 887 | 879 | 808 | 808 |
| SetRowColumn__11CPlaneData2iiff | 154 | 149 | 149 | 149 |
| Init__8CScene10RC13_SOpeningInfo | 497 | 501 | 497 | 497 |

`tools/check.py` prints MATCH (exit 0) for the three new matches: Calculate__28CEulerFixedNormalInteraction on divnop with
as 991111-01 or 991111a, and Create__10CBaseSceness and DisplayDebugInfo on divnop with `/`, under their own assembler and
under the swap assembler.

### Recommended C++ sidecar/source changes (for the owners)

- **Calculate__28CEulerFixedNormalInteractionR14CEulerClothObj (146):** `--compiler-version 2.9-ee-990721-divnop` instead
  of 2.9-ee-991111-01. Source unchanged: 34 → MATCH. Its TU mate CreateFixedNormalInteraction (exact, 991111-01) can move
  too, and so can CorrectScale (141, exact). Both still MATCH.
- **Create__10CBaseSceness (082):** divnop, and in `CLightManager()` replace `ee_div_s(g_fPI,6.0f)` and
  `ee_div_s(g_fPI,3.0f)` with `g_fPI/6.0f` and `g_fPI/3.0f`. 16 → MATCH.
- **DisplayDebugInfo__16_GLOBAL_$N$g_padv (135):** divnop, keeping as 2.10-ee-001003-1, and case 25 becomes
  `(double)(..fov*180.0f/g_fPI)`. 4 → MATCH.
- **Init__8CScene01 (108):** divnop with `/`, 115 → 56. **CreateFlagData (141):** divnop with `/`, 887 → 808. Both are
  improvements to take. SetRowColumn gets 149 with `/` on either frontend, so there is no reason to move it. Init__8CScene10:
  no gain.
- **Native-`/` units with no source change:** MakeLocusPacket, Update (112), InitGraphics, SetAutomaticLightInfo,
  Update__13CBaseModelObj and Init__8CScene02 improve on divnop. g_FeedBackPCRTC improves only with the swap assembler.
- **Keep as they are:** RenderTriangle3 and ScissorTriangle stay on 991111-01, AddTextureFromDIB stays on 990721, and the
  three 991111-only units stay on 991111 (990721 ICEs on them).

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
tools/ee-gcc-src/build_variant.sh <src-2.9-ee-990721> <out> plain|divs|shortloop ["cc1 cc1plus"]
tools/ee-gcc-src/build_gas.sh <src-2.9-ee-991111-01> <out> swapfix
python3 tests/test_rebuilt_profiles.py        # probes + pin refusal
python3 tools/ee-gcc-src/verify/cc1cmp.py REF_CC1 CAND_CC1 OUT [--ref-native] [--lang c++] SIDECAR|SRC...  # .s equality
python3 tools/ee-gcc-src/verify/ascmp.py REF_AS CAND_AS OUT [-G N] S...                    # object equality
python3 tools/ee-gcc-src/verify/proftest.py OUT [--cv X] [--av Y] [--only-exact] SIDECAR...  # compile.py + diff.py scores
```

## Call-loop recount after register allocation

The opt-in `2.9-ee-990721-shortloop-recount` profile applies `05-shortloop-recount.patch` after the established short-loop patch. The early pass counts the argument move in `FreeSelectCharaModels` before reload folds it into the pointer load. Recounting call loops after reload and before final scheduling places one padding instruction at the loop continuation. The unchanged 991111a assembler emits the original 112 bytes.

The exact `release_chara_data` loop retains its argument move, so it keeps its original padding. All 19 exact C controls pinned to the earlier short-loop profile also match with the recount. Only `FreeSelectCharaModels` selects the new profile in the checkpoint. Both packaged frontends reproduced from the tracked build recipe with the build ID excluded. The archive and executable hashes are recorded in `tools/ee-gcc-variants/PROVENANCE-990721-rebuilt.json`.

## Inherited-store deletion rule (newlib)

The opt-in `2.9-ee-990721-olddor` profile applies `07-reload-olddor.patch` to the plain 990721 tree. In `_vfprintf_r` the original keeps one dead store, `sw s7,528(sp)` (`realsz = size`, the first half of `realsz = dprec > size ? dprec : size`). The 990721 build deletes it in `emit_reload_insns`, at the test that follows input reloading ("if we are reloading a register that was recently stored in with an output-reload"). The conditional move's input reload of `realsz` inherits `s7`, the register the optional output reload of `realsz = size` recorded in `spill_reg_store`, so `delete_output_reload` removes the store. Every source form of the max reaches the same RTL.

The patch adds one condition at that site: the inheriting reload register must be a spill register (`spill_reg_order >= 0`), as in the older reload code. A non-spill copy keeps the earlier store. With it `_vfprintf_r` matches all 5,536 bytes, and the other five exact functions of the vfprintf TU (`__sprint`, `__sbprintf`, `vfprintf`, `cvt`, `exponent`) stay MATCH, so the whole TU selects the profile. Of the 173 nonmatching 990721 C units, only `_vfprintf_r` changes score under it. The patch is a reconstruction from the original bytes, not a historical source. Both frontends were built from the tracked recipe (`build_variant.sh ... olddor "cc1 cc1plus"`); hashes are in `tools/ee-gcc-variants/PROVENANCE-990721-rebuilt.json`. Daniel approved pinning it (11-19 12:45Z).

## Combined in-out reload store rule (08)

`08-reload-inout.patch` (applied after 07) closes the two other paths by which `emit_reload_insns` deletes an earlier output-reload store. The original keeps the store in both. In `decBs0` the constant `0x344600` is split into `lui v0,0x34` and `ori v0,v0,0x4600` before reload, and its pseudo is spilled, so each half is stored to `24(sp)`. The original keeps both stores (`sw v0,24(sp)` after the `lui` and again in the branch slot after the `ori`). The 990721 build deletes the first one twice over:

- At the inheritance test after input reloading, for the `ori`'s combined input-output reload (`reload_in == reload_out`), which inherits `v0`. 07 does not stop this, because `v0` is a spill register.
- At the "eliminate a previous store" test, for the output half that `combine_reloads` leaves behind. That half has `reload_out` cleared but still holds `reload_out_reg`.

08 adds `! (reload_in[j] != 0 && reload_in[j] == reload_out[j])` to the first test and `reload_out[j] != 0` to the second. `draw_sheet` (the "double spill store of mask" blocker) is the same case.

Evidence. An instrumented cc1 (07 plus trace switches) compiled all 1,414 units on the 990721, -divnop and -olddor profiles and logged every `delete_output_reload` that removes a store. Exact functions have exactly one such deletion between them: `_vfprintf_r`'s input-only, spill-register one (insn 3697), which neither patch touches. So 07 and 08 cannot change any exact 990721-family function, and every 990721 or -divnop TU can move to -olddor or -divnop-olddor with its exact units unchanged. The two cases 08 blocks occur only in nonmatching functions.

Results:

| Function | Profile | Before | With 08 |
|---|---|---|---|
| `decBs0` | -olddor | 14 | exact (all 25 units of 254_videodec MATCH) |
| `draw_sheet` | -divnop-olddor | 30 (allowed profile) | exact (all 21 exact 029_effect units stay MATCH) |
| `dprint` | -olddor | 10 | 2 |
| `RenderTriangleScissor` | -olddor | 190 | 181, same size |
| `init_farscene` | -olddor | 382 | 368, same size |
| `draw_sheet2D` | -divnop-olddor | 38 | 54 (it spills a constant the original rematerializes) |

Disabling every deletion instead of applying 08 scores `RenderTriangleScissor` 189, so its other two deletions are real. The olddor profile now builds 07 and 08 (`build_variant.sh ... olddor`), and `-divnop-olddor` adds 02 (`... divs-olddor`). The vfprintf TU stays MATCH under the new olddor. This is a reconstruction from the original bytes, not a historical source. Daniel chose this option (thread, 11-19 16:50Z).

## Equivalent-register input reload rule (11)

`11-reload-equiv-output.patch` (applied after 07 and 08) changes the `find_equiv_reg` path of `choose_reload_regs`. In `__ieee754_powf`, `t1` lives in `a0` and has just been copied back there from `$f0` (`mfc1 a0,$f0`). The next use, `mul.s $f0,$f13,$f0` (insn 1403), needs `t1` in an FP register. The 990721 build finds `$f0` already holding it and marks the input reload inherited, with no load. That leaves the copy-back dead, so flow2 deletes it. The original emits the load from `a0`; the 991111-01 compiler's flow2 dump shows it as insn 1747. That keeps `a0` live and the `mfc1`.

Patch 11 keeps the register choice but leaves the reload uninherited when the equivalent register is also the hard register the insn's own `single_set` destination lands in. `__ieee754_powf` (TU 272_ef_pow, one unit) then matches under `-divnop-olddor`.

A trial cc1 that logs every place the rule fires compiled all 1,421 units on the 990721, -divnop, -olddor and -divnop-olddor profiles. It fires in 4: `_getAllRefs` (exact, identical output), `draw_sheet2D`, `OpenGobjectFile` and `__ieee754_powf`. All 51 units already on -olddor or -divnop-olddor (the vfprintf TU, 254_videodec and 029_effect) produce identical `.s` with and without 11. The olddor profile now builds 07, 08 and 11; -divnop-olddor adds 02. This is a reconstruction from the original bytes, not a historical source; main requested it as tool lane under Daniel's standing approval (decision 9).

## Output-register inheritance rule (12)

`12-reload-output-inherit.patch` (applied after 07, 08 and 11) covers the case 11 handles, but in the `reg_last_reload_reg` path of `choose_reload_regs`. In the Sobject arm of `OpenGobjectFile`, the spilled `sno` (152(sp)) is read by three insns: the `sh`, the `slti` and the `addu`. The original reloads it fresh for each: `lw v1`, `lw a0`, `lw a0`. The 990721 build lets the `slti` inherit `v1`, which the `sh`'s reload left holding `sno`, even though `v1` is the `slti`'s own output.

Patch 12 refuses that inheritance when the register is the insn's own `single_set` destination, so the reload gets a fresh register (`a0`). It also leaves that fresh reload unrecorded, so the `addu` reloads again as in the original. `OpenGobjectFile` (030_gobcon, on -divnop-olddor) then matches.

A trial cc1 with the rule behind a switch compiled all 1,426 990721-family units. The rule fires in 17. The 7 exact ones among them (SetULine, KPutsMain, StageClear, MakeLocusPacket, CScene09::Init, qsort, dtoa) compile identically, and all 55 exact units on -olddor and -divnop-olddor give identical `.s`. Among the nonmatching hits, KCNT_DrawCombo narrows (417 to 385 on the family). init_farscene would widen, but it is on plain 990721 and is unaffected. olddor now builds 07, 08, 11 and 12; -divnop-olddor adds 02. This is a reconstruction, requested by main as tool lane under decision 9.

## Constant-input recording rule (13)

`13-reload-output-inherit-const.patch` (applied after 12) narrows patch 12's second half. Patch 12 refuses `reg_last_reload_reg` inheritance of a register that is the insn's own output and leaves the fresh input reload unrecorded, which `OpenGobjectFile` needs (its spilled `sno` is reloaded again for the `addu`). In `init_farscene` the original refuses the same inheritance at the bottom base (`a0 = Fscenes+16 + 544` does not inherit `a0`) but records the fresh `v1` reload of the constant, and the corner base reuses it (`addiu v0,v1,448`). Under 12 alone ours rematerializes `lui/addiu t4` there (+8 B) and the sky_col reloads rotate.

Patch 13 keeps recording the fresh reload when its input is a constant or a pseudo with a `reg_equiv_constant`. `init_farscene` (052_farscene) then matches on -olddor, and its exact sibling `calcOffsetFScene` stays MATCH there.

A trial cc1 with the rule behind a switch compiled all 1,428 990721-family units. The constant case occurs in 5: SetULine and KPutsMain (both exact and unchanged), init_farscene, Bri_init (2950, unchanged) and KCNT_DrawCombo (385 to 384 on the family). All 57 units on -olddor and -divnop-olddor give identical `.s` with the rebuilt binaries, OpenGobjectFile included. olddor now builds 07, 08, 11, 12 and 13; -divnop-olddor adds 02. This is a reconstruction, under decision 9.

## Dead equivalent register rule (14)

In `KPutsVifTrans` (044_kanji) the second loop's base `kc+0x10000` has no hard register. `find_equiv_reg` finds `s0`, which an earlier insn set to the same constant (its REG_EQUIV) and which is dead by then; the 13 builds inherit it and emit no load. The original also uses `s0` but emits `lui`/`addiu` into it.

`14-reload-equiv-dead.patch` (applied after 13) extends patch 11: an equivalent register that is neither live before the insn nor a spill register stays the reload register, but the input reload is emitted. `KPutsVifTrans` then matches from plain C on -divnop-olddor with 991111-01-swap.

Swept 11-25 with the rebuilt stripped binaries (`dw2-rebuilt-toolchain-olddor-14.tar.gz`, `dw2-rebuilt-toolchain-divnop-olddor-14.tar.gz`): all 1,480 990721-family units, C and C++, each on -divnop-olddor (or -olddor for its own units), 13 against 14. Every exact unit gives identical `.s`; the only change is KPutsVifTrans. A broader rule (every dead equivalent register, replacing 11) also keeps every exact unit but widens nonmatching CollideWithParticle 50 to 64, so it was not chosen. This is a reconstruction, under decision 9.

## Historical reload fix of 4 November 1999 (15)

`15-reload-reg-used.patch` is a historical fix, not a reconstruction. GCC's ChangeLog entry is "Thu Nov  4 15:52:35 1999  Andrew Haley  * reload1.c (reload_reg_free_for_value_p): Don't use a register that is in reload_reg_used." The hunk is verbatim from tag `src-2.9-ee-991111-01`, whose `gcc/reload1.c` differs from 990721's by that insertion only. The profile `2.9-ee-990721-divnop-1104` (`build_variant.sh ... divs-1104`) is pristine 990721 plus 02 and 15, without 07, 08 and 11 to 14.

It replaces the reconstructed rules 07, 08 and 11 to 14. Checked 11-25 with the final binaries (cc1 `a83855ee`, cc1plus `d7db602a`):

| Check | Result |
| --- | --- |
| 444 exact sidecar units on -olddor (29) or -divnop-olddor (415), own assembler and every own flag, compiler swapped to -divnop-1104 | 444 of 444 MATCH |
| The same units on -divnop (02 only) | 11 fail: dprint, draw_sheet, OpenGobjectFile, KPutsVifTrans, init_farscene, Bri_main, RenderTriangleScissor, AddChunkShadowPacket, decBs0, __ieee754_powf, _vfprintf_r |
| 1,529 exact units with 991111-01-swap | 1,468 MATCH on -divnop-1104 and the same 1,468 on -divnop-olddor (run on the earlier build, same code) |
| `.s` sweep of 1,527 units by the toolchain thread | 0 differ from -divnop-olddor |
| `AddStripSpr` plain source, 098_feffect | MATCH on -divnop-1104, mismatch on -divnop-olddor and -divnop |

Full proof of 856eb19c, which also moves the 26 exact units of 098_feffect to the profile: 3,685 exact, 0 failed claims, none lost (pinned 21:41Z, merge 87fbecc3).

Bulk move, full proof of b0b9f8fc: all 431 sidecars on -olddor and -divnop-olddor (422 exact, 9 open) moved to -divnop-1104, own assembler and flags kept: 3,691 exact (3,028 + 458 + 205), 0 failed claims, none lost (merge ac4a92d9, proof base 280e9d34). No sidecar uses 07, 08 or 11 to 14 any more. Their binaries and archives stay for the record. The 13 open rows score the same on -divnop-olddor and -divnop-1104 (local-runtime/pin15/open15.tsv).

## Empty-template asm after reload (16, 16b)

`16-sched-empty-asm.patch` and `16b-sched2-delete-empty-asm.patch` are reconstructions for the decomp, not historical sources (decision 10, 11-26). They serve the zero-byte `__asm__("" : ...)` FAKEMATCH device that `gate.py` accepts since 11-26 01:15Z: such an asm emits nothing, but on stock 990721 it stays in sched2, takes one of the R5900's two issue slots per cycle (mips.h defines no `MD_SCHED_VARIABLE_ISSUE`) and keeps its dependences. Both patches add `dw2_empty_asm_p` to `haifa-sched.c` (an `ASM_INPUT ""`, or an `ASM_OPERANDS` with template `""` alone or inside a `SET` or `PARALLEL`).

| Profile | Build variant | Patches | Effect after reload |
| --- | --- | --- | --- |
| `2.9-ee-990721-divnop-1104-easm` | `divs-1104-easm` | 02, 15, 16 | an empty asm takes no sched2 issue slot (its dependences stay) |
| `2.9-ee-990721-divnop-1104-easmdel` | `divs-1104-easmdel` | 02, 15, 16, 16b | every empty asm becomes a deleted note at the start of sched2, and sched1's LOG_LINKS to it are dropped, so it orders only the passes before reload |

Neither changes a function without an empty-template asm. No unit on main contains one (11-26). Full proof of 9d51bab6: 3,700 exact (3,036 + 459 + 205), 0 failed claims, none lost (refresh a157e475, merge ec30fb30, proof base a157e475). Checked 11-26 with the final stripped binaries (easm cc1 `a29f16b2`, cc1plus `d0ff6b85`; easmdel cc1 `301d5d10`, cc1plus `83dd0738`):

| Check | Result |
| --- | --- |
| 457 exact sidecar units on -divnop-1104 (C and C++), own assembler and flags, compiler swapped | 457 of 457 MATCH on -easm, 457 of 457 on -easmdel |
| s3's SetGraphicMode draft asm52 (memory-clobber empty asm) | 52 on -divnop-1104, 76 on -easm, 46 on -easmdel |
| s3's SetGraphicMode drafts asm58 / mka97 | 58 / 97 on -divnop-1104, 72 / 94 on -easm, 72 / 88 on -easmdel |
| s3's OMakeMsgVifgt draft asm12 | 12 on all three |

`gate.py` counts both profiles as their `-divnop-1104` sibling for the same-file profile rule. Archives `dw2-rebuilt-toolchain-divnop-1104-easm.tar.gz` (`5b327743`) and `dw2-rebuilt-toolchain-divnop-1104-easmdel.tar.gz` (`43f61a2d`), hashes in `tools/ee-gcc-variants/PROVENANCE-990721-rebuilt.json`; `docs/local/restore_runtime.sh` extracts both.

### 17b: a glued asm is never dead (11-26 05:40Z, s3 r50 request)

Both eglue profiles also apply `17b-flow-keep-glued-asm.patch` (flow.c): `record_volatile_insns` marks an asm of the kind 17 glues (non-volatile, empty template, register operands, each output also an input; pseudos before reload) as volatile for life analysis, so flow (before combine) and flow2 (after reload) never delete it as dead, even when its outputs are unused afterwards. Nothing else changes. Rebuilt in guest dw2-cache/main/rt16/b17_eglue*, stripped in rt17b: eglue cc1 `6d8d86ff`, cc1plus `4d286a62`; eglue-easm cc1 `a5a7e774`, cc1plus `b28793cc`. Archives `dw2-rebuilt-toolchain-divnop-1104-eglue-17b.tar.gz` (`c89bd309`) and `-eglue-easm-17b.tar.gz` (`3bcaef6a`); the v2 binaries are kept in guest dw2-cache/main/rt17v2-old, their archives stay in handoff-147/downloads.

| Check | Result |
| --- | --- |
| 457 exact sidecar units on -divnop-1104, compiler swapped | 457 of 457 MATCH on -eglue and on -eglue-easm |
| s3's eg36 draft (asm after the frame1 store, output live) | 36 on both, unchanged |
| eg36 plus `__asm__("" : "+r"(frame));` after the disp[1] DH store | the asm is kept (two #APP pairs), score 133 on both: frame takes v0 and hs v1 (local-alloc order changes) |
| Full proof of 5188fe9d | 3,700 exact (3,036 + 459 + 205), 0 failed claims; refresh 40d7e84d, merge ce1f3ad3 |

## Empty-template asm glued in sched1 (17)

`17-sched1-glue-empty-asm.patch` is a reconstruction for the decomp, not a historical source (decision 10, 11-26, s3's request r48). Patch 16 changes what such an asm does after reload; 17 changes sched1. On stock 990721 a `__asm__("" : "+r"(x))` orders sched1 too (every reader and writer of `x` keeps its side), so a device that gives sched2 the dependence the original needs also moves sched1's order. With 17, before reload a non-volatile asm with an empty template whose operands are pseudo registers, each output also being an input, takes no part in sched1 except for the dependences that keep its operands' values valid:

- `schedule_region` moves it in front of the insn before it (P, line notes skipped) and sets `SCHED_GROUP_P (P)`, so P alone carries hazards, cost and priority, and the two move as one; after the region the asm goes back right after P.
- `sched_analyze` records only its register dependences on P: P follows the setters of the asm's operands, and the asm counts as a use of each operand, so a later setter follows P. Readers of the operands move freely across it (the empty template leaves their value unchanged).
- Its LOG_LINKS and the links to it are dropped. Flow's links to it are forward links once readers cross it, and sched2 (which keeps sched1's LOG_LINKS) then had a dependence cycle: the first build (04:28Z, `d7dfb0be`) died in `priority ()` with a stack overflow, reported as SIGSEGV under compile.py.
- Death notes are rebuilt for the new order. Their number may change when readers cross the asm (it both reads and sets its operand, so it never takes a REG_DEAD note), so the `dead_notes` conservation aborts are skipped in such a region, `REG_N_DEATHS` is kept exact for pseudos, and the asm gets a REG_UNUSED note for each output not live after it. The first build aborted on the `dead_notes != 0` check for five of s3's placements.

After reload the asm is an ordinary insn again, with its dependences on the final order.

| Profile | Build variant | Patches | Effect |
| --- | --- | --- | --- |
| `2.9-ee-990721-divnop-1104-eglue` | `divs-1104-eglue` | 02, 15, 17 | as above; after reload stock (dependences and an issue slot) |
| `2.9-ee-990721-divnop-1104-eglue-easm` | `divs-1104-eglue-easm` | 02, 15, 16, 17 | as above; after reload 16's rule (dependences, no issue slot) |

Neither changes a function without such an asm. Checked 11-26 with the final stripped binaries (eglue cc1 `392f22c3`, cc1plus `56e46967`; eglue-easm cc1 `4c668b8c`, cc1plus `2194809d`):

| Check | Result |
| --- | --- |
| 457 exact sidecar units on -divnop-1104 (C and C++), own assembler and flags, compiler swapped | 457 of 457 MATCH (score 0) on -eglue, 457 of 457 on -eglue-easm |
| s3's SetGraphicMode bf42 draft, `__asm__("" : "+r"(frame));` after some of lines 47-51 (16 placements) | all compile (v1: 5 aborts, 9 SIGSEGV); best 36 (after 47, and after 47 + 51) against 42 without the asm, same on both profiles |

`gate.py` counts both profiles as their `-divnop-1104` sibling for the same-file profile rule. Archives `dw2-rebuilt-toolchain-divnop-1104-eglue.tar.gz` (`dd628ba9`) and `dw2-rebuilt-toolchain-divnop-1104-eglue-easm.tar.gz` (`9606159f`), hashes in `tools/ee-gcc-variants/PROVENANCE-990721-rebuilt.json`; `docs/local/restore_runtime.sh` extracts both.

### 17c: glued asms taken out of sched1 (11-26 06:20Z, s3 r52 request)

`17c-sched1-detach-glued-asm.patch` (haifa-sched.c, on top of 17 and 17b) is a reconstruction for the decomp, not a historical source (decision 10). On -eglue a glued asm still shapes sched1 through the insn it is glued to: that insn loses the asm's operand deaths, so its register weight in `rank_for_schedule` changes, and it takes the asm's operand dependences. s3's SetGraphicMode eg34 draft with a second `__asm__("" : "+r"(frame));` after the disp[1] DH store (frame's last use) scored 76 on -eglue because sd64 lost frame's REG_DEAD note and fell to the end of sched1. With 17c, before reload such an asm (17's kind: non-volatile, empty template, pseudo operands, each output also an input) is taken out of the insn chain for sched1 when it can be:

- The insn before it (P, line notes skipped) is an ordinary insn (not a USE or CLOBBER) or a call of the same block, not in a sched group and not itself such an asm.
- Each register the asm kills (REG_DEAD or REG_UNUSED) is read, and not set, by an earlier insn of the block; the latest such insn takes the death as a REG_DEAD note, as flow would give it without the asm. Otherwise the asm is glued as on -eglue.
- sched1 sees neither the asm nor any dependence on it. P alone stays after the setters of the asm's operands (so that the asm reads valid values once it is back); flow's LOG_LINKS from and to the asm are dropped.
- After the region every such asm goes back right after P (latest first, so asms after the same insn keep their order), and death notes are rebuilt for the new order as for 17, with `REG_N_DEATHS` kept exact (the asm's REG_UNUSED notes count again). Local and global allocation, reload and sched2 see it there; after reload it is an ordinary insn.

| Profile | Build variant | Patches | Effect |
| --- | --- | --- | --- |
| `2.9-ee-990721-divnop-1104-edetach` | `divs-1104-edetach` | 02, 15, 17, 17b, 17c | as above; after reload stock (dependences and an issue slot) |
| `2.9-ee-990721-divnop-1104-edetach-easm` | `divs-1104-edetach-easm` | 02, 15, 16, 17, 17b, 17c | as above; after reload 16's rule (dependences, no issue slot) |

Built in guest dw2-cache/main/rt18/b_edetach and b_edetach-easm (build_variant.sh with make -j6; gcc/ needed one resumed make after a parallel-make race on insn-flags.h), stripped: edetach cc1 `ecb76a8b`, cc1plus `bab7171a`; edetach-easm cc1 `a37a53fe`, cc1plus `b70b0298` (archives `dw2-rebuilt-toolchain-divnop-1104-edetach.tar.gz` `8f18be51`, `-edetach-easm.tar.gz` `298475e3`, in handoff-147/downloads). Pinned 06:07Z, replaced by the 17c + 17d build below. `gate.py` counts both as their -divnop-1104 sibling.

| Check | Result |
| --- | --- |
| 457 exact sidecar units on -divnop-1104 (C and C++), own assembler and flags, compiler swapped | 457 of 457 MATCH on -edetach and on -edetach-easm |
| s3's eg34 draft (notes_s3_setgraphicmode_eg34.c.txt, s3 d94a2177) | 34 on -eglue and -edetach, 36 on -eglue-easm and -edetach-easm (unchanged) |
| eg34 plus `__asm__("" : "+r"(frame)); /* FAKEMATCH */` after the disp[1] DH store | 76 on -eglue, 80 on -eglue-easm, **11 on -edetach**, 21 on -edetach-easm (three #APP pairs, all kept). Left on -edetach: t0/t1 swapped between `height - 1` (0x158-0x180) and the `ld 224(v1)` chain (0x19c-0x1ec), and the `or a0,a0,t1` at 0x1bc issued one slot early (0x1b8) |
| Full proof of 5999e66e (17c binaries) | 3,700 exact (3,036 + 459 + 205), 0 failed claims; refresh 16930c69, merge 6dd69a0f |

### 17d: an output-less empty asm is no scheduling barrier (11-26 06:35Z, s3 r53 request)

`17d-sched-bare-empty-asm.patch` (haifa-sched.c, on top of 17c; reconstruction, decision 10) is in both -edetach profiles. An asm without outputs is volatile by definition (stmt.c `expand_asm_operands`: `if (noutputs == 0) vol = 1;`), so on stock 990721 and on every earlier profile `__asm__("" :: "r"(v))` is a full scheduling barrier in sched1 and sched2. With 17d such an asm, with an empty template, no clobbers and only register inputs (`dw2_bare_asm_p`), is no barrier in either pass (it only reads its inputs), and before reload it is one of the asms 17c takes out of sched1 (or 17 glues when its death cannot move). Its lasting effect is one more reference to each input (and one more insn of live length for the lives that span it). It stays volatile, so flow never deletes it. A barrier is still `__asm__ __volatile__("")` (ASM_INPUT).

Rebuilt in guest dw2-cache/main/rt18/b_edetach and b_edetach-easm (clean make -j6), stripped: edetach cc1 `6c1a8718`, cc1plus `a3893993`; edetach-easm cc1 `7e0b094c`, cc1plus `ef861ac1`. Archives `dw2-rebuilt-toolchain-divnop-1104-edetach-17d.tar.gz` (`4aa9d61c`) and `-edetach-easm-17d.tar.gz` (`81cd7585`) in handoff-147/downloads; `docs/local/restore_runtime.sh` extracts both.

| Check | Result |
| --- | --- |
| 457 exact sidecar units on -divnop-1104, compiler swapped | 457 of 457 MATCH on -edetach and on -edetach-easm |
| s3's OMakeMsgVifgt zz12 (its `__asm__("" :: "r"(x))` was a barrier) | 14 on -divnop-1104, 12 on -easmdel, 57 on both -edetach (that asm is no barrier there) |
| zz12 plus `__asm__("" :: "r"(step));` after the OFontUVSize load, -dl dump on -edetach | step's pseudo 4 -> 5 refs; every other register's refs and sets unchanged; lives across it one insn longer; score 57 (no change) |
| eg34 + second frame asm (SetGraphicMode) | 11 on -edetach, 21 on -edetach-easm (as with 17c alone) |
| Full proof of 46a21429 (17c + 17d binaries) | 3,701 exact (3,037 + 459 + 205), 0 failed claims; refresh 3189e618, merge 7047d1f7 |

### -edetach-easmdel: 16b on -edetach-easm (11-26 07:44Z, s3 r55 request)

Profile `2.9-ee-990721-divnop-1104-edetach-easmdel`, build variant `divs-1104-edetach-easmdel`: patches 02, 15, 16, 16b, 17, 17b, 17c, 17d (reconstruction, decision 10). Before reload it is -edetach. At the start of sched2, 16b turns every empty-template asm into a deleted note and drops the LOG_LINKS to it: `ASM_INPUT ""` (`__asm__ __volatile__("")`), and an empty `ASM_OPERANDS` alone or in a SET or PARALLEL (the bare `"r"(v)` asms, `"=m"` asms and 17c's reattached `"+r"` asms). 17c reattaches after its sched1 region, so 16b sees and deletes those asms too. 16's no-slot rule never applies because no empty asm reaches sched2. All patches applied cleanly in that order (16b with an offset).

Built in guest dw2-cache/main/rt19/b_edetach-easmdel (build_variant.sh with make -j6, 16 s), stripped: cc1 `11af285e`, cc1plus `de3e09a5`. Archive `dw2-rebuilt-toolchain-divnop-1104-edetach-easmdel.tar.gz` (`283a64af`) in handoff-147/downloads; `docs/local/restore_runtime.sh` extracts it. `gate.py` counts it as -divnop-1104.

| Check | Result |
| --- | --- |
| 458 exact sidecar units on -divnop-1104, compiler swapped | 458 of 458 MATCH |
| s3's OMakeMsgVifgt ed6 | 385 on -divnop-1104, 283 on -easmdel, 6 on -edetach, 18 on -edetach-easm, **4 on -edetach-easmdel** |
| s3's OMakeMsgVifgt bh137 | 302 / 295 / 137 / 132 / **130** (same order) |
| Full proof of d72e28c6 | 3,702 exact (3,038 + 459 + 205), 0 failed claims; refresh ac88a17a, merge 264db028 |
