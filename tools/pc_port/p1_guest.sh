#!/bin/sh
# Copy the phase 1 data tools, inventories, headers and every src/**/_data.* file into the build
# guest's ~/wt/p1 (toolchain and inputs are links into ~/wt/mainscratch), then run a command there.
#   sh tools/pc_port/p1_guest.sh 'python3 tools/data_check.py src/game_c/025_dispunit/_data.c'
set -e
cd "$(dirname "$0")/../.."
RT=../local-runtime
SSH="ssh -F /dev/null -i $RT/dw2-vm-ssh -o BatchMode=yes -o ConnectTimeout=10 -o UserKnownHostsFile=$RT/known_hosts -o StrictHostKeyChecking=yes -p 22647 dw2@127.0.0.1"
$SSH 'mkdir -p ~/wt/p1/tools ~/wt/p1/inputs && cd ~/wt/p1 && ln -sfn ~/wt/mainscratch/tools/ee-gcc tools/ee-gcc && ln -sfn ~/wt/mainscratch/inputs/extracted inputs/extracted'
{ echo tools/check.py; echo tools/mips_reloc.py; echo tools/cc.py; echo tools/mdebug.py; echo tools/data_units.py
  echo tools/data_check.py; echo tools/data_check_all.py; echo config/tu_map.json; echo config/data_inventory.json
  echo config/regions; echo include; find src -name '_data.*'; } | while read -r p; do [ -e "$p" ] && echo "$p"; done \
  | tar cf - -T - | $SSH 'cd ~/wt/p1 && tar xf -'
[ -n "$1" ] && $SSH "cd ~/wt/p1 && $1"
