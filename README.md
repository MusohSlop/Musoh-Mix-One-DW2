# Musoh Mix One - DW2

A matching decompilation of the Japanese PS2 release of Dynasty Warriors 2 (Shin Sangoku Musou, SLPM_620.05) and a native PC port for Windows, Linux and Steam Deck.

## PC port v0.2

[Download v0.2](https://github.com/MusohSlop/Musoh-Mix-One-DW2/releases/tag/v0.2) and extract the archive for your platform into a writable folder. Place your own supported disc image in `game files`. No game images are included.

- **Windows x64** • Run `DW2 Launcher.exe` and select Play.
- **Linux x64** • Run `Dynasty Warriors 2.sh`.
- **Steam Deck** • Extract in Desktop Mode and add `Dynasty Warriors 2.sh` as a non-Steam game. Leave forced compatibility off.

When updating, back up your existing `save folder` and settings first. Keep your original game files separate from the release download.

## Source and documentation

The [port](port/) shares the [decompiled game code](src/) and [headers](include/). Download [Musoh Mix One - DW2 PC Port Source](https://github.com/MusohSlop/Musoh-Mix-One-DW2/releases/download/v0.2/DW2-v0.2-PC-Port-Source.zip) for both, or [DW2 Decompiled Source](https://github.com/MusohSlop/Musoh-Mix-One-DW2/releases/download/v0.2/DW2-Decompiled-Source.zip) for the matching project alone. Native builds need local game data and toolchains. The source downloads contain no disc images.

- [Matching progress](status/progress.json) and [function inventory](functions.csv)
- [Matching setup](docs/MATCHING_SETUP.md) and [verification handoff](docs/LOCAL_HANDOFF.md)
- [Native PC port plan](docs/pc_port/NATIVE_PLAN.md) and [Windows build notes](port/host_windows/README.md)
- [Regional comparison notes](regional-research/DW2_region_port_estimate.md)

Build and verification use game data supplied locally.

## Credits

**MichaelMusou** created the original Dynasty Warriors 2 cheats adapted for the [Modifications menu](port/MODIFICATIONS%20CREDITS.txt).
