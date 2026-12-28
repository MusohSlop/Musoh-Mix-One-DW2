#!/bin/sh
# Run from the project root on the Linux build guest. These tests do
# not need game data, a display, physical pads or a running Steam client.
set -eu
out=${1:?usage: sh tools/pc_port/check_controllers.sh output-directory}
mkdir -p "$out"
for width in 64 32; do
    if [ "$width" = 64 ]; then arch=x86_64; else arch=i686; fi
    gcc -m"$width" -O2 -ffunction-sections -fdata-sections -Iport/include -Iinclude \
        -DDW2_PLATFORM=1 -DDW2_REGION=1 port/tests/prompt_clock.c port/src/prompts.c \
        -Wl,--gc-sections -lm -o "$out/clock-$width"
    "$out/clock-$width"

    gcc -m"$width" -O2 -fno-strict-aliasing -Wall -Werror -Iport/include -Iinclude \
        -DDW2_PLATFORM=1 port/tests/title_start.c src/legacy/slot-A/src/slot_A22.c \
        -o "$out/title-$width"
    "$out/title-$width"

    gcc -m"$width" -O1 -ffunction-sections -fdata-sections -Iport/include \
        -Iport/host_linux -Iport/host_windows -DDW2_HOST_LINUX port/tests/linux_input.c \
        -ldl -lpthread -Wl,--gc-sections -o "$out/linux-$width"
    env -u SDL_GAMECONTROLLER_USE_BUTTON_LABELS SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy \
        "$out/linux-$width"

    "$arch-w64-mingw32-gcc" -Wall -Werror -O2 -Iport/include -D_WIN32_WINNT=0x0A00 \
        -D__USE_MINGW_ANSI_STDIO=1 -DDW2_HOST_WINDOWS port/tests/windows_input.c \
        -lsetupapi -o "$out/windows-$width.exe"
    WINEDEBUG=-all wine "$out/windows-$width.exe"
    echo "$width-bit pad, prompt and replay clock tests passed"
done
