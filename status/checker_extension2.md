# Checker extension 2: owned data pointing into the object's code, COMMON symbols

Not committed (root commits). Defaults are unchanged. The strict relocation-free check still applies unless `--relocate` is given. Nothing new is accepted without a name-grounded original address. Every new path fails closed.

## Gap
- C++ objects compiled with exceptions keep their EH frame (CIE/FDEs) in `.data`. GCC 2.9 objects keep vtables in `.rodata`. Their `R_MIPS_32` words point at functions of the same object, usually as `.text`+offset.
- `data_verify.py` accepted a code target only inside the selected function ("owned-data code target outside selected function").
- `mips_reloc.py` rejected every `SHN_COMMON` symbol (e.g. `__ti9bad_alloc`, `__ti9type_info`).
- So code-identical functions of `new.cc`, `tinfo.cc`, `exception.cc` and libgcc2 `L_eh` checked INVALID.

## Changes

| File | Change |
|---|---|
| `tools/mips_reloc.py` | `Resolver.code_target(sym, A)`: binds a data word that points into this object's code (formula below). `Resolver.common(sym)`: binds a COMMON symbol by name. `resolve()` now calls `common()` where it used to raise "COMMON symbol unsupported". An explicit `symbols` binding still takes precedence, as before. The module docstring is updated. |
| `tools/data_verify.py` | The code-target branch calls `code_target`. When a section has targets outside the selected function, its owned-data row gains `code_targets: [{offset, binding, resolved}]`; rows without such targets are byte-identical to before. The docstring states the formula. |
| `tools/check.py` | Docstring and `--relocate` help text only. |
| `tests/test_owned_code_targets.py` | New test (18 checks, below). |

## Formula
For an owned-data `R_MIPS_32` word with symbol S and addend A (in place for REL, explicit for RELA over a zero field):

1. **S in an executable section X of the candidate object.** Let D = S.st_value + A, an offset in X.
   - **D inside the selected function** [start, end) of X: **V = T + (D − start)**, where T is the selected function's original address (`--original-address` / address map, or its unique name). This is the old rule, unchanged.
   - **Otherwise:**
     - If S is itself a named FUNC symbol (vtable style), D must lie inside S's own extent.
     - D must lie in the extent [F.st_value, F.st_value + F.st_size) of exactly one sized, named FUNC F of X. Aliases with the identical extent are allowed; overlapping distinct extents are INVALID.
     - F is resolved exactly like a code-relocation symbol (`Resolver.resolve`): an explicit `symbols` binding, else the unique original symbol of that name. A local function name that is ambiguous or missing in the original stays INVALID.
     - The bound address must start an original FUNC in allocated executable memory that is longer than D − F.st_value. All aliases must bind to the same address.
     - **V = orig(F) + (D − F.st_value).**
   - D outside every sized function (padding, past the section) is INVALID.
2. **S is `SHN_COMMON`.** **V = orig(S) + A**, where orig(S) is the unique same-named original symbol, with these checks:
   - It is an OBJECT or NOTYPE symbol with st_size equal to the COMMON st_size.
   - It lies wholly inside exactly one allocated, writable, non-executable NOBITS section (.bss/.sbss).
   - st_value (the requested alignment) is not checked. The original linker put the 16-requesting `__ti9bad_alloc` at 0x474848 (8 mod 16).
   - The same binding serves code relocations (HI16/LO16/26/32), because `resolve()` is shared.
   - A COMMON symbol has no object section, so no bytes are taken or compared for it.
3. **Any other S.** Unchanged: V = resolve(S) + A, and S's own data section is owned and compared too.

The patched section must equal the original bytes at its bound base, compared over the whole section. Bindings supply addresses, never bytes. `SHN_MIPS_SCOMMON` (0xff03) resolution is untouched: it already resolved by name and was left alone so that no existing verdict changes.

## Regression (mandatory)

