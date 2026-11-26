#!/bin/bash
# r.sh UNIT SRC NAME [lo hi] : score + full side-by-side for offsets lo..hi (hex)
cd /home/dw2/wt/s3
U=$1; F=$2; N=$3; LO=${4:-0}; HI=${5:-fff}
python3 docs/local/s3_tools/t.py $U $F $N
SYM=$(basename $U)
ADDR=$(python3 -c "import json;print(json.load(open('$U.unit.json'))['functions'][0])")
python3 tools/diff.py /home/dw2/dw2-cache/s3/$SYM/$N/trial.o --symbol ${T_SYM:-$SYM} --original-address $ADDR --relocate --context 400 --width 44 | python3 /home/dw2/dw2-cache/s3/r48/flt.py $LO $HI
