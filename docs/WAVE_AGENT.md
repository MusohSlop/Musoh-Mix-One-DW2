# Wave agent brief

Read `docs/PROCESS.md` first. You own whole original source files (TUs from `config/tu_map.json`).
Your assignment is in `wave/assignment.json` of your worktree.

## Environment
- Your worktree is a branch off `main`. Run tools from it, with the shared toolchain:
  `export DW2_EE_TOOLCHAIN=/home/user/dw2/dw2-decomp/tools/ee-gcc`
- Original ELF: `/home/user/dw2/dw2-decomp/inputs/extracted/SLPM_620.05` (read-only).
- Compile with headers: `python3 tools/cc.py SRC -o OBJ [compile.py flags]` (runs `cpp -P -undef -nostdinc -Iinclude`).
  Plain self-contained sources can also go straight to `python3 tools/ee-gcc/compile.py`.
- Check: `python3 tools/check.py --original $ORIG --object OBJ --all --relocate [--bindings B.json]`.
- Score and side-by-side diff: `python3 tools/diff.py OBJ --symbol NAME --relocate [--bindings B] [--score-only]`.
- Closest exact functions and near-identical unmatched families: `python3 tools/similar.py --show NAME`.
- Legacy material (read-only, good starting points): slot worktrees `/home/user/dw2/dw2-worktrees/slot-*`
  (`src/`, `artifacts/`, `docs/*claims*`), SDK-assisted sources under
  `/home/user/dw2/dw2-decomp/artifacts/sdk_assisted/dw2-sdk-matching/`.
- Most game C matches use `--small-data 8 --compiler-version 2.9-ee-990721 --assembler-version 2.9-ee-991111a`;
  C++ adds `--language c++ --flag=-fno-exceptions`. Try other profiles only after that.
- 4 cores are shared by all agents: never more than 2 processes at once.
- First drafts: `python3 tools/export_asm.py NAME -o F.s --bindings F.bind.json` then
  `python3 /home/user/dw2/thirdparty/m2c/m2c.py -t mipsee-gcc-c F.s` (real m2c; not the PyPI package). Drafts never
  match as-is: clean up types/externs, then iterate.
- Equal-size near misses with a small score: decomp-permuter, at most one run at a time per agent, `-j1`, 10 min:
  `DECOMP_PERMUTER=/home/user/dw2/thirdparty/decomp-permuter PERMUTE_RUN="-j1 --stop-on-zero" timeout 600 tools/permute.sh NAME src.c DIR <profile flags>`.
  Reduce the winner to the minimal sensible change; accept only if check.py says MATCH on the cleaned source.
  Dead temps, `do{}while(0)` wrappers, odd loop conditions or semantic changes are FAKEMATCH and do not count.
- Score the profile matrix (compiler x assembler x `-G`) before permuting: a wrong `-G` alone can hide a near match.

## Reconstructed toolchain profiles (wave 6; status/toolchain_b.md)
Opt-in, hash-pinned profiles rebuilt from the Sony/Cygnus GPL sources. Matches with them are reported in
progress.json `reconstructed_toolchain`.
- `--compiler-version 2.9-ee-990721-divnop`: 990721 cc1 whose float div/sqrt/rsqrt print the `nop; nop` prefix
  itself, for C and C++ (cc1plus rebuilt too). Use a plain `/` instead of `ee_div_s` (the scheduler then models the
  divide). Try it first wherever the original's div.s has the prefix.
- `--compiler-version 2.9-ee-990721-shortloop` (+ `--assembler-version 2.9-ee-991111a`): divnop plus the class-B
  short-loop pass, only for the B TUs (009_gsfunc 010_motion 011_light 017_minimap 024_ddinit 025_dispunit
  041_arrow 049_item 055_weapon 056_eventini).
- `--assembler-version 2.9-ee-991111-01-swap`: fills reorder-mode delay slots like 2.10 but keeps 991111a's
  short-loop padding and the FP-compare NOP. Use it where the original needs both.

## Known levers (learned in wave 1; check these before iterating)
- Float division: original div.s always carries a `nop; nop` prefix. With 990721 write `a / b` as `ee_div_s(a, b)`
  (non-volatile on purpose). Only some units of a file may prefer 991111-01, which emits the prefix itself.
- VSQRT: use `ee_vu0_sqrt` (emits the canonical encoding); keep assembler 991111a so FP-compare NOPs stay.
- Delay slots: 991111a never fills them from asm; `--assembler-version 2.10-ee-001003-1` moves an adjacent
  volatile load/store or the `sq` of `ee_copy16` into call/return delay slots, but drops FP-compare NOPs and rejects
  noreorder short loops. Pick per unit by what the original shows.
- Duplicated asm tails in if/else branches: use the statement macros `EE_VSUB_XYZW` / `EE_VADD_XYZW` / `EE_COPY16`.
- `volatile`: whole object, declared once in the file header, only with a grounded async writer
  (example: Mc2Data in include/050_memcard.h, audit in wave/w1-m7/).
