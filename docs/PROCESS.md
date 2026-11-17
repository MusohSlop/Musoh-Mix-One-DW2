# DW2 (SLPM_620.05) decomp process, v2

Written after checkpoint 074. Replaces the slot/address-band process in AGENTS.md for all new work.
Numbers below were measured on the restored checkpoint 074 workspace.

## Continuous execution update (2026-11-17)

The latest user instructions prioritize incremental verification for isolated changes and continuous useful work. After a fully verified checkpoint, `python tools/check_changed.py --base COMMIT --out EMPTY_SCRATCH_DIR` rebuilds committed changes to existing wave units through the unchanged verifier/checker. It refuses shared headers, build/checker configuration, inventory, ownership changes, and untracked build inputs; those require full verification. The caller must choose an actually fully verified baseline. The report does not claim unchanged functions were rebuilt and does not update progress automatically. Preserve baseline-confirmed totals separately from newly checked results.

Keep the actionable queue replenished, but do not repeat exhausted hypotheses or spend builds merely to occupy agents. Bound automated searches, reject semantic changes and unsupported qualifiers, and count only a fresh whole-function checker MATCH. Persist validated work and the next queue through the existing Drive checkpoints. Never stop only because a batch or checkpoint finished.

EE ABI caution: integer and floating arguments use separate register sequences. An exact reconstructed callee can match under multiple source parameter orders; its declaration alone does not establish the original order. For example, both orders of `set_next_motion` match its 132-byte body. Do not replace a better caller merely to align an ambiguous reconstructed declaration.

## 1. Findings that drive the design

1. **The ELF keeps its original source-file map.** `.mdebug` (810 KB, never decoded before) lists 507
   file descriptors: every function belongs to a named original file, in link order, with its
   file-local statics. No type info (compiled without -g), but the translation-unit (TU) map is complete.

   | Group | Files | Functions | Bytes | Exact now |
   |---|---:|---:|---:|---:|
   | Game C, `/home/asuzuki/act3/sc/*.c` | 80 | 1,854 | 813,248 | 1,007 (227,776 B, 28%) |
   | Game C++ engine (`*.cpp` + inline headers, 0x2c78c0-0x2fc6d0) | ~50 + headers | 730 | 188,256 | 626 (79,008 B, 42%) |
   | Sony SDK, Koei middleware, newlib, libgcc, libstdc++ | many | 1,120 | 182,224 | 0 |

2. **The "no inline assembly" rule caps the project below a full byte match.** 264 unmatched game-C functions (219,088 B, 37%
   of the remaining game-C bytes) contain VU0 coprocessor (COP2) instructions. GCC 2.9 cannot emit
   those from C; the original source used inline-asm macros. Another 123 functions (36,644 B) already
   match once a fixed-register 16-byte copy macro is allowed (the "SDK-assisted" track).

3. **Drafting is not the bottleneck; closing near misses is.** The last 37 full reconstructions before
   074 were all mismatches. The checker only reports the first differing offset, so agents had no
   score to climb and no automated search.

4. **Build settings are scattered in prose.** Compiler version, assembler, `-G` and relocation mode
   per unit live in claims text. The 1,633 baseline is a recount of stored checker output; it has
   not been rebuilt from source in this workspace.

5. **The durable state is small.** All sources and history fit in a 2.3 MB git bundle; the 57 MB
   checkpoint zips are mostly reproducible objects.

## 2. Definition of done and accounting

**Done means byte matching.** Every one of the 3,704 functions in `.text` is rebuilt from source and is
byte-identical to the original, checked by `tools/check.py`. Order: game C and C++ first (2,584
functions, 1,001,504 B), then libraries (section 7). Source lives in a tree that mirrors the original
file names. Each function is in exactly one state:

- `exact`: byte-identical from plain C/C++.
- `exact-macro`: byte-identical, using only the shared reviewed macros in `include/ee_macros.h`
  (VU0 macro-mode ops, 128-bit load/store). Still a byte match; reported in its own column.
- `exact-asm`: byte-identical from an assembly source, only for functions whose original source
  file was itself assembly (`crt0.s`, `klib.s`, newlib `*.S`, per `.mdebug`).
- `nonmatching`: work in progress only. Complete body, compiles, best diff score recorded.
  Never counted, never an end state: every `nonmatching` function goes back into a later wave.
- `todo`: no complete body yet.

Progress is whatever `tools/verify_all.py` rebuilds from source, nothing else.

## 3. Rules

Kept: only whole-function byte equality from `tools/check.py` counts; original inputs untouched;
existing exact sources frozen; no copying original bytes; no guessed bindings; tool crash = failure;
local git only, backups to Drive.

Changed:
- Inline asm is allowed **only** through `include/ee_macros.h`: one macro per instruction sequence
  the compiler cannot produce from C. No per-function asm blocks, no `.word`, no register pinning
  to fix allocation. Root reviews every addition to that header. Inside a VU0 macro, `vnop`/`vwaitq`
  pipeline waits are part of the modelled sequence when the original has them at every occurrence
  of that sequence; a fixed EE register is allowed only with the same every-occurrence evidence.
