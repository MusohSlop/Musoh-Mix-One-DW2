# Run DW2 matching on your PC

Use x86_64 Linux or Ubuntu 24.04 under WSL2. The pinned host binutils need glibc 2.38 or newer. Install Git, Python 3.11 or newer, the C preprocessor (`cpp`), `tar`, and `unzip` in Linux. On Ubuntu 24.04 or Debian 13, `sudo apt install git python3 cpp tar unzip` supplies them. Keep the working tree on the Linux filesystem, such as `~/src/dw2-decomp`, so Git preserves executable modes and symlinks. On Windows, use your downloads folder to transfer archives into WSL and open the restored Linux folder as the project's working directory.

## 1. Restore the source checkpoint

Save `dw2-japan-pc-handoff-147.zip` and its accompanying checksum in `~/Downloads/dw2` inside Linux. Keep that directory as a copy of the private handoff. Run these commands from a Linux shell and keep the same shell for the next step.

```bash
set -euo pipefail
downloads="$HOME/Downloads/dw2"
project="$HOME/src/dw2-decomp"
mkdir -p "$HOME/src" "$HOME/.cache/dw2"
restore=$(mktemp -d "$HOME/.cache/dw2/restore.XXXXXX")
archive=dw2-japan-pc-handoff-147.zip
(cd "$downloads" && sha256sum -c "$archive.sha256")
unzip -q "$downloads/$archive" -d "$restore/checkpoint"
git clone --branch main --config core.autocrlf=false \
    "$restore/checkpoint/all-branches.bundle" "$project"
if [ -d "$restore/checkpoint/main" ]; then
    cp -an "$restore/checkpoint/main/." "$project/"
fi
git -C "$project" diff --exit-code HEAD
```

The bundle contains the original Git history and worker refs. The `main` checkout carries checkpoint 147. `WORKTREES.json` identifies historical lanes by name, branch, and commit. Start new work in a fresh lane. For an older lane, restore just its recorded commit and matching overlay from `worktrees/NAME/` when you need it.

## 2. Restore the private prerequisites

Use the existing private [DW2 Drive folder](https://drive.google.com/drive/folders/1Afvl8346InFtaWv7yTGqfZg0WLlbfUSs). Copy the archive files you need to `~/Downloads/dw2`. The reference and runtime files remain local, under ignored project paths. The handoff includes the tracked compiler and checker wrappers.

| Drive area | File | SHA-256 |
| --- | --- | --- |
| `toolchain` | `ee-gcc-2.9-991111-linux-x86_64.tar.gz` | `c748a6de8b05a1f91257ba5881ea0c44a48c4092dd94f5946dfb05a54811680f` |
| `toolchain` | `toolchain-relocation-addon-v2.tar.gz` | `29c3b3548ae439c9a331ad21348e197b85cb42c2ac8dfc0034bc78ad80fc5545` |
| `toolchain` | `toolchain-compiler-variants-addon-v3.tar.gz` | `ec91d8b7796c81daff61a1afc6b9c72b6488ec91a3e17abd84d539b290d1e79d` |
| `toolchain` | `toolchain-compiler-991111-01-addon-v4.tar.gz` | `718ead451e68677fe5ca85e8c1b2f65f706a90d69936adf4a3069969f03becea` |
| `checkpoints` | `dw2-rebuilt-toolchain-v2.tar.gz` after joining parts 00 through 02 | `cb5108fee5b1a20ef1ba21783cd83042533c728a0c160dcac529893849702a47` |
| `reference` | `dw2-japan-reference.zip` | `33c5d3207b4901560660106c25279d3d5ab7b6368ce08fe99fd634b2892c34cd` |
| `checkpoints` | `dw2-sdk-assisted-008.zip` for a full census | `7db2021a0f4e5388c2c0bf20c60ec7a715d0fb8d09256fb3cd687e464be6fa95` |

Some downloads add a final `.tar`, `.gz`, or `.bin` suffix. The restore script recognizes the observed names, checks the archive hashes, and joins rebuilt parts 00 through 02 in order. Run it from the restored checkout.

```bash
cd "$project"
bash docs/local/restore_runtime.sh "$downloads"
```

The script extracts only `inputs/extracted/SLPM_620.05` from the reference ZIP and checks that it hashes to `e78b7c84f80a598af2366556139f2e0460dba63b6aed224aa785e91ec46a025e`. It copies the required runtime directories while preserving tracked wrappers and existing local files. Compilers and assemblers run through the bundled QEMU executable and i386 loader. The current matching census uses the Linux profiles.

## 3. Verify the checkpoint and start matching

Use the local verifier for committed changes against the full checkpoint 138 baseline. The first run builds the selected units. Subsequent runs reuse objects with unchanged inputs and run the authoritative checker again. Use a new empty output directory for every run and keep the cache outside the repository.

```bash
cd "$project"
base=0e2db6a907cf5c517541ae8a09c0b8e930126cdc
out=$(mktemp -d "$HOME/.cache/dw2/check.XXXXXX")
python3 docs/local/local_verify.py --base "$base" --out "$out" \
    --cache "$HOME/.cache/dw2/objects" --jobs 2
```

Review `$out/report.json` for fresh `MATCH`, `MISMATCH`, and `INVALID` results. The report covers the changed units. Unchanged functions retain the last full verification evidence. Shared headers, checker or toolchain changes, and unsupported ownership changes require a full build. After committing an intended change, run the verifier again. To record a new local checkpoint, pass the latest committed status checkpoint as `--previous` and supply the report for the current `HEAD`.

```bash
previous_status_commit=$(git log -1 --format=%H -- status/progress.json)
python3 docs/local/local_accept.py --previous "$previous_status_commit" \
    --checkpoint 148 --report "$out/report.json"
```

The example records checkpoint 148 after checkpoint 147. Use the next unused number for subsequent checkpoints. The acceptance tool writes status for review before you commit it. Specify `--expect SYMBOL` for each planned exact promotion when applicable. A source improvement may still produce a valid `MISMATCH`. Exact counts use the original address and full checker result.

For a clean full census, also download `dw2-sdk-assisted-008.zip` and run these commands. The tool rebuilds the SDK objects in `build/sdk_rebuild` and puts both reports under the local cache directory. The existing `src/legacy` inputs are included in Git.

```bash
cd "$project"
bash docs/local/restore_runtime.sh "$downloads" --full
full=$(mktemp -d "$HOME/.cache/dw2/full.XXXXXX")
python3 tools/rebuild_sdk_assisted.py --jobs 2 --report "$full/sdk.md"
python3 tools/verify_all.py --jobs 2 --out "$full/build" --status "$full/status"
```

Compare the totals and check failures in `$full/status/progress.json` against the checkpoint status. Follow `AGENTS.md` and `docs/PROCESS.md` for isolated function matching and exact-byte accounting. Open `~/src/dw2-decomp` in your local Codex workspace and use the restored `main` as the starting point for new worktrees. Keep commits local and use the established private Drive checkpoint path for backups.