- 991111-01 with `--flag=-fno-gcse` reproduced a few files' reload patterns (063_evefcty, 058_mobcon); try it when
  the original re-reads globals that ours keeps in registers.
- A field reused across several VU0 sin/cos/atan2/sqrt calls: hold it in a C local (the macros clobber memory).
- The permuter cannot parse sources that include ee_macros.h; for macro units, explore by hand.
- Existing units, headers and drafts for your files are already in this tree (src/game_*/<tu>/, include/<tu>.h,
  src/legacy/). Nonmatching units record their best score and blocker in the sidecar: start from them.
- (wave 2) Small units with a float divide: try 991111-01 with a native `/` (it emits the nop;nop prefix and models
  div latency) before 990721 + `ee_div_s`; 027_grpalgo and 005_texture also want `--flag=-fno-gcse`.
- (wave 2) Original re-reads a global (e.g. gResV_div) where ours reuses the first load: look for an intervening store
  through a pointer whose type may alias it (int/float/char) before considering `volatile`; `volatile` still needs a
  grounded async writer.
- (wave 2) `li` in a delay slot instead of `movz`: write both if/else arms with an identical tail (cross-jumping).
  Original register copies: reuse one local for several purposes. Keep pointers in locals across "memory"-clobbering
  VU0 asm so they are not reloaded.
- (wave 2) Inline helpers for repeated sequences (e.g. situ_push_message in include/046_situmes.h) can halve scores.
- Distance code: `ee_vu0_dist3d` / `ee_vu0_dist2d`.
- Save every draft as a unit with its sidecar in your tree (never only in /tmp), even at a high score.
- Scratch files: use your own subfolder of the session scratchpad (e.g. `.../scratchpad/<agent-name>/`); other agents
  share the scratchpad root and may overwrite files there.
- After `git merge main`, your assignment may appear as `wave/w2-<agent>/assignment.json` instead of `wave/assignment.json`
  (root files interim-merged wave notes per agent); both are the same assignment.
- (wave 2) Type-based aliasing is active: the declared type of a field or pointer decides whether a load may move
  above a store (e.g. a pointer-typed member, or an int array read through `unsigned short*`). When only load/store
  order differs, try the field/pointer types from the original's access widths before reordering statements.
- (wave 2) C++ names: the template is `CU::CPtrArray<T,N>` (namespace CU), not `CUt::CPtrArray2`.

- (wave 5) Tail calls: this cc1 turns only calls whose value is unused into `j`. Where the original keeps `jal; ld ra; jr ra`,
  write `return callee(...)` (both returning int). Plain statement order (e.g. `right` before `left`) decides many matches.
- (wave 5) Constants >= 0x80 built as `lui 0xffff; ori`: pass a negative value to an `unsigned int` parameter of an inline
  helper (046_situmes situ_change_order), as the exact scenario_chouhan_allies does.
- (wave 5) Divide latency: 991111-01 with native `/` (sometimes with -fno-gcse) beats ee_div_s where the original schedules
  around div.s (BowLockOn).
- (wave 5) volatile route A2: objects read by a registered callback (gClearColor, gbCrtOnFlag) — see PROCESS.md.

- (wave 5) Boolean helpers whose result jump.c rewrites as `r=0; if(c) r=1` (then sched1 moves it): write the int inline
  with explicit control flow, e.g. 047 OptionAbort `if (g_bSoftReset) abort = 1; else if (!abort) goto z; return 1; z: return 0;`.
- (wave 5) Re-read a struct field at each use instead of caching it in a local when the original shows repeated loads
  (CSE copies); re-form `&array[n*K]` per access via a macro. Angle wraps: a statement macro with a fresh block-local
  float reproduces the extra `mov.s` an inline function coalesces away (034_horse WRAP_ANGLE).
- (wave 5) GS register words: build them from separate fields with SCE_GS_SET_* (separate constant a/q) to get the original
  OR tree. Declare callees void when the binary shows no use of v0.
- (wave 5) Rejected forms (FAKEMATCH): assigning an integer offset to a pointer variable and then adding the base to the same
  variable (result_refrection). Per-TU prototypes that differ from another TU's are accepted only with call-site evidence
  (argument evaluation order / extension) in that TU (034_horse set_motion).

- (wave 5, g7b/g4b/g1b) Register priority: global-alloc ranks pseudos by uses/live length, so natural extra uses
  (`return result;` in each case, passing a variable that is already in a0) reorder s-registers. A copy `result = obj`
  that lives past a block makes cse rewrite later stores through it: declare/return it inside the block. Float args
  held in a local (`float size = 120.0f;`) order mov.s before int arg setup. `retry = 1; while (retry)` vs do/while
  changes loop hoisting. Callee return types from the binary (v0 set before jr ra => int). Independent stores at a
  block end are often emitted swapped: write them in the original's order. An early `return;` in a void function
  blocks the final tail call; separate counters per loop; inline clamp() for slt/movz; function-local statics need
  explicit bindings. pycparser drops __attribute__((mode(TI))): re-check every permuter result with check.py.