- Encoding exception: `.word` may appear only inside `include/ee_macros.h`, only to emit the canonical
  encoding of one named instruction that every period assembler mis-encodes, and only when binutils
  2.44 (mips:5900) decodes that word as exactly the instruction named next to it. First and only case
  so far: `vsqrt Q, vf1x` = 0x4a2103bd (`EE_VSQRT_Q_VF1X`), vf4x = 0x4a2403bd, vf5x = 0x4a2503bd. Functions whose
  bytes rely on it are exact-macro. Inside an exact-asm function, data words that the original hand-written asm
  itself contained (e.g. a constant table at the end of the routine) may be written with `.word`.
- `volatile` is accepted on an object only when the binary shows an asynchronous writer (callback,
  interrupt or RPC end function) of that object, and the qualifier is declared once in the file's
  shared header and used identically by every function of that file. Per-function toggling of
  qualifiers is FAKEMATCH. Evidence goes in the file's audit note (first case: `Mc2Data`, written by
  `mceGetInfoApdx` via the SIF command interrupt handler; see wave/w1-m7/mc2data_volatile_audit.md).
- `volatile`, route B (evidence in the binary itself): allowed on an object when the original shows code only a
  volatile object produces (a load whose value is unused, or repeated loads in one basic block with no aliasing
  store or call between them) AND `tools/volatile_test.py SYMBOL...` shows that every exact unit referencing the
  object still MATCHes with it declared volatile. Passed so far: gScreenX, gScreenY, gResH, gResV (6 units),
  gResV_div (13 units), gSecReadListNow, gSecReadListCnt, gLockTime (4 units), gbMainRun, gbDrawFlag,
  giFrameCnt, giVSyncCnt (3 units). Every declaration of such an
  object must carry the qualifier.
- `volatile`, route A2 (async reader): allowed on an object that a callback or interrupt handler registered with the
  kernel in the binary (e.g. main_callback via set_main_callback) reads, when `tools/volatile_test.py` passes for every
  exact unit referencing it. Accepted: gClearColor, gbCrtOnFlag (read by main_callback). Not accepted: objects with no
  asynchronous access shown (e.g. gbCrtBCol_R/G/B, write-only in .text), however much a store order would improve.
- `volatile`, route B signature "no delay-slot fill" (wave 5, LA2): GCC's delay-slot filler never moves a volatile load
  into a call/branch slot. When the original leaves such a load out of every fillable slot while the same file's
  non-volatile loads are moved, that is volatile-only code; with volatile_test passing it qualifies (accepted:
  scmd_semid in 248_eecdvd, alongside ncmd_semid/cb_semid route A2 and sceCdCbfunc_number route A).
- `volatile` on hardware registers (DMAC, VIF, GS, IPU, SIO, INTC) is always allowed: the hardware is the
  asynchronous writer, as in Sony `eeregs.h`. Locals or struct fields registered with the kernel/an interrupt
  (e.g. VSync2's flag via SetVSyncFlag) count as having an async writer. Struct fields (route B for fields):
  allowed when the binary busy-waits on the field with no store or call in the loop (VoBuf.write/count).
- VU0 macros without the `"memory"` clobber (wave 6 ruling): the shared macros clobber memory as a conservative
  default, but the original's inline asm evidently did not where the binary keeps memory values (loop counts, bases,
  struct fields) in registers across a VU0 sequence, including across its sqc2 stores. A no-clobber variant may be
  added as a NEW macro named `..._NM` next to the original one (never by changing the existing macro), documented
  to the same standard, and counts only once a function using it is byte-identical. Existing users keep the
  clobbering form unless a whole-TU rebuild shows they match with the `_NM` form too.
- SDK header inline asm (Sony eekernel.h DI()/EI()/ExitHandler(), sync, cfc2/ctc2 of VU integer registers,
  libgcc longlong.h umul_ppmm, ...) is modelled as reviewed primitives in `include/ee_macros.h`.
- Whole-function asm: a function whose original body is evidently one hand-scheduled inline-asm block (a
  noreorder region, VU0 loops, register use no compiler emits) may be written as a single asm block in its
  C/C++ file, with the evidence in a comment. Tier `exact-asm`, reported separately. Not for compiler code.
- Work is owned by original source file, not by address band.
- Attempt limits are counted in compile/diff iterations (8 per function per wave), not minutes.
- Prose claims files are replaced by a machine-readable ledger written by the verifier.
- Shared headers and a preprocessor step (`cpp -P -undef -nostdinc`) are used for new units.

## 4. Phase 0: foundation (root, before any more matching)

Each item has an acceptance check; matching does not resume until all pass.

