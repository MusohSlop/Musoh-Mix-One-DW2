# Checker extension: local-static GPREL16 and RELA, 2.10-ee-001003-1 assembler

Not committed (root commits). Every default is unchanged: compiler 991111, assembler 991111, `-G0`, strict relocation-free check unless `--relocate` is given.

## Changes

| File | Change |
|---|---|
| `tools/mips_reloc.py` | **Local GPREL16:** `V = S + A + GP0 - GP`. GP0 is the object's `.reginfo` `ri_gp_value`; this is GNU ld's `was_local_p` rule, the same one `R_MIPS_LITERAL` already uses. The old "nonzero input GP ... not yet supported" rejection is gone. When GP0 is nonzero, or the table is RELA, the biased offset must lie inside the symbol's own object section. **Derived section base:** a local data section with no explicit `sections` binding takes its original base from the named symbols it defines. Each symbol binds by one of: an explicit `symbols` binding (keyed by the candidate name); its global name; or, for a file-local static, the unique `.mdebug` static of the selected function's original file. The `.mdebug` match is by name, or by base name for GCC `name.N` locals. It is cross-checked against the ELF symbol table, the storage class (`.sdata`/`.sbss`/`.data`/`.bss`/`.rodata`), the same-named original section and the symbol size. All symbols in the section must agree on one base, and the whole section must fit in the same-named original section. Anything else stays INVALID, with the old message as prefix. **RELA:** the same formulas using the explicit addend, with no HI/LO pairing needed. In-place relocation fields must be zero. Nonempty REL plus nonempty RELA for one section is rejected. RELA rows carry `"form": "RELA"` in the details. |
| `tools/data_verify.py` | Owned-data `R_MIPS_32` can be RELA (explicit addend, zero in-place word). Mixed REL and RELA in one owned section is rejected. |
| `tools/check.py` | Docstring/help only (REL/RELA). |
| `tools/ee-gcc/compile.py` | New `--assembler-version 2.10-ee-001003-1`, which is that assembler's own `--version` name. It maps to `tools/ee-gcc-variants/ee-gcc2.96/ee/bin/as`. compile.py refuses to run it unless its SHA-256 is `b8cfdb6e…5b47b5e`. No default changed. |
| `tools/ee-gcc-variants/PROVENANCE-001003.json` | Provenance record. This path is matched by `.gitignore` (`tools/ee-gcc-variants/*`), like the other variant files. |
| `tests/test_local_gprel.py`, `tests/test_rela_relocation.py`, `tests/test_assembler_001003.py` | New tests (see below). |

### Assembler provenance
- **Name:** "001003" is GNU assembler `2.10-ee-001003-1`. It is shipped inside decompme `ee-gcc2.96.tar.xz` (sha256 `0590d2ca…a0fd0a`, already in the v3 addon at `tools/ee-gcc-variants/ee-gcc2.96/`).
- **Hash checks:** the extracted `ee/bin/as`, the archive members `ee/bin/as` and `bin/ee-as`, and the SDK track's `toolchains/ee-assembler-variants/as-001003` all hash to `b8cfdb6ecb6931642914020f92a62e653378f57230eed4895f69afa050d47b5e`.
- **What its "RELA" output actually is:** it emits an empty `.rela.X` next to each `.rel.X`. Neither any of the 17,950 stored worktree/artifact objects nor any probe contained a nonempty RELA table. The probes covered large HI/LO addends, local `.sdata` GPREL16, `R_MIPS_26`, data `R_MIPS_32`/`R_MIPS_64` and `.gpword`.
- **Old SDK-track INVALIDs:** the SDK track's "RELA emitted" INVALIDs were these empty tables. The earlier empty-RELA fix already accepts them. The remaining 001003 INVALIDs are the missing `.lit4` bindings.
- **Local GPREL16 bias:** like 991111, it biases local GPREL16 addends by GP0 = 0x4000.

## Regression (mandatory)

**Inputs.** All 17,950 `.o` under `dw2-worktrees/slot-*/build` and `slot-*/artifacts` were copied to `/home/user/dw2/scratch-checker/objs`, deduplicated by sha256 together with their candidate bindings files. That gives 14,948 (object, bindings) units and 16,945 functions (`--all` names).

