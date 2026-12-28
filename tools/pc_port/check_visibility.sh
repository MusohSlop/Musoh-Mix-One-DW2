#!/bin/sh
# No game data or player saves. Run from the checkout root.
set -eu
out=${1:?usage: sh tools/pc_port/check_visibility.sh output-directory}
mkdir -p "$out"
flags="-O2 -msse2 -mfpmath=sse -fno-strict-aliasing -ffunction-sections -fdata-sections -Iinclude -Iport/include -DDW2_PLATFORM=1 -DDW2_REGION=1 ${CFLAGS:-}"
for width in 32 64; do
    dir="$out/visibility$width"
    mkdir -p "$dir"
    g++ -m"$width" $flags -std=gnu++98 -c port/tests/display_sort.cpp -o "$dir/sort.o"
    g++ -m"$width" $flags -std=gnu++98 -c src/legacy/slot-A/src/slot_A181.cpp -o "$dir/rank.o"
    g++ -m"$width" $flags -std=gnu++98 -c src/legacy/slot-B/artifacts/slot_B_resume053/displist_refcount.cpp -o "$dir/append.o"
    gcc -m"$width" $flags port/tests/visibility.c port/src/disp_slots.c port/src/mods.c port/src/vu0lib.c \
        port/src/native_stage.c src/legacy/slot-B/src/slot_B_sight.c \
        src/game_c/025_dispunit/InitDispData.c src/game_c/025_dispunit/InitDispList.c \
        "$dir/sort.o" "$dir/rank.o" "$dir/append.o" -Wl,--gc-sections -lm -o "$dir/test"
    DW2_SAVES=$(mktemp -d "$dir/save.XXXXXXXX") DW2_NOMODS=1 "$dir/test"
    gcc -m"$width" $flags -DTI=V4SI port/tests/unit_view.c src/legacy/slot-B/src/slot_B_viewxz.c \
        src/legacy/slot-B/src/slot_B_viewhorse.c port/src/camera.c -Wl,--gc-sections -o "$dir/unit_view"
    "$dir/unit_view"
    gcc -m"$width" $flags -DTI=V4SI -malign-double port/tests/unit_hits.c port/src/disp_slots.c \
        -Wl,--gc-sections -lm -o "$dir/unit_hits"
    "$dir/unit_hits"
    gcc -m"$width" $flags -DTI=V4SI -malign-double \
        -DsceVu0FTOI0Vector=dw2m_FTOI0Vector -DsceVu0ITOF0Vector=dw2m_ITOF0Vector \
        -DsceVu0OuterProduct=dw2m_OuterProduct -DsceVu0Normalize=dw2m_Normalize \
        -DsceVu0ScaleVector=dw2m_ScaleVector -DsceVu0DivVector=dw2m_DivVector \
        port/tests/unit_lines.c port/src/vu0lib.c \
        src/game_c/032_fobcon/SetULine.c src/game_c/032_fobcon/LinkULineList.c \
        src/game_c/036_collisionf/CollisionDetectUnitLine.c src/game_c/036_collisionf/DetectULine.c \
        src/legacy/slot-B/src/slot_B_alloc.c src/legacy/slot-B/src/slot_B_linkpoly_exact.c \
        src/legacy/slot-B/src/slot_B_detectuline.c -Wl,--gc-sections -lm -o "$dir/unit_lines"
    "$dir/unit_lines"
    gcc -m"$width" $flags -DTI=V4SI -malign-double port/tests/model_slot.c \
        src/game_c/009_gsfunc/GsInitCoordinate2.c -Wl,--gc-sections -o "$dir/model_slot"
    "$dir/model_slot"
    gcc -m"$width" $flags -DTI=V4SI -malign-double port/tests/event_model.c \
        -Wl,--gc-sections -o "$dir/event-model"
    "$dir/event-model"
    for region in 1 2; do
        gcc -m"$width" $flags -UDW2_REGION -DDW2_REGION=$region -DTI=V4SI -malign-double \
            port/tests/event_view.c -Wl,--gc-sections -o "$dir/event-$region"
        "$dir/event-$region"
        gcc -m"$width" $flags -UDW2_REGION -DDW2_REGION=$region -DTI=V4SI -malign-double \
            port/tests/event_camera.c port/src/vu0lib.c -Wl,--gc-sections -lm -o "$dir/event-camera-$region"
        "$dir/event-camera-$region"
        gcc -m"$width" $flags -UDW2_REGION -DDW2_REGION=$region -DTI=V4SI -malign-double \
            port/tests/event_stage.c port/src/vu0lib.c -Wl,--gc-sections -lm -o "$dir/event-stage-$region"
        "$dir/event-stage-$region"
    done
    echo "$width-bit event model scale, NTSC and PAL cutscene framing, camera state, stage selection and animated bars passed"
    echo "$width-bit model slot, unit entry, release, pivot, hit and path collision checks passed"
done
