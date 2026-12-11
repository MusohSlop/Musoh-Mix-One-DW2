#!/bin/sh
# verify5.sh "WAVE SOURCES" "LEGACY ID PARTS": do these units still match the PS2, in all five releases? Run in a
# checkout on the Linux build guest (tools/pc_port/guest.sh), under the guest's lock:
#     flock /tmp/dw2-vm.lock sh tools/pc_port/verify5.sh "src/game_c/003_system/set_main_callback.c" "slot_E133"
# WAVE SOURCES are repo-relative unit sources (space separated); LEGACY ID PARTS pick legacy units by id
# ("slot_E133" for E/slot_E133@...). A game unit edited for the PC (under the DW2_PLATFORM == 1 guard) must still
# match in every release where it matched before: compare with the same check at the commit before the edit when a
# release fails. Outputs go to $OUT (default /tmp/verify5).
O=${OUT:-/tmp/verify5}
mkdir -p "$O"
for r in jp us eu fr de; do
  if [ $r = jp ]; then R=""; else R="--region $r"; fi
  if [ -n "$1" ]; then
    W=""; for s in $1; do W="$W --only-source $s"; done
    python3 tools/verify_all.py $R --jobs 3 --no-legacy --no-sdk --out "$O/vw_$r" $W > "$O/vw_$r.log" 2>&1
    echo "$r wave: $(tail -1 "$O/vw_$r.log" | cut -c1-200)"
    python3 - "$O/vw_$r/units.json" <<'PY' 2>/dev/null
import json, sys
try:
    u = json.load(open(sys.argv[1]))
    for x in (u.get('units') or [] if isinstance(u, dict) else u):
        bad = [f for f, v in (x.get('functions') or {}).items()
               if not (v.get('match') or v.get('exact') or v.get('result') == 'MATCH'
                       or v.get('status') in ('exact', 'exact-macro'))]
        if x.get('error') or bad:
            print('   !!', x.get('id'), (x.get('error') or '')[:300], bad[:6])
except Exception as e:
    print('   (units.json: %s)' % e)
PY
  fi
  if [ -n "$2" ]; then
    python3 - "$O/units_pick.json" $2 <<'PY'
import json, sys
u = json.load(open('config/units.json'))
u['units'] = [x for x in u['units'] if any(p + '@' in x['id'] for p in sys.argv[2:])]
json.dump(u, open(sys.argv[1], 'w'))
PY
    mkdir -p "$O/emptytree"
    python3 tools/verify_all.py $R --jobs 3 --no-sdk --units "$O/units_pick.json" --tree "$O/emptytree" \
        --out "$O/vl_$r" --status "$O/vl_status_$r" > "$O/vl_$r.log" 2>&1
    echo "$r legacy: $(tail -1 "$O/vl_$r.log" | cut -c1-230)"
  fi
done