### `verify_all.py`
Command: `verify_all.py --tree /home/user/dw2/dw2-decomp --jobs 2`, run through `/home/user/dw2/scratch-checker2/run_verify.py`. The wrapper swaps `CHECK` and dumps per-unit, per-function verdicts.
- "Before" used a snapshot of the pre-change `check.py`/`mips_reloc.py`/`data_verify.py`/`mdebug.py` (`scratch-checker2/before_tools`). "After" used the edited tools.
- Output went to `scratch-checker2/{before,after}/`, so `status/` was not touched.
- The source tree was identical for both runs. HEAD moved 2e0e9ac → aa72be2 in between, but that commit changed only `status/`.
- Diff: `scratch-checker2/comparison.txt`.

| | Before | After |
|---|---:|---:|
| units | 2,233 | 2,233 |
| failed claims | **0** | **0** |
| exact / exact-macro / exact-asm functions | 2,286 / 217 / 186 | 2,286 / 217 / 186 |
| nonmatching functions | 577 | 577 |
| per-function check results: MATCH | 2,757 | 2,759 |
| MISMATCH | 468 | 477 |
| INVALID | 104 | 93 |
| unit compile errors (pre-existing) | 4 | 4 |
| unexpected matches (nonmatching claim, check MATCH) | 1 | 3 |

- 11 verdicts changed, all INVALID → verdict: 2 → MATCH and 9 → MISMATCH (listed below).
- No MATCH or MISMATCH changed. No exact claim changed.
- None of the remaining 93 INVALIDs come from code targets or COMMON. They are `.lit4`/`.rodata`/`.bss` local-section bindings, GPREL range and unbound names.

### Wider object corpus
This is the previous extension's corpus: 14,948 (object, bindings) units and 16,945 functions under `scratch-checker/objs`. Every `test_diff_score` profile was run before and after.
- Harness: `scratch-checker/run_regression.py`, compared by `scratch-checker2/compare_corpus.py`. Output: `scratch-checker2/corpus/`.
- 1 status change: `slot-F/build/slot_F21.o _$_14CLightModelObj`, `--relocate`, INVALID ("code target outside selected function") → MISMATCH @0x20.
- 1 message-only change: `__tf14CLightModelObj` goes from "COMMON symbol unsupported" to stopping later, at the `.rodata` vtable size check.
- No MATCH changed, and there were no detail changes in any other row.

| Profile / verdict | Before | After |
|---|---:|---:|
| relocate+bindings MATCH / MISMATCH / INVALID | 166 / 227 / 16 | 166 / 227 / 16 |
| relocate MATCH / MISMATCH / INVALID | 2,271 / 10,385 / 4,289 | 2,271 / 10,386 / 4,288 |
| raw MATCH / MISMATCH / INVALID | 350 / 696 / 15,899 | 350 / 696 / 15,899 |

### Tests
All pass:
- `test_assembler_001003` (2)
- `test_checker_boundaries` (12)
- `test_cross_function_hi`
- `test_empty_rela`
- `test_linker_reference` (21)
- `test_literal_relocation`
- `test_local_gprel`
- `test_owned_bss` (11)
- `test_owned_data` (15; the "outside selected function" negative is still rejected)
- `test_rela_relocation`
- `test_wine_991111b`
- **new `test_owned_code_targets` (18)**
- `tools/test_diff_score.py`: PASS (50 exact, 20 mismatch, 10 invalid, 2 data mutations, 0 failures).

**`tests/test_owned_code_targets.py` (18 checks):**
- **Real GNU ld:** a 991111-assembled fixture holds `.data` pointers `first`, `second+8`, `third+4` (local function), `first+4` and `tcommon+4` (COMMON). Linked with modern ld, the checker reproduces ld's `.data` and the COMMON HI/LO exactly (MATCH).
- **Named FUNC relocation symbol:** MATCH.
- **Rejected:**
  - a named symbol pointing outside itself
  - a target outside every function
  - overlapping object functions
  - a name missing from the original
  - an original function shorter than the offset
  - COMMON size differs
  - COMMON missing from the original
  - COMMON original in PROGBITS
- **MISMATCH:** a changed offset inside the target function, and an explicit binding that redirects `second` to `first` (bindings move addresses, the bytes decide).
- **Game check:** `new_datablocked.cpp` is compiled with its unit profile and checked against SLPM_620.05. `what__C9bad_alloc`, `__tf9bad_alloc` (COMMON `__ti9bad_alloc` → 0x474848 in .bss) and `set_new_handler__FPFv_v` (5 FDE targets) all MATCH. A vtable slot moved by 4 gives MISMATCH, and a resized COMMON gives INVALID.