**Profiles.** Each function was checked under every profile `tools/test_diff_score.py` uses: `--relocate` with each sibling bindings file (same `binding_candidates` order), then `--relocate`, then raw. The "before" run used a snapshot of the pre-change `check.py`/`mips_reloc.py`/`data_verify.py`; "after" used the final tools. Harness: `/home/user/dw2/scratch-checker/run_regression.py`, `compare_runs.py`; full diff in `comparison.json`.

| Profile / verdict | Before | After |
|---|---:|---:|
| relocate+bindings MATCH | 166 | 166 |
| relocate+bindings MISMATCH | 227 | 227 |
| relocate+bindings INVALID | 16 | 16 |
| relocate MATCH | 2,268 | 2,271 |
| relocate MISMATCH | 10,381 | 10,385 |
| relocate INVALID | 4,296 | 4,289 |
| raw MATCH | 350 | 350 |
| raw MISMATCH | 696 | 696 |
| raw INVALID | 15,899 | 15,899 |
| first non-INVALID profile (test_diff_score rule): MATCH / MISMATCH / INVALID | 2,432 / 10,603 / 3,910 | 2,433 / 10,606 / 3,906 |

**Overall:**
- No MATCH changed, and no MATCH or MISMATCH changed in any detail (relocations, owned data, first difference).
- 7 verdicts changed, all INVALID to a real verdict, and all on the `--relocate` profile without a bindings file. Each previously failed with "local section requires explicit binding". Each section base is now derived through its local statics:

| Object (worktree path) | Function | After | Derived binding |
|---|---|---|---|
| slot-E/build/slot_E235.990721.o | ExecSplashFalls | MATCH | `.data` = 0x377770 via `minv.256`/`maxv.257`. This equals the explicit `bindings/slot_E235.json` (.data+303856). The function is already claimed matched with those bindings. |
| slot-F/build/slot_F288.o | Scene05ResetCloth__FRC… | MATCH | `.rodata` = 0x3b6ae8 via `nCheckClothID.1611`. This equals `bindings/slot_F288.json` (.rodata+66024). Already claimed matched. |
| slot-F/build/rc3.o | Scene05ResetCloth__FRC… | MATCH | same as F288 (scratch copy of the same unit) |
| slot-F/build/rc1.o, rc2.o | Scene05ResetCloth__FRC… | MISMATCH at 0x2 | same `.rodata` binding; 28 B table MATCH |
| slot-E/build/slot_E144.o | g_sonken_strcpy | MISMATCH at 0x0; owned `.sdata` MISMATCH | `.sdata` = 0x3bc358 via `sonkenJr_str`/`sonkenPp_str` (old string layout; E220 is the claimed match) |
| slot-F/artifacts/slot_F215.o | `_GLOBAL_$I$_2PU$g_enableAlphaEnv` | MISMATCH at 0x11; 496 B `.data` MATCH | `.data` = 0x3a2190 via seven global packet symbols |

- **Message-only changes:** 63 verdicts stay INVALID with a different message. 56 keep the old message and append the reason the derivation failed, e.g. "no original file static", "unsupported section .rodata.eof". 7 (slot-A `A301_flags`) now pass `.data` and stop at the next unbound item (`.lit4` or `Clear__5Flags`).

## Tests
All pass:
- **Existing tests:**
  - `test_checker_boundaries` (12)
  - `test_cross_function_hi` (7)
  - `test_empty_rela` (8): the nonempty-RELA-beside-REL fixture is still rejected, now as mixed REL/RELA.
  - `test_linker_reference` (21)
  - `test_literal_relocation` (10)
  - `test_owned_bss` (11)
  - `test_owned_data` (15)
