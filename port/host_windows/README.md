# DW2 on Windows

The Windows x64 release has one game, `dw2.exe`, and an optional settings
window, `DW2 Launcher.exe`. Both identify releases from the boot filename on
each disc. One disc is enough. Additional discs make more text and audio
choices available without installing another game program.

## Build the shared x64 game

Set `OUT` to a local build directory. Run the following command from the
repository root on the Linux build guest. Here, `$HOME/regions` contains
the verified `link-jp`, `link-us`, `link-eu`, `link-fr` and `link-de`
directories, each with its own `objects.json`. Only the build needs these
files. The player supplies one or more disc images.

```sh
JOBS=8 sh port/host_windows/build_unified.sh "$OUT/win64" "$OUT/work64" "$HOME/regions"
```

Use fresh output and working directories. The guest needs the x86-64 MinGW-w64
compiler and binutils, the Linux native compiler, Vulkan headers and
`glslangValidator`. See [How it works](#how-it-works) below.

| Build output | Installed name | Purpose |
|---|---|---|
| `win64/dw2.exe` | `dw2.exe` | The game for all five releases |
| `win64/dw2-launcher.exe` | `DW2 Launcher.exe` | Optional settings, disc selection and Play |
| `work64/host/dw2.exe` | Keep in the build tree | Same game with full debug information |
| `work64/shared/unified.json` | Keep in the build tree | Shared unit, dispatch and initializer counts |

The installed game retains the COFF names used for crash reports. Keep
`dw2.ini`, `game files`, `save folder`, controller files and any existing
`saves\card1` in place when updating. The shared program replaces the old
`dw2.exe` bootstrapper and all five `dw2-REGION.exe` files.

### Development and legacy builds

`pc_link.py` still checks each release against its own PS2 link evidence.
`pc_win.py` applies the resolved names and Microsoft x64 calling conventions.
For a host-only edit, rebuild the Windows host against an existing, current
shared link. Rebuild from the start after changing game sources or headers.

```sh
sh port/host_windows/build.sh "$OUT/win64" "$OUT/work64/shared" unified "$OUT/work64/host"
```

Single-release builds remain useful as a comparison and for x86. Use a
separate directory for them. The following example builds a US x86 game.
Add `--m64` to the first command for a single-release x64 reference.

```sh
python3 tools/pc_port/pc_link.py --region us --evidence "$HOME/regions/link-us" --out "$OUT/pc-us" --jobs 6
sh port/host_windows/build.sh "$OUT/split" "$OUT/pc-us" us
```

### Checks

- `python3 -B tools/pc_port/check_unified.py "$OUT/test"` builds a small
  native link test with synthetic inputs. Run `test-regions.exe` once with each
  `DW2_TEST_REGION` value from 0 to 4. It checks shared calls, selected functions,
  parameter and return types, pointer offsets into literals and constructor
  order. It also checks MinGW pointer cells with matching names that refer
  to different data in different releases.
- Compile the launcher test on the guest using the resource file from the x64
  build. Run it on Windows in an empty test folder. Supply an optional path to
  all five discs to check the real language list as well. The test creates
  its own temporary images and settings and never edits the supplied discs.

```sh
x86_64-w64-mingw32-gcc -O2 -Wall -DDW2_UNIFIED -D_WIN32_WINNT=0x0A00 \
  -D__USE_MINGW_ANSI_STDIO=1 -Iport/include -Iport/host_windows \
  port/tests/windows_languages.c "$OUT/work64/host/settings.res.o" \
  -lcomctl32 -lshell32 -lole32 -lgdi32 -luser32 -static -o "$OUT/test/test-languages.exe"
```

- For a real game replay use `tools/pc_port/tick_ab_win.ps1` with `-Bin`, a
  fresh `-Tag`, `-Region` and `-GameFiles`. Each run has an isolated save folder.
  Run `tools/pc_port/ab_compare_win.ps1 A B` on the replay folders to check
  both captures and simulation digests. Use `-Mode Frames` when the executables
  have different address layouts and `-Mode Ticks` for runs without pictures.
  On the guest, `WIN_MODE=shared` requires the shared program in regional
  and crowd replays. `WIN_MODE=split` selects the older programs. For the
  image audit, pass `--win "$OUT/win64" --win-mode shared` to
  `final_audit.py image`. Cross-width digest comparisons also need matching
  address and allocation maps. A single-release map cannot describe the shared file.

## Run

Put your own discs in `game files` beside `dw2.exe`, or choose a folder in
the launcher. The old `gamefiles` folder works too. The game and launcher
scan that folder and its immediate subfolders for a raw data track
(`.bin`, 2352 bytes per sector) or an ISO (`.iso`, 2048 bytes per sector).
File and directory names can vary. An optional image named `undub*.iso`
supplies extra voices and movies.

Choose `game=us`, `eu`, `jp`, `fr` or `de` in `dw2.ini`, or set `DW2_GAME`.
Automatic selection prefers US, Europe, Japan, France, then Germany. A missing
preference falls back to the first available release. `DW2_GAMEFILES` pins a
single image directly for testing.

All five releases use the US simulation rate of about 60 ticks per second.
Frame rate options are the same on every disc. European English, French
and German retain their 512-line picture, text, sound banks and movies.

The game writes messages to `dw2.log` beside the executable and echoes them
to the terminal if started from one. A language change appends to the same
log. A normal launch starts a new log.

| Keyboard | PS2 pad |
|---|---|
| arrows | directional buttons |
| W A S D | left stick |
| J / K (or Space) / L / I | square / cross / circle / triangle |
| Q / E | L1 / R1 |
| 1 / 3 | L2 / R2 |
| Enter / Backspace | start / select |
| Z / C | L3 / R3 |
| Alt+Enter or F11 | a window, or the whole screen (`window` below says which kind) |
| F5 / F6 | internal resolution down / up (Vulkan renderer) |
| F7 | frame rate (30, 60, 120, 240 on x64, unlocked) |
| F12 | screenshot (`screenshots\`), at the internal resolution |

## Leaving a battle

Press Start and choose **Exit Battle** below Fight. The confirmation starts
on Cancel. Choosing Exit Battle again uses the existing game abort path
and returns to the mode selection screen without saving the current battle.
The pre-battle list is unchanged.

## Picture settings

`dw2.ini` beside the program holds them (it is written with the defaults at the first start); the function keys
change them while the game runs and save them. An environment variable overrides the file. The game's own
option screen has them as well: Options > GRAPHICS shows RESOLUTION, FRAME RATE, SCREEN
MODE, VSYNC, ASPECT RATIO and ANTI-ALIASING, changed with left and right like the rows of the other pages, and DEFAULT there puts
them back (resolution `auto`, 60, a window, no vsync, 4:3, AA off). GRAPHICS stands in the main option menu where the PS2
game has SCREEN ADJUST, which moves the picture on a television and has nothing to move here.

| `dw2.ini` | Variable | Values |
|---|---|---|
| `resolution` | `DW2_RESOLUTION` | `1` to `6` times 640x448 (`5` is 3200x2240, `6` is 3840x2688), or `auto` (default) to fit your screen. Higher numbers give a sharper picture but need a faster graphics card |
| `fps` | `DW2_FPS` | `30`, `60` (default), `120`, `240` (battles, x64, experimental), or `unlocked`. Higher numbers give smoother motion but need a faster PC. The game speed stays the same. Both `120` and `unlocked` use interpolation. The `240` option samples animation clips and the camera separately, then draws the scene for each sample. It needs Vulkan pose and terrain compute and works across the Unit Count and Fog sliders. For full crowds and an unobstructed view, set Unit Count to 100% and Fog to 0%. Use vsync off or a 240 Hz display. Unsupported scenes and cuts use the original fields. |
| `vsync` | `DW2_VSYNC` | `1` keeps the picture in step with your screen, and the frame rate is never higher than the screen can show. `0` (default) can make the controls respond faster: the newest picture is shown at each refresh, without tearing |
| `volume` | `DW2_VOLUME` | The loudness of the whole game, `0` to `100` (default). The game's own BGM and SE volumes are in its option screen |
| `gamefiles` | | the folder your disc images are looked for in (and the folders inside it): a full path, or empty (default) for the folder `game files` beside the program (`gamefiles`, as it was first called, is taken when there is no `game files`) |
| `antialiasing` | `DW2_AA` | Smooths jagged edges: `off` (default), `fxaa` (fastest), `msaa2x` or `msaa4x` (cleaner, but they need a faster graphics card). Legacy `2x` and `4x` select the corresponding MSAA modes. Options > GRAPHICS shows the supported choices. If a mode is unsupported the renderer selects the next lighter available mode and logs it. |
| `aspect` | `DW2_ASPECT` | The shape of the picture: `4:3` (default, as on the PS2), `16:10` (a Steam Deck's screen), `16:9` or `21:9`. Wider shapes show more of the scene at the sides. Nothing is stretched: the battle HUD moves out to the corners, other 2D stays in the middle 4:3, and a 4:3 background picture has black beside it |
| `prompts` | `DW2_PROMPTS` for replays | `auto` (default), `playstation`, `xbox`, `switch`, `steam`, `keyboard` or `original`. The in-game setting is under Options > GAME OPTIONS > BUTTON PROMPTS. |
| `keys`, `buttons` | | Sixteen numbers each in the order given in the file. Keys use Windows virtual-key numbers. Controller codes 0–17 cover standard buttons and triggers. Codes 18–23 select the extra Steam Controller buttons below. Delete the two lines to restore defaults. Battle actions are in Options > CONTROLLER > EDIT. |
| `voice` | `DW2_VOICE` | the disc the voices come from: `disc` (default: English, the game's own disc or, for a French or German game, an English disc found under `gamefiles\`), `us` or `eu` (that disc's), or `undub` (Japanese, below). Also Options > SOUND > VOICE; it holds from the moment the option screen is left |
| `movies` | `DW2_MOVIES` | `original` (default) or `subtitled` (the UNDUB's character movies: Japanese sound, English subtitles). Also Options > GAME OPTIONS > MOVIES |
| `camera_stick` | `DW2_CAMERA_STICK` | `1` (default): the right stick turns the camera during battle. `0`: the camera works as on the PS2. Also Options > CONTROLLER > CAMERA STICK |
| `camera_speed_x`, `camera_speed_y` | `DW2_CAMERA_SPEED_X`, `DW2_CAMERA_SPEED_Y` | How fast the right stick turns the camera left and right (`x`) and tilts it up and down (`y`): `0` (slowest) to `15` (fastest), `7` by default. Also Options > CONTROLLER > CAMERA SPEED X and CAMERA SPEED Y |
| `window` | `DW2_WINDOW` | `window` (default), `fullscreen` or `borderless`. The last two both fill the screen. `borderless` makes it easier to switch to other programs. `fullscreen` gives the game the screen for itself if the graphics driver allows it, and leaves the screen when another program comes to the front |

### The launcher

`DW2 Launcher.exe` and the game use the same disc reader in `disc_id.h`.
The top line says whether the game is ready to play, with the discs found and
their folder below it. **Change folder** selects another one. One game disc
enables **Play**. VOICES and MOVIES need the optional UNDUB disc.

**Save** writes the selected settings to `dw2.ini`. **Play** saves first,
then starts `dw2.exe`. Both keep other settings, including custom controller
bindings, and a value the window has no entry for (`voice=eu`) or whose disc
is missing. A failed write leaves the previous file intact.

### Languages

The game shows these rows when the installed discs offer a choice.

* **TEXT** on the SOUND page selects a disc's text. US and European English
  are separate choices when both are installed. After the choice settles,
  the same shared game restarts and returns to this row. The old window
  stays available during startup. A temporary memory mapping carries the
  live profile and battle record between compatible releases. Switching
  to or from Japanese loads the target disc's own profile instead.
  The choice is stored as `game=` in `dw2.ini`.
* **VOICE** on the SOUND page changes the voice track after leaving
  Options. Japan uses its own sound banks. The US and European English
  releases share English recordings. France and Germany use those
  recordings when either English disc is available, or their own voices
  otherwise. The English recordings lack one line per officer that the
  French and German discs include. An UNDUB disc supplies Japanese voices
  for all four Western releases. For German text and Japanese voices, set
  `game=de` and `voice=undub`.
* **MOVIES** on the GAME OPTIONS page selects original movies or the
  UNDUB disc's subtitled character movies.

### Voices and movies of the UNDUB

The UNDUB (`Dynasty Warriors 2 (U) UNDUB v1.4`, an xdelta patch for the US disc) gives the US game Japanese voices
and character movies with Japanese sound and English subtitles. The port uses it as a second disc image beside
yours. Make that image once from your own US data track and the patch:

    python tools/pc_port/apply_xdelta.py "Dynasty Warriors 2 (U) UNDUB v1.4 bin2iso.xdelta" disc.bin gamefiles/us/undub.iso

(the patch only applies to the US disc's `.bin`; every part is checked against the patch's own checksums). With
`gamefiles\us\undub.iso` there (any folder under `gamefiles\` will do), VOICE offers JAPANESE to the
US, European, French and German games and SUBTITLED movies to every game.

The Vulkan renderer needs a GPU with Vulkan 1.3; without one the program says so and ends (the software GS and
the GDI picture went with the native plan, step 6).

### Controllers

The game reads player one, shared with the keyboard. For a non-Steam shortcut, keep
`DW2 Launcher.exe` as the target and use a Steam Input layout with gamepad controls.
Press Start on the controller you want to use. An idle Xbox pad can stay connected.

Leave `DW2_STEAM_CONTROLLER` unset for automatic routing. DW2 uses
[Steam's gamepad information](https://partner.steamgames.com/doc/features/steam_controller/steam_input_gamepad_emulation_bestpractices)
when available to select the Steam Controller's mapped slot. Even if Steam presents both
pads as Xbox controllers, a button press, trigger pull or deliberate stick movement can
select a different pad. DW2 remembers the selection between presses, keeps rumble on the
selected pad and uses the Steam layout for remapped controls.

The dual-stick Steam Controller also works directly over its Puck, USB or Bluetooth.
An empty Puck slot stays unassigned until a state report arrives. A separate Xbox
controller does not block a live direct pad when DW2 can distinguish the two.
Set the environment variable to `xinput` to leave the physical Steam Controller to a
mapper, or `direct` to prefer raw controller reports. In `dw2.log`, look for
`controllers: player 1 using` to see the selected input. A receiver slot marked
`ready` only means the receiver is listening.

For direct input, A/B/X/Y correspond to cross/circle/square/triangle. Both sticks, the D-pad,
shoulders, triggers, stick clicks, Start and Select use the regular pad bindings. To replace
a binding in the `buttons=` line, use 18 for L4, 19 for R4, 20 for L5, 21 for R5, 22 for the
left trackpad click or 23 for the right click. Touch alone does not press a button.
The [report definitions](https://github.com/libsdl-org/SDL/blob/main/src/joystick/hidapi/steam/controller_structs.h)
and [Triton driver](https://github.com/libsdl-org/SDL/blob/main/src/joystick/hidapi/SDL_hidapi_steam_triton.c)
in SDL document the hardware protocol. The Windows port uses its own HID reader.

A DUALSHOCK 4 or DualSense works directly over USB or Bluetooth, with OPTIONS as START and
SHARE or CREATE as SELECT. Vibration works with XInput, direct Steam Controllers, Switch
controllers and wired PlayStation controllers.

When Steam supplies the original vendor and product IDs, the game uses the mapped input
and filters the corresponding direct HID device. Another controller can still take over
with a press after you release the current one. Devices of the same model can share these
IDs. If a mapper hides the model, choose a prompt family manually.

The Switch Pro Controller uses USB or Bluetooth. `switch_pad.h` handles setup, stick
calibration, full reports, lights and vibration. A read-only connection can use an
already active pad's input but cannot configure it or drive its motors. B is cross,
A is circle, Y is square, X is triangle, + is START and - is SELECT. A left and right
Joy-Con act as one pad. An unpaired Joy-Con is held sideways with SL and SR as the
shoulders. Intact pairs stay together when another half disconnects. With Steam
Input, leave "Use Nintendo Button Layout" off to retain those positions.
The direct Windows reader supports the original Switch hardware IDs. Switch 2
and third-party product IDs are outside its coverage.

**Prompts.** `dw2_host->prompt` tells the game which device player one used last (`port/include/dw2_prompts.h`): a new
button press, a stick pushed half its way or a bound key counts, so a pad that lies idle or drifts changes nothing.
`port/src/prompts.c` draws the symbols, which the port makes itself, and puts them in the place of the signs and
button names in the game's texts. They follow `keys=` and `buttons=`. In a `DW2_PAD` run the texts stay original
unless `DW2_PROMPTS` names a kind or a schedule such as `playstation,xbox@900`.
The schedule uses the same clock as `DW2_PAD`, including during lockstep loads.
The title always shows the disc's complete Start message, even when you override the prompt style.

Run `sh tools/pc_port/check_controllers.sh "$OUT/controllers"` from the project root
on the build guest. It checks 64-bit and 32-bit Windows reports under Wine, SDL2
virtual controllers on Linux, the title sprite and the replay clock. For a native Windows check, run
the resulting `windows-64.exe` or `windows-32.exe` without arguments. The optional
`--probe` argument polls connected devices for three seconds. To build just the
Windows x64 test, run the following command on the guest.

```sh
x86_64-w64-mingw32-gcc -Wall -Werror -O2 -Iport/include -D_WIN32_WINNT=0x0A00 \
    -D__USE_MINGW_ANSI_STDIO=1 -DDW2_HOST_WINDOWS port/tests/windows_input.c -lsetupapi -o input-test.exe
```

Use **Options > Save Data** to save or load progress. Saves go to `save folder\` beside the program.
Older installations with only `saves\card1\` keep using that directory. To back up your saves, close
the game and copy the whole directory.
Sound plays through the default output device (waveOut, 48 kHz).

The port's environment switches work here too (`DW2_PAD`, `DW2_FRAMES`, `DW2_TRACE`, `DW2_HEAPLOG`, ...;
see `docs/pc_port/BUILD_PLAN.md`). The host adds:

| Switch | What it does |
|---|---|
| `DW2_HOSTSTATUS=1` | a line every 5 s: game frames, heap top, vertical blanks, where the game thread is and the functions on its stack |
| `DW2_HOSTPROFILE=1` | samples the game and port threads after a 1 ms sleep. Every 10 s the log gives the actual sample count, CPU seconds, elapsed seconds and busiest functions. For a sample inside Windows or a driver, the nearest game code address on the stack is a possible caller. The sampler adds overhead. |
| `DW2_DIGESTMAP=file` | with `DW2_DIGEST`: the Linux program's symbols (`nm -p`), so the tick digest hashes the game's pointers as the Linux program has them and the two programs' digests compare tick for tick (`tools/pc_port/win_ab.sh`) |
| `DW2_CANONTEST=in,out` | a test of the above: the words of a digest dump (`DW2_DIGESTDUMP`) as this program hashes them, into `out`; the program then ends |
| `DW2_REPLAY_HIDDEN=1` | With `DW2_PAD` set, run a scripted replay in a hidden window. Use a Windows display name such as `\\.\DISPLAY1` in place of `1` to select the monitor before Vulkan starts. The compositor may pace hidden windows differently. Use a visible run to verify display timing. |
| `DW2_FIXED_SEED=1` | the PS2 timers the game seeds its chance from stay at 0: the same demo and the same battle behaviour every run (for runs that are to repeat exactly) |
| `DW2_SHOTS=SEC,SEC:KEY,...` | screenshots at those seconds after the start; `SEC:KEY` sends a key instead (116-119 are F5-F8, 122 is F11) |
| `DW2_SHOTBURST=N` | each screenshot is N pictures in a row |
| `DW2_STICKS="tick:rx,ry,lx,ly;..."` | scripted analog sticks beside `DW2_PAD`: from that tick on the right and left stick stand there (0 to 255, 128 the middle) |
| `DW2_WAVOUT=file` | the sound as it is played, written to that file (48 kHz stereo .wav) |
| `DW2_REVERB=off` or `only` | the sound without its reverb, or the reverb alone (to compare) |
| `DW2_NOCRASHBOX=1` | send startup and crash errors to the log without opening a message box (unattended runs) |
| `DW2_OPENINGLOG=1` | the opening: for each step taken without its picture, what the picture before took, and where the time went |
| `DW2_PLAINDRAWS=1` | every draw exactly as the game asks for it: without the renderer's short cuts for draws that cannot fail their alpha test, blends that change nothing and clearing rectangles (to compare: the pictures must be the same) |
| `DW2_SPRITELOG=N` | from vertical blank N on, every textured sprite once: its corners, its texture coordinates, its texture's size |
| `DW2_POKE=name+HEX=HEX[,...]` | for tests: a word written into a named global of the game at that offset, at every vertical blank (`gstatus+1e20=1`: OPENING EDIT unlocked) |
| `DW2_CRASHTEST=N` or `N,jump` | a fault in game code, or a jump to nowhere, at vertical blank N (to try the crash log) |
| `DW2_HEAPCHECK=1` | every allocator call checks the whole heap; the first damage is reported with its owner (slow) |
| `DW2_HEAPSPAN=1` | when the attract opening ends: what it left allocated, by who asked for it, or that it left nothing (a check only: nothing is freed for it; without the switch a line appears only if something is left) |
| `DW2_CAMLOG=1` | a line a tick in `dw2.log` while a battle runs: the right stick, the camera's place from the player, its pitch and yaw |
| `DW2_SHOWLOG=1` | every 300 pictures: how far apart they were shown |
| `DW2_SHARP=1` | the window scales with hard pixels |

Without a debugger these find most problems: a hang shows in the status line's stack, a slow scene in the
profile.


`DW2_WATCHDOG`, `DW2_PROFILE` and the float survey `DW2_FPESITES` are signals of the Linux program and do nothing
here (use `DW2_HOSTSTATUS` and `DW2_HOSTPROFILE`).

## How it works

**Disc selection and startup.** `host_first` opens the log and finds the disc
before game startup. In the shared build, `dw2_select_region` initializes one
set of global data, installs the release-specific function targets and prepares
the selected game's startup routines to run in the original order. Each release
keeps its own text handling, menu dimensions, save rules and sound-bank
layout. The renderer, input, audio host and windowing code are shared.

`tools/pc_port/pc_unified.py` compares native units by their loaded bytes,
exports and relocation targets. Identical implementations link directly.
Where the code differs, a short native x64 jump selects the appropriate
implementation without changing the caller's argument or return layout.
`unified_data.py` reserves each named global once at its largest required
size and alignment. Initial values and pointers come from the compiled C
data declarations. The boot disc supplies the game resources at runtime.

The window thread owns Vulkan, input and sound. The game runs on its own
16 MiB stack with the original floating-point modes. Windows relocates
the program at load time. The preferred x64 image base is 0x140000000.

**The C library.** MinGW's directly: memory and string functions, MinGW's C99 formatted output (glibc's
formatting), `atoi`. The float maths (`sinf`, `powf`, ...) are not MinGW's but newlib's single-precision ones, the
PS2's own library, in `port/src/newlib_libm.c`: the Windows and Linux programs compute them alike, bit for bit.
`posix.c` has the POSIX calls `port/src` makes with the Linux values it was written with: descriptors on Windows
handles (`open`'s Linux flags, `pread` at an offset for the music stream's thread), anonymous memory (where Windows
chooses, at random; in a digest run from 0xb0000000 down, where the game's numbers seldom fall, as the digest takes
a word pointing into the port's buffers for a pointer), `clock_gettime` and `nanosleep` (a high-resolution waitable
timer), a directory listing in the layout `memcard.c` reads, `getenv` from the environment Windows keeps (the host sets the disc's paths there), threads that
start with their creator's floating-point modes (Windows starts a thread with 53-bit x87 precision and its own
MXCSR), a stable `qsort` as glibc's (equal elements keep their order: the smoke's depth sort), `backtrace` by the
frame pointers and `dlsym` from the program's symbol table. There are no signals: the vertical blank is the game's
own waits (native plan 10.2) and nothing else needs one; `pthread_sigmask` has nothing to block.

**Thread-local data.** `DW2_THREAD_BLOCK()` (`dw2_host.h`) is in the executable's static TLS (`.tls`), which Windows
gives every thread: three loads, no call (MinGW's `__thread` is emulated, a call each use).

**Crashes.** The program's only handler is an unhandled-exception filter (`SetUnhandledExceptionFilter`): what and
where, the registers, the calls that led there by the frame pointers and the code addresses on the stack, each named
by the program's own symbol table (the executable keeps it), into `dw2.log`; then the crash log file beside the
program and exit code 4. `DW2_CRASHTEST=N` tries it.

**Replay comparisons.** Use `WIN_MODE=shared` under Wine to select the
shared game. The log must confirm the requested disc before a replay
counts. A frame comparison checks the captured picture at each requested
tick. A digest comparison also depends on the exact memory layout.

For a 32-bit comparison, `DW2_DIGESTMAP` maps Windows symbols to their
Linux counterparts. For x64 against a 32-bit reference, generate
`DW2_WIDEMAP` with `tools/pc_port/digest_map.py` and pass the exact x64
game to `--win64`. Set `DW2_ALLOCMAP` to the corresponding 32-bit
replay's `DW2_ALLOCLOG`. Keep a separate map and allocation log for each
release and input sequence. The default `m64_check.sh` workflow still
builds individual releases for development.

**Window, pad and sound.** `video.c` owns the window and the picture settings. `vk.c` is the Vulkan side: the
swapchain, the movie player's pictures handed to `dw2_host->present`, and the GPU renderer the port draws through
(`dw2_host->gpu`). `input.c` supplies `dw2_host->pad` with XInput, direct Steam, PlayStation and Switch HID, and keyboard input. `audio.c`
plays what the port renders (`dw2_host->audio_start`) with waveOut; without an output device the mixer still runs
at its pace, as in the Linux program.
