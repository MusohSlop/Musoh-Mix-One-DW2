#!/bin/sh
# Copy the working tree (tracked and untracked, not ignored) into the build guest's ~/wt/p2, link the
# guest's SDK rebuild results there, then run a command in it.
#   sh tools/pc_port/p2_guest.sh 'python3 tools/pc_port/pc_syntax.py --out /tmp/p2'
set -e
cd "$(dirname "$0")/../.."
RT=../local-runtime
SSH="ssh -F /dev/null -i $RT/dw2-vm-ssh -o BatchMode=yes -o ConnectTimeout=10 -o UserKnownHostsFile=$RT/known_hosts -o StrictHostKeyChecking=yes -p 22647 dw2@127.0.0.1"
git ls-files --cached --others --exclude-standard -z | tar cf - --null -T - | \
  $SSH 'rm -rf ~/wt/p2 && mkdir -p ~/wt/p2/build ~/wt/p2/inputs && cd ~/wt/p2 && tar xf - && ln -sfn ~/wt/mainscratch/build/sdk_rebuild build/sdk_rebuild && ln -sfn ~/wt/mainscratch/inputs/extracted inputs/extracted && mkdir -p artifacts && ln -sfn ~/wt/mainscratch/artifacts/sdk_assisted artifacts/sdk_assisted && for d in ee-gcc ee-gcc-variants; do for e in ~/wt/mainscratch/tools/$d/*; do [ -e tools/$d/$(basename $e) ] || ln -s $e tools/$d/; done; done'
[ -n "$1" ] && $SSH "cd ~/wt/p2 && $1"
