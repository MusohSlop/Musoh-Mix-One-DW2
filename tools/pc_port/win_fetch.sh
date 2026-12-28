#!/bin/sh
# Build a native Windows game on the local guest, then fetch it for replays.
# Use "unified" for the x64 game or a release key for a legacy x86 comparison.
# Always choose a separate destination from the playable installation.
set -eu
if [ "$#" != 3 ]; then
    echo "usage: win_fetch.sh LANE unified|jp|us|eu|fr|de DEST" >&2
    exit 2
fi
NAME=$1; REG=$2; DEST=$3
case "$NAME" in
    ''|*[!a-zA-Z0-9_-]*) echo "Expected a guest lane name" >&2; exit 2 ;;
esac
case "$REG" in
    unified)
        files="dw2.exe dw2-launcher.exe"
        build='sh port/host_windows/build_unified.sh "$B/win" "$B/work" "$evidence"'
        ;;
    jp|us|eu|fr|de)
        files="dw2.exe dw2-$REG.exe dw2-launcher.exe"
        build='python3 tools/pc_port/pc_link.py --out "$B/link" --evidence "$evidence/link-$r" --region "$r" --jobs 6 &&
               sh port/host_windows/build.sh "$B/win" "$B/link" "$r"'
        ;;
    *) echo "Unknown build target: $REG" >&2; exit 2 ;;
esac
mkdir -p "$DEST"
DEST=$(cd "$DEST" && pwd)
cd "$(dirname "$0")/../.."
# The same lane can build more than one target. A failed build must never
# let the previous run's executable be copied into a comparison directory.
B="/tmp/$NAME/winbuild/$REG"
sh tools/pc_port/guest.sh "$NAME" "
    set -e
    exec 9>/tmp/dw2-vm.lock
    flock 9
    B=$B
    r=$REG
    evidence=\$HOME/regions
    [ -d \"\$evidence\" ] || evidence=/tmp/regions
    mkdir -p \"\$B\"
    ( $build ) >\"\$B/build.log\" 2>&1 || { tail -24 \"\$B/build.log\"; exit 1; }
    for f in $files; do test -s \"\$B/win/\$f\"; done
"
RT="${DW2_LOCAL_RUNTIME:-../local-runtime}"
K=$(mktemp -d "${TMPDIR:-/tmp}/dw2-fetch.XXXXXXXX")
cp "$RT/dw2-vm-ssh" "$RT/known_hosts" "$K/" && chmod 600 "$K/dw2-vm-ssh"
trap 'rm -rf "$K"' EXIT
for f in $files; do
  scp -q -F /dev/null -i "$K/dw2-vm-ssh" -o BatchMode=yes -o UserKnownHostsFile="$K/known_hosts" \
      -o StrictHostKeyChecking=yes -P 22647 "dw2@127.0.0.1:$B/win/$f" "$DEST/"
done
ls -la "$DEST"
