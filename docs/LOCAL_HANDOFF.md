# Run DW2 matching on your PC

Use x86_64 Linux or Ubuntu 24.04 under WSL2. The pinned host binutils need glibc 2.38 or newer. Install Git, Python 3.11 or newer, `cpp` with C++ support, `tar`, and `unzip` in Linux. On Ubuntu 24.04 or Debian 13, `sudo apt install git python3 g++ tar unzip` supplies them. Keep the working tree on the Linux filesystem, such as `~/src/dw2-decomp`, so Git preserves executable modes and symlinks. On Windows, use your downloads folder to transfer archives into WSL and open the restored Linux folder as the project's working directory.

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

Download the five private archives below to `~/Downloads/dw2`. The handoff already includes the reconstructed compiler and SDK-assisted source archives in `prerequisites/`. Runtime and reference files stay under ignored paths on your PC.

| Download file | SHA-256 | Private Drive link |
| --- | --- | --- |
| `ee-gcc-2.9-991111-linux-x86_64.tar.gz` | `c748a6de8b05a1f91257ba5881ea0c44a48c4092dd94f5946dfb05a54811680f` | [Base toolchain](https://drive.google.com/file/d/1EYPNML1TbYGo9_9PMCYmLO_HeunFH869/view) |
| `toolchain-relocation-addon-v2.tar.gz` | `29c3b3548ae439c9a331ad21348e197b85cb42c2ac8dfc0034bc78ad80fc5545` | [Relocation tools](https://drive.google.com/file/d/1swkrIa7Q9LTRgy1QIANjOIeu69WokBK6/view) |
| `toolchain-compiler-variants-addon-v3.tar.gz` | `ec91d8b7796c81daff61a1afc6b9c72b6488ec91a3e17abd84d539b290d1e79d` | [Compiler variants](https://drive.google.com/file/d/14KfeI9YrX-wYpaRTPe-S9gtEiM8ULN-k/view) |
| `toolchain-compiler-991111-01-addon-v4.tar.gz` | `718ead451e68677fe5ca85e8c1b2f65f706a90d69936adf4a3069969f03becea` | [991111-01 compiler](https://drive.google.com/file/d/1V-cnYDz8YO3qJQ5KTuO_1_v7Gg-3-EUj/view) |
| `dw2-japan-reference.zip` | `33c5d3207b4901560660106c25279d3d5ab7b6368ce08fe99fd634b2892c34cd` | [Original reference](https://drive.google.com/file/d/1AxgqR0FZKHXIHXr157BOsO45gpLvn6A6/view) |

| Included prerequisite | SHA-256 |
| --- | --- |
| `prerequisites/dw2-rebuilt-toolchain-v2.tar.gz` | `cb5108fee5b1a20ef1ba21783cd83042533c728a0c160dcac529893849702a47` |
| `prerequisites/dw2-sdk-assisted-008-sources.zip` | `5265ac3950a7ae933201579c0b47fd01d70d33a70cf4f6c36ca2084222187df5` |

Checkpoint 152 and later also use the local `dw2-rebuilt-toolchain-recount.tar.gz` archive in the handoff downloads folder. Keep it with the other private prerequisites. Its SHA-256 is `5232ae189e1c831679410d76248f73adbda9d299896bd50ea872c9e8815326a9`.

The `2.9-ee-990721-olddor` profile (patches 07+08+11+12+13+14, 11-25) needs `dw2-rebuilt-toolchain-olddor-14.tar.gz` (SHA-256 `9e7c20d9efec6520b95993bcce75dadcf643ecf7913184f2620a47a01a6266e2`) and the `2.9-ee-990721-divnop-olddor` profile needs `dw2-rebuilt-toolchain-divnop-olddor-14.tar.gz` (SHA-256 `548b5eaae5b54833eee400f099f788eeae5fae8f64607dd8bd6630e425638a19`), both in the same folder. The `2.9-ee-990721-divnop-1104` profile (patches 02+15, 11-25) needs `dw2-rebuilt-toolchain-divnop-1104.tar.gz` (SHA-256 `aae5e6a6f9dd9244386f56ca63b73a9a55b5310951429c1cb081ec4ea0681522`), in the same folder.

The restore script recognizes the extra extensions some downloads add and checks each archive's hash. It can also read the older split reconstructed compiler and original SDK backup when those are already available on your PC.

```bash
cd "$project"
bash docs/local/restore_runtime.sh "$downloads" --bundled "$restore/checkpoint/prerequisites"
```

The script extracts only `inputs/extracted/SLPM_620.05` from the reference ZIP and checks that it hashes to `e78b7c84f80a598af2366556139f2e0460dba63b6aed224aa785e91ec46a025e`. It copies the required runtime directories while preserving tracked wrappers and existing local files. Compilers and assemblers run through the bundled QEMU executable and i386 loader. The current matching census uses the Linux profiles.

## 3. Verify the checkpoint and start matching

Check each candidate address against the latest verified ledger. Run the check again before integrating a lane. A protected address exits with status 1.

```bash
python3 docs/local/check_targets.py --status-ref main 0x218508
python3 docs/local/check_targets.py --status-ref main --range main local/lane
```

Use the local verifier for committed changes against the most recent full verification baseline. The first run builds the selected units. Subsequent runs reuse objects with unchanged inputs and run the authoritative checker again. Use a new empty output directory for every run and keep the cache outside the repository.

```bash
cd "$project"
base=$(python3 -c 'import json; print(json.load(open("status/progress.json"))["last_full_verification"]["commit"])')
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

For a clean full census, restore the bundled SDK source inputs with `--full`. The tool rebuilds the SDK objects in `build/sdk_rebuild` and puts both reports under the local cache directory. The existing `src/legacy` inputs are included in Git.

```bash
cd "$project"
bash docs/local/restore_runtime.sh "$downloads" --bundled "$restore/checkpoint/prerequisites" --full
full=$(mktemp -d "$HOME/.cache/dw2/full.XXXXXX")
python3 tools/rebuild_sdk_assisted.py --jobs 2 --report "$full/sdk.md"
python3 tools/verify_all.py --jobs 2 --out "$full/build" --status "$full/status"
```

Compare the totals and check failures in `$full/status/progress.json` against the checkpoint status. Follow `AGENTS.md` and `docs/PROCESS.md` for isolated function matching and exact-byte accounting. Open the restored folder in your local Codex workspace. On Windows, run Codex from the WSL Linux environment so builds use the Linux toolchain and filesystem. Reuse a small set of sparse worktrees for active matching lanes. Save verified checkpoints in local Git and keep any backup copies on your PC.