- **`python3 tools/test_diff_score.py`:** PASS (50 exact, 20 mismatch, 10 invalid, 2 mutations, 0 failures).
- **`tests/test_local_gprel.py` (22).** The fixture is assembled with 991111 and with 2.10-ee-001003-1, then linked with modern GNU ld. The link uses a copy with `.symtab` `sh_info` corrected (legacy as counts only section symbols); the checker reads the unmodified object.
  - Positive: GP0 0x4000 local `.sdata`/`.sbss` GPREL16 bytes and owned data equal the real ld output, both with explicit bindings and through the `.mdebug` that ld merges.
  - Negatives: mutated initialiser gives MISMATCH; INVALID for unusable `.mdebug`, swapped bindings, a static bound to another section's symbol, one static left unbound, a biased addend outside the section, and a wrong input GP.
  - On the original ELF: plain-C StartActuator statics are rejected if renamed, resized (size differs) or uninitialised (`.sbss` vs original sdata).
- **`tests/test_rela_relocation.py` (11).** Genuine RELA from `as -march=r5900 -mabi=n32`, linked by real ld.
  - Positive: HI16/LO16 +0x12340, global and local GPREL16, `R_MIPS_26`+8 and owned `.sdata` `R_MIPS_32`+4 all equal the ld output.
  - A changed addend gives MISMATCH.
  - Rejected: nonzero in-place field (code and data), unsupported type, symbol index out of range, unbound local data, mixed REL/RELA (text and owned data).
  - An empty REL beside RELA still gives MATCH.
- **`tests/test_assembler_001003.py` (2).** VSQRT Q,vf1x is 0x4a0103bd with the default assembler and 0x4a2103bd with 2.10-ee-001003-1. A toolchain tree whose 001003 `as` differs is refused by the hash pin.

## Demonstrations
1. **StartActuator (0x215110), faithful local static.** Source: `/home/user/dw2/scratch-checker/start_actuator_local.c`, plain C with `static unsigned char aui8OneShot[2]={0,0};` inside the function.
   - Profile 990721 / `-G8`, with the as 991111, 991111a and 001003 assemblers. The 991111 and 991111-01 frontends give the same verdict.
   - `check.py --relocate`, no bindings: **MISMATCH** (148/148 B, first difference 0x1, the known t2/t3 register shift). Previously INVALID.
   - Both `.sdata` GPREL16 resolve via `derived_section:.sdata` to `aui8OneShot.153` = 0x3bb788. The resolved value is -0x64e8 = `-25832(gp)`, the original immediate.
   - The 2 B owned `.sdata` is a MATCH.
2. **SDK-assisted camera family with `--assembler-version 2.10-ee-001003-1`.** Sources from `artifacts/sdk_assisted/dw2-sdk-matching/slot-B/vector_math/` were preprocessed with `cpp -P -undef -nostdinc` and built with 990721 / `-G8` into `/home/user/dw2/scratch-checker/camera/`.
   - View_atp2rt (one VSQRT): **MATCH** (152 B).
   - SetCameraPos: **MATCH** (176 B).
   - SetCameraInt: **MATCH** (176 B). It has 2 GameView REL relocations plus an empty `.rela.text`, and is not rejected.
   - Default assembler 991111: MISMATCH (164/152 at 0x3a, and 188/176 at 0x52).

## Still unsupported (fail closed)
- **Nonempty RELA in the same section as nonempty REL.**
- **RELA with nonzero in-place fields.**
- **RELA relocation types outside the existing set.**
- **Untested in practice:** nonempty RELA output from the EE assemblers. None was observed, so RELA support is validated only against modern GNU as/ld n32 output.
- **Automatic local-static binding limits.** It needs the selected function to have a unique `.mdebug` procedure entry, so the 17 address-mapped Trace copies cannot use it. It also needs a unique same-named static in that file. Two same-base `name.N` statics in one original file require explicit bindings.
- **Sections without automatic binding.** Sections other than `.sdata`/`.sbss`/`.data`/`.bss`/`.rodata` (e.g. `.rodata.eof`, custom named sections), and sections whose only contents are unnamed literals (`.lit4`/`.lit8`, `$LC` strings), still need explicit `sections` bindings.
- **Zero-size candidate symbols** (e.g. `static const int x[]={…}`, size 0) skip the size check. The whole owned section is still byte-compared.
