#!/bin/sh
# guest.sh NAME [COMMAND]: copy this checkout (tracked and untracked files, not ignored ones) into the Linux build
# guest's ~/wt/NAME, link the guest's toolchain, SDK rebuild results and extracted inputs there, then run COMMAND
# in it with LANE=NAME and OUT=/tmp/NAME (a lane's build and run outputs go under $OUT, never /tmp/lin or /tmp/ab,
# which belong to main).
#
# The guest is shared by main and the native-plan lanes (docs/pc_port/native/lanes/README.md). Anything that loads
# the processor for more than a minute (a pc_link build, a game run, a soak, verify5.sh) runs under the guest's
# lock, so lanes do not slow each other's timing-sensitive runs:
#     sh tools/pc_port/guest.sh native-vu0 'flock /tmp/dw2-vm.lock sh tools/pc_port/verify5.sh "src/x.c" ""'
#
# Works from any worktree: it copies the checkout it lives in.
set -e
NAME=$1; shift || true
[ -n "$NAME" ] || { echo "usage: guest.sh NAME [COMMAND]"; exit 2; }
cd "$(dirname "$0")/../.."
RT="${DW2_LOCAL_RUNTIME:-../local-runtime}"
K=${TMPDIR:-/tmp}/dw2-guest-$$; mkdir -p "$K" && cp "$RT/dw2-vm-ssh" "$RT/known_hosts" "$K/" && chmod 600 "$K/dw2-vm-ssh"
trap 'rm -rf "$K"' EXIT              # (ssh reads a known-hosts path with a space as two files)
SSH() { ssh -F /dev/null -i "$K/dw2-vm-ssh" -o BatchMode=yes -o ConnectTimeout=10 -o UserKnownHostsFile="$K/known_hosts" -o StrictHostKeyChecking=yes -p 22647 dw2@127.0.0.1 "$@"; }
# (without these every link silently leaves game functions as stubs: HANDOFF.md, "The guest's toolchain")
SSH 'test -s ~/wt/mainscratch/build/sdk_rebuild/results.json && test -e ~/wt/mainscratch/tools/ee-gcc/ee' || {
    echo "guest.sh: the guest's ~/wt/mainscratch is missing or incomplete (docs/pc_port/native/HANDOFF.md)" >&2; exit 2; }
git ls-files --cached --others --exclude-standard -z | tar cf - --null -T - | \
  SSH "rm -rf ~/wt/$NAME && mkdir -p ~/wt/$NAME/build ~/wt/$NAME/inputs /tmp/$NAME && cd ~/wt/$NAME && tar xf - && ln -sfn ~/wt/mainscratch/build/sdk_rebuild build/sdk_rebuild && ln -sfn ~/wt/mainscratch/inputs/extracted inputs/extracted && mkdir -p artifacts && ln -sfn ~/wt/mainscratch/artifacts/sdk_assisted artifacts/sdk_assisted && for d in ee-gcc ee-gcc-variants mips-binutils; do for e in ~/wt/mainscratch/tools/\$d/*; do [ -e tools/\$d/\$(basename \$e) ] || ln -s \$e tools/\$d/; done; done"
[ -n "$1" ] && SSH "cd ~/wt/$NAME && export LANE=$NAME OUT=/tmp/$NAME && $1"
exit 0
