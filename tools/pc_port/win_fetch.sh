#!/bin/sh
# win_fetch.sh NAME REGION DEST: build this checkout's Windows program for one release on the Linux build guest
# (synced to ~/wt/NAME by guest.sh, built under /tmp/NAME/winbuild) and copy dw2.exe, dw2host.dll and dw2-REGION.elf
# into DEST on this PC, for tools/pc_port/tick_ab_win.ps1 (lockstep runs on the PC's own GPU; the guest draws with
# a software Vulkan driver and is several times slower). Works from any worktree.
#     sh tools/pc_port/win_fetch.sh p3 us "/f/Claude Decomps/DW2/testruns/bin-main"
set -e
NAME=$1; REG=$2; DEST=$3
[ -n "$DEST" ] || { echo "usage: win_fetch.sh NAME REGION DEST"; exit 2; }
cd "$(dirname "$0")/../.."
sh tools/pc_port/guest.sh "$NAME" "B=/tmp/$NAME/winbuild; mkdir -p \$B && python3 tools/pc_port/pc_link.py --out \$B/pc-$REG --evidence /tmp/regions/link-$REG --region $REG --jobs 6 > \$B/link.log 2>&1 && sh port/host_windows/build.sh \$B/win \$B/pc-$REG $REG > \$B/build.log 2>&1 && rm -rf \$B/pc-$REG && ls \$B/win/dw2.exe \$B/win/dw2host.dll \$B/win/dw2-$REG.elf > /dev/null || { tail -3 \$B/link.log \$B/build.log; exit 1; }" 2>&1 | grep -v "in the future" || true
RT="/f/Claude Decomps/DW2/local-runtime"
K=${TMPDIR:-/tmp}/dw2-fetch-$$; mkdir -p "$K" && cp "$RT/dw2-vm-ssh" "$RT/known_hosts" "$K/" && chmod 600 "$K/dw2-vm-ssh"
trap 'rm -rf "$K"' EXIT
mkdir -p "$DEST"
for f in dw2.exe dw2host.dll dw2-$REG.elf; do
  scp -q -F /dev/null -i "$K/dw2-vm-ssh" -o BatchMode=yes -o UserKnownHostsFile="$K/known_hosts" \
      -o StrictHostKeyChecking=yes -P 22647 "dw2@127.0.0.1:/tmp/$NAME/winbuild/win/$f" "$DEST/"
done
ls -la "$DEST"