| # | Deliverable | Acceptance check |
|---|---|---|
| 0.1 | `tools/mdebug.py` -> `config/tu_map.json`: file, address range, functions, statics per TU | Every one of the 3,704 functions maps to exactly one TU |
| 0.2 | `config/units.json`: for every existing unit its source, compiler, assembler, `-G`, language, relocate, bindings. Recovered by brute-forcing the finite profile matrix until the stored MATCH reproduces | Every one of the 1,633 exact functions rebuilds to MATCH; any that do not are listed and removed from the count |
| 0.3 | `tools/verify_all.py`: rebuild all units in parallel, write `status/ledger.json` and `progress.json` | Full run completes; totals equal 0.2 |
| 0.4 | Per-TU profile table derived from 0.2 (which compiler/`-G` each original file used) | Table written; TUs with mixed evidence flagged |
| 0.5 | `tools/diff.py`: side-by-side disassembly, relocations normalised, numeric score | Score 0 exactly when check.py says MATCH, on 50 sampled units |
| 0.6 | `tools/similar.py`: for each unmatched function, the closest exact functions by opcode sequence | Index built for all unmatched game functions |
| 0.7 | `include/ee_macros.h` seeded from the SDK-assisted copy macro and the VU0 sequences seen in exact code | The 123 SDK-assisted functions rebuild to MATCH through the header |
| 0.8 | Pilot of m2c (installs from PyPI) for first drafts and decomp-permuter for near misses, 5 functions each | Keep a tool only if it produces a compilable draft / finds a match in the pilot |
| 0.9 | New tree: `src/<group>/<file>/<function>.c`, `include/<file>.h`; legacy slot sources imported read-only under `legacy/` | verify_all still reproduces 0.2 |
| 0.10 | Drive checkpoint format: git bundle + `progress.json` + `ledger.json` + sha256 (a few MB) | Upload succeeds; restore from Drive into an empty dir reproduces 0.3 |

Header consolidation is done per TU by the agent that owns it (first task of its first wave):
merge the struct definitions scattered across that file's legacy units into `include/<file>.h`.

## 5. Matching waves

One wave = 8 file-owner agents in parallel plus root. CPU-heavy jobs (permuter, verify_all) are
queued by root; the machine has 4 cores.

Order of work:
1. **Profile sweep**: recompile every stored mismatched candidate under the full profile matrix
   and the per-TU profile from 0.4. Automated, no agent time.
2. **Macro unlock**: retry stored "native-vector"/128-bit blockers through `ee_macros.h`.
3. **Sibling-first**: functions with a close exact sibling (0.6), starting from the sibling's source.
4. **File completion**: remaining functions per file, smallest first, files nearest completion first.
5. **Large functions** (> 2 KB) and the 4 above 6,000 B, drafted with m2c if the pilot passed.

Per function: draft -> compile with the file's profile -> `diff.py` score -> iterate up to 8 times.
Stuck with equal size and a small score: hand to the permuter queue. Otherwise commit as
`nonmatching` with its score and a one-line blocker category, and move on.

Each agent works in its own git worktree and branch, writes only under its files' directories, and
never edits `include/ee_macros.h`, `tools/`, `config/` or another file's directory.

End of wave (root): merge branches, run `verify_all`, regenerate ledger and progress, upload the
checkpoint to Drive, report the four state counts and bytes per group.

Escalation rule (replaces stopping): a function that stays `nonmatching` after its wave is retried
in the next wave by a different agent with the diff, its sibling list, and one new lever: the
permuter, a profile sweep, refined shared headers/struct layouts, or a macro that the census shows
is missing. If two consecutive waves convert fewer than 5% of what they attempted, root reports the
remaining blocker categories to the user before continuing, rather than silently grinding.

## 6. C++ engine

Same loop with `--language c++`. Class layouts and vtables go in shared class headers first
(`include/engine/*.h`), built from the 626 exact methods. Inline header functions are emitted once
per including TU; one definition in the header must satisfy every copy.

## 7. Libraries (after game code)

Part of the byte-matching target (1,120 functions, 182,224 B). Same loop, same checker.
- newlib, libgcc (`fp-bit.c`, `dp-bit.c`), libstdc++ runtime (`../../src/gcc/cp`): decompile like
  game code; public GCC 2.9x / newlib sources are reference material for intent, not copied blindly.
- Assembly-origin files (`crt0.s`, `klib.s`, newlib `*.S`): `exact-asm` sources.
- Sony SDK (`libdma.c`, `libvu0.c`, `libmc.c`, `libpad.c`, sif*, ...) and Koei middleware
  (`kessound.c`, `mpeg.c`, `mpc.c`, ...): decompiled to matching C like any other file. Their
  library build may use other compiler flags; the profile sweep covers that.

## 8. Honesty

The count reported after every wave is only what rebuilds byte-identical. Hard functions are not
dropped or relabelled; they stay `nonmatching` with their diff and return in later waves until they
match.