## Blocked L5 functions now verdicted

| Address | Function | Unit (claim) | Before | After | Reason for a mismatch |
|---|---|---|---|---|---|
| 0x31b4e0 | what__C9bad_alloc | 309_new/new_datablocked (nonmatching) | INVALID | **MATCH** | — |
| 0x31b4f0 | __tf9bad_alloc | 309_new/new_datablocked (nonmatching) | INVALID (COMMON) | **MATCH** | — |
| 0x31b4c0 | set_new_handler__FPFv_v | object of new.cpp / new_datablocked.cpp (not claimed there) | INVALID | **MATCH** | — |
| 0x31b4c0 | set_new_handler__FPFv_v | 309_new/set_new_handler__FPFv_v (isolated) | MISMATCH | MISMATCH | `.data` @0x28: the isolated unit's EH frame ends where new.cc has its next FDE |
| 0x3163e0 | __terminate | 298_libgcc2/__eh_datablocked | INVALID | MISMATCH | `.data` (368 B) @0x16c |
| 0x316490 | __get_eh_context | same | INVALID | MISMATCH | same |
| 0x3164b8 | __get_eh_info | same | INVALID | MISMATCH | same |
| 0x3164e0 | eh_context_initialize | same | INVALID | MISMATCH | same |
| 0x316568 | __get_dynamic_handler_chain | same | INVALID | MISMATCH | same |
| 0x3191c0 | set_unexpected__FPFv_v | 306_exception/exception_datablocked | INVALID | MISMATCH | `.data` @0x4 |
| 0x3191d0 | unexpected__Fv | same | INVALID | MISMATCH | same |
| 0x31b800 | _$_9type_info | 314_tinfo/tinfo_datablocked | INVALID | MISMATCH | `.rodata` @0x10 |
| 0x31be70 | __9type_infoPCc | same | INVALID | MISMATCH | same |
| 0x31be88 | __tf9type_info | tinfo_datablocked.cpp object (not claimed) | INVALID (COMMON) | MISMATCH | code @0x28; COMMON `__ti9type_info` → .sbss 0x3bcf98 |

Reasons for the mismatches:
- **`__eh_datablocked`:** all 11 FDE code targets resolve. The only difference is the last word, the EH-frame terminator, because the unit holds only the first part of `L_eh` and the original continues with the next FDE.
- **`exception_datablocked`:** the original CIE has augmentation `"eh"` plus a pointer to `__EXCEPTION_TABLE__` (0x3b9b00). The candidate CIE has none, so the original `exception.cc` had exception regions (try/catch) that the source lacks.
- **`tinfo_datablocked`:** the vtable matches. After it, the original `.rodata` holds the `17__class_type_info` name, where the candidate has `9type_info`, so the unit is not the whole of `tinfo.cc`.

These are genuine data differences in the sources, not checker limits.

**For root (sidecars not edited here):**
- `what__C9bad_alloc` and `__tf9bad_alloc` are now reported by `verify_all` as unexpected matches.
- Compiling the full `309_new/new.cpp` gives all six `new.cc` functions MATCH: `__vn`, `__nw`, `_$_9bad_alloc` (already claimed), plus `set_new_handler`, `what__C9bad_alloc` and `__tf9bad_alloc`.
- The `new.unit.json` claim can be extended to 0x31b4c0, 0x31b4e0 and 0x31b4f0, and `new_datablocked` / `set_new_handler__FPFv_v` retired.

## Still unsupported (fail closed)
- **Code targets in local (static) functions whose name is not unique in the original.** These are not resolved through `.mdebug`, because code relocations do not do that either.
- **Code targets at or past a function's end** (D = F.st_value + F.st_size), in padding, or in an unsized or zero-size function.
- **Code targets into another object.** These are ordinary named relocations and were already supported.
- **COMMON symbols that are unnamed or of zero size, or whose original is initialized data or not unique.**
- **`.gcc_except_table`/`__EXCEPTION_TABLE__` content.** It is compared like any owned section when reached, with no special handling.
