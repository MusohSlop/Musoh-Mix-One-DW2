#!/bin/sh
# Check both card layouts, the paged pickup path and rejected loads without game data.
set -eu
out=${1:?usage: sh tools/pc_port/check_card_write.sh output-directory}
mkdir -p "$out"
card=src/game_c/050_memcard
python3 -B tools/pc_port/save_text.py --check
for width in 32 64; do
    for region in 0 1 2 3 4; do
        test="$out/card-$width-$region"
        gcc -m"$width" -O2 -fno-strict-aliasing -Wno-discarded-qualifiers -Iinclude -idirafter port/include \
            -DDW2_PLATFORM=1 -DDW2_REGION="$region" ${CFLAGS:-} port/tests/card_write.c \
            "$card"/Mc2InitWorkBuffer*.c "$card"/Mc2Open.c "$card"/Mc2ExtSysMakeOpen.c \
            "$card"/Mc2GetMcResult.c "$card"/Mc2GetMcType.c "$card"/MMcOpenSub.c \
            "$card"/Mc2ExtGameMakeOpen*.c "$card"/Mc2ExtGameMakeWrite*.c \
            "$card"/Mc2ExtGameLoadRead*.c "$card"/MMcLoadGame2.c "$card"/MMcLoad2Game2.c -o "$test"
        "$test"

        test="$out/messages-$width-$region"
        gcc -m"$width" -O2 -Werror -Wno-discarded-qualifiers -Iinclude -idirafter port/include \
            -DDW2_PLATFORM=1 -DDW2_REGION="$region" ${CFLAGS:-} port/tests/save_messages.c \
            "$card"/Mc2InitData.c "$card"/MusouMCardKPuts.c -o "$test"
        "$test"
    done
    echo "$width-bit profile, icon, load, retry and message checks passed, including battle saves where supported"
done