- (wave 6) Big functions: inline-function locals share one temp stack slot across call sites (combine_temp_slots);
  for distinct 16-byte slots pass separate array locals into the inline helpers. sched1 often emits independent stores
  to one struct in reverse source order. `gScreenX + (t + 640)` gives (X+640)+t. A local `k = t - 256` stops folding
  `32 - (t - 256)` into `288 - t`. Keep values reused after "memory"-clobbering VU0 asm in C locals. Inline copies of
  one helper whose asm text is identical get cross-jumped; where the original keeps two copies use a statement macro.
  C++ strings in per-string sections need .rodata bindings (offset = address - 0x3a6900). bool is 4 bytes in this g++.

- (wave 6) BEFORE drafting any function, check its state in `status/ledger.json` (state + unit). Many functions are
  already exact through imported legacy units (`unit` starts with `legacy:`) and have no file under src/game_*: they are
  done; do not rewrite them. Work only on state `nonmatching` or `todo`. Units committed after the last root verify are
  not yet in the ledger; their sidecar `state` is then the reference.

- (wave 6, big4e/big6e/big7e) Screen coordinates stored to short fields: `(gScreenY + y / gResV_div) << 4`, not `* 16`
  (the volatile globals then load early, lhu without casts). Where the original reuses one register on disjoint paths,
  use one function-scope variable. Repeated sequences as inline helpers with parameters give the original's copy
  registers. Repeat `&x->field` at each use instead of caching it. Using the parameter itself as a loop variable
  changes gcse's hash-table size and thus PRE register creation order (allocation tie-breaks). RTL dumps:
  `--flag=-dlg` (lreg/greg "preferences") explain register choices; `--flag=-da` dumps every pass.
- (wave 6) Units with diff score <= 5 are owned by the near-miss analyst (NM1) until it reports.

- (wave 6, NM1; full write-up in status/nearmiss_analysis.md) Scheduler ties are decided by: critical-path priority,
  then (sched1 only) register-pressure weight — an insn that is the last use of a value wins, a store counts as a
  set — then dependence on the last scheduled insn, then dependent count (anti-deps included), then original order
  (sched2's original order is sched1's output). sched2 runs before jump2's tail merging, so stores duplicated in if/else
  arms are scheduled separately. Alias sets: every pointer type has its own set; union, aggregate (struct copy) and bitfield
  accesses are set 0 (conflict with everything) — a plain struct field has its field type's set (NM2 correction) — a union member is the natural way to make a store depend on a
  vtable/other load (CreateFromSDF, SetBaseFrame). local-alloc ties `r = op(a,b)` to operand 1 first; a dying parameter
  register pins the result; a block-local value never ties to a cross-block one.

- (wave 6, NM2) sched2 gives a value live out of a block +1 priority only if the block ends in a jump (an if/else whose
  else arm is one insn makes that jump; dbr removes it later). gcse PRE insertions are emitted in the order each
  expression first occurs in the code. A store in each switch case plus a case falling into `default:` reproduces
  cross-jumped switch tails. sched1's pressure weight uses pre-scheduling REG_DEAD notes (read .combine, not .sched).
  Giv increment order is the reverse of the order the representative givs were found.

## Where to write
- Sources: `src/<group>/<tu>/<name>.c` (or `.cpp`), group = `game_c` / `game_cpp` / `library`, `<tu>` as in tu_map (e.g. `004_view.c` becomes directory `004_view`).
- Per-TU shared header: `include/<tu>.h` (e.g. `include/004_view.h`) for structs/externs of that file. Only the owner of that TU edits it.
- Every unit gets a sidecar `src/.../<name>.unit.json`:
  `{"compile": ["--small-data","8",...], "check": ["--relocate"], "bindings": "src/.../<name>.bindings.json" or null,
    "functions": ["0x2020d0", ...], "tier": "exact" | "exact-macro", "state": "exact" | "nonmatching", "score": 0}`
  `tier` is `exact-macro` when the unit includes `ee_macros.h`. A nonmatching unit records its best `diff.py` score.
- Never edit `include/ee_macros.h`, `tools/`, `config/`, `docs/`, another TU's directory or header, or any legacy worktree.
  Need a new VU macro? Report the exact original instruction sequence, its occurrence count and registers.

## Rules
- Only check.py MATCH from a fresh build counts. No inline asm outside `ee_macros.h`, no `.word`, no register pinning,
  no copied bytes. `volatile` only on an object with a shown asynchronous writer (callback/ISR/RPC end function), declared once in the file's header and used identically by every function of that file, or proven by `tools/volatile_test.py` (route B, see docs/PROCESS.md; already proven: gScreenX, gScreenY, gResH, gResV, gResV_div, gSecReadListNow, gSecReadListCnt, gLockTime).
- Up to 8 compile/diff iterations per function this wave, then save it as `nonmatching` with its score and move on.
- Near-identical families (similar.py `family`): solve one, then apply to all.
- Commit to your branch after every few results. Do not push. Do not merge.

## Final message (concise)
1. Table of new exact functions: address | symbol | size | unit path | tier.
2. Nonmatching: address | symbol | score | one-line blocker category.
3. Macro requests (sequence, occurrences, registers).
4. Final commit hash.
