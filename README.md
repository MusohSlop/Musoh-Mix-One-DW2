# Shin Sangoku Musou (Japan) / Dynasty Warriors 2

The native PC port is under [port/](port/). Regional comparison notes are under [regional-research/](regional-research/). Build inputs and local runtime files are supplied separately.

An exact function-matching project for the PS2 executable `SLPM_620.05`: 3,704 functions and 1,183,728 function bytes. `status/progress.json` and `status/ledger.json` contain the latest full rebuild totals. Only whole-function equality from `tools/check.py`, including referenced owned data, counts. Plain C/C++, reviewed shared macros and original assembly are reported separately.

Follow [docs/PROCESS.md](docs/PROCESS.md) and [docs/WAVE_AGENT.md](docs/WAVE_AGENT.md). The v2 process replaces the original slot/address-band process. Existing exact sources stay frozen; agents own original translation units in separate local worktrees. Keep ongoing work, checkpoints, and Git commits on the PC.

[Run DW2 matching on your PC](docs/LOCAL_HANDOFF.md) for the checkpoint 147 handoff and local verification workflow.

[Link the recovered code](docs/LINKING.md) with the new GNU ld integration stage.
It rebuilds accepted source functions, links them at their original addresses,
and verifies an executable that explicitly retains the remaining reference bytes.

## Restore an earlier compact checkpoint

The [decomp folder](https://drive.google.com/drive/folders/1Afvl8346InFtaWv7yTGqfZg0WLlbfUSs) contains reference, toolchain and checkpoints folders. Download the newest verified `dw2-japan-compact-NNN.zip` and its summary/checksum. Compact archives contain source history and worker branches, not compiler executables or game inputs.

1. Extract the compact archive and clone `all-branches.bundle` into a new project directory. The cloned `main` is the verified checkpoint; worker refs may contain newer unintegrated progress. Overlay the archive's `main/` directory onto the clone. For workers, create detached worktrees at the commits in `WORKTREES.json`, then overlay their corresponding `worktrees/NAME/` directories.
2. Restore the four archives from `toolchain/`: `ee-gcc-2.9-991111-linux-x86_64.tar.gz`, `toolchain-relocation-addon-v2.tar.gz`, `toolchain-compiler-variants-addon-v3.tar.gz`, and `toolchain-compiler-991111-01-addon-v4.tar.gz`. Extract them in order into a separate staging directory and copy the runtime directories into the clone; retain the checkpoint's tracked tool scripts.
3. Reassemble `dw2-rebuilt-toolchain-v2.tar.gz.part00` through `part02` from `checkpoints/` and extract into `tools/ee-gcc-variants/`. The full archive SHA256 is `cb5108fee5b1a20ef1ba21783cd83042533c728a0c160dcac529893849702a47`. The accompanying Drive README describes the pinned C/C++ frontends and assembler. Build recipes and provenance are in `tools/ee-gcc-src/`, `tools/ee-gcc-variants/` and `status/toolchain_b.md`.
4. Extract `reference/dw2-japan-reference.zip`; the executable must land at `inputs/extracted/SLPM_620.05`. Its SHA256 is `e78b7c84f80a598af2366556139f2e0460dba63b6aed224aa785e91ec46a025e`.
5. Restore `dw2-sdk-assisted-008.zip` under `artifacts/sdk_assisted/dw2-sdk-matching/`, then rebuild the SDK candidates before running the full verifier:

```sh
python tools/rebuild_sdk_assisted.py --jobs 2
python tools/verify_all.py --jobs 2
```

Legacy sources and bindings are self-contained under `src/legacy`; use the configured path in `config/units.json`. Do not override it with an old external worktree directory. Keep game inputs and vendor runtimes outside Git. Compact backups omit reproducible objects and checker logs; rebuild them from source.

## Per-function checks

Each new source has a `.unit.json` sidecar containing its compiler, assembler, language, small-data setting and bindings. Compile with `tools/cc.py` and those flags, then compare with `tools/check.py --relocate`. Unknown or ambiguous relocations are errors; bindings identify observed original addresses and never replace bytes. Exit 0 means MATCH, 1 means mismatch, and 2 means invalid input.

Most profiles use preserved EE GCC 2.9 tools. Some units explicitly opt into hash-pinned reconstructed `divnop`, `shortloop` or `swap` variants. Global defaults are unchanged; precise historical compiler provenance for every original unit remains unconfirmed. The link stage integrates verified source functions with retained reference code/data; a complete source-only game rebuild is still unfinished.
