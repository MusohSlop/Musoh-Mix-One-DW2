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
  no copied bytes. `volatile` only where an asynchronous writer (callback/ISR) of that object is shown in the binary.
- Up to 8 compile/diff iterations per function this wave, then save it as `nonmatching` with its score and move on.
- Near-identical families (similar.py `family`): solve one, then apply to all.
- Commit to your branch after every few results. Do not push. Do not merge.

## Final message (concise)
1. Table of new exact functions: address | symbol | size | unit path | tier.
2. Nonmatching: address | symbol | score | one-line blocker category.
3. Macro requests (sequence, occurrences, registers).
4. Final commit hash.
