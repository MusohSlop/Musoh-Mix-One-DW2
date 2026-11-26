cd /home/dw2/dw2-cache/s2
C=/home/dw2/dw2-cache/s2/bld/o11/gcc/cc1
for m in "$@"; do r="$m:"
for n in draw_event_flag msSePointEnv g_EventSetCinemaScope g_SetEventNameDynamic; do u=$(ls /home/dw2/wt/s2/src/game_c/*/$n.unit.json); u=${u%.unit.json}; u=${u#/home/dw2/wt/s2/}
s=$(DW2_P07OFF=1 DW2_SV=$m python3 t.py $u --cc1 $C 2>&1 | grep -E "^score|MATCH$|^error" | tr "\n" " " | grep -oE "check.py: [A-Z]+|score [0-9]+" | tail -2 | tr "\n" " ")
r="$r | $s"; done; echo "$r"; done
