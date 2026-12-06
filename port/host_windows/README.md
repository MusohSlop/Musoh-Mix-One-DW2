# DW2 PC port: Windows program

Each release of the game is one ordinary Windows executable, `dw2-us.exe`, `dw2-eu.exe`, `dw2-jp.exe`, `dw2-fr.exe`,
`dw2-de.exe`: the game's units and `port/src` compiled by MinGW-w64 and linked with this folder's host (window, pad,
sound, the Vulkan renderer's Windows side, the settings), as the Linux program is with `port/host_linux` (native plan
Step 14.4). Nothing is loaded at run time but Windows' own DLLs and the Vulkan loader.

## Build (build guest)

```sh
python3 tools/pc_port/pc_link.py --out /tmp/pc-us --evidence LINKRUN/build/link --region us --jobs 6
sh port/host_windows/build.sh /tmp/win /tmp/pc-us us
```

`LINKRUN` is a verified `tools/link_build.py --region us --data` run. One program is built per release (`us`, `jp`,
`eu`, `fr`, `de`: the same two commands with that region and its own link run, into the same `/tmp/win`). The guest's
MinGW-w64 i686 cross compiler builds it all; the Vulkan renderer also needs the guest's `libvulkan-dev` (headers) and
`glslang-tools` (the shaders become SPIR-V arrays at build time).

The 64-bit program (native plan Step 9) is built the same way with `--m64`, into folders of its own:

```sh
python3 tools/pc_port/pc_link.py --m64 --out /tmp/pc64-us --evidence LINKRUN/build/link --region us --jobs 6
sh port/host_windows/build.sh /tmp/win64 /tmp/pc64-us us
```

`build.sh` reads the width from the link folder (`width.txt`) and then uses the guest's MinGW-w64 x86-64 compiler
(`x86_64-w64-mingw32-gcc`/`g++`, posix threads), the Microsoft x64 calling rules for the game's calls into `port/src`
(pc_link.py writes them) and image base 0x140000000. The 64-bit programs play exactly as the 32-bit ones: every
release's tick digest is the same on every tick (`tools/pc_port/m64_check.sh`, the `win` test for the Windows one
under wine64). `/tmp/win` (or `/tmp/win64`) then holds the program folder:

| File | What it is |
|---|---|
| `dw2-us.exe`, `dw2-jp.exe`, ... | the game of each release built: game, port and host (`host_main.c`, `posix.c`, `video.c`, `vk.c`, `input.c`, `audio.c`) |
| `dw2.exe` | what the user starts (`launcher.c`): it starts the first `dw2-*.exe` there, which runs the release of the disc found |
| `dw2-launcher.exe` | the settings launcher (`settings.c`) |

How the program is made: `pc_link.py` builds the Linux program and writes `win_plan.json` beside it, every unit in
the link's order with what its stages did to the unit's object (the canonical names, the C++ name pairing, local,
global and weak names, the data's alignment, the narrow-return and destructor wrappers). `build.sh` runs
`tools/pc_port/pc_win.py` on it, which compiles every unit and `port/src` again with `i686-w64-mingw32-gcc`/`g++`
into COFF objects and does the same to them (its text says how and why: names without MinGW's leading underscore,
`-mabi=sysv` for member functions, GCC's structure layout, weak definitions, the constructors' order), then links
them with the host. The C library is MinGW's (msvcrt and MinGW's own C99 formatted output), the float maths the
port's own (newlib's, `port/src/newlib_libm.c`, as in the Linux program); `posix.c` has the few POSIX calls of
`port/src` that Windows lacks.

## Run

Put your own copy of the game beside the program, in a folder under `gamefiles\`: `gamefiles\us\`, `gamefiles\eu\`,
`gamefiles\jp\`, `gamefiles\fr\` or `gamefiles\de\` (the data track `.bin` with 2352-byte sectors, or an `.iso`; any
file name). Any one release is enough: the host looks at every image under `gamefiles\`, tells the release by the
boot executable on the disc (not by the folder's name) and runs that release's game image. With several releases
there, `game=` in `dw2.ini` (`DW2_GAME`) chooses: `auto` (the first found of US, Europe, Japan, France, Germany) or
`us`, `eu`, `jp`, `fr`, `de`. `DW2_GAMEFILES` names one image directly. Nothing from the game is part of the
program.

Every release runs on the US game's timing: 60 ticks a second and the same frame rate settings, whichever disc it
is. The European, French and German releases keep their own text, sound, movies and their 512-line picture
(shown 4:3 like the others).

`dw2.log` beside the program receives the port's and the host's messages. Started from a terminal, they also
appear there.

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
| F7 | frame rate: 30, 60, 120 |
| F12 | screenshot (`screenshots\`), at the internal resolution |

## Picture settings

`dw2.ini` beside the program holds them (it is written with the defaults at the first start); the function keys
change them while the game runs and save them. An environment variable overrides the file. The game's own
option screen has them as well: Options > GRAPHICS shows RESOLUTION, FRAME RATE, SCREEN
MODE, VSYNC, ASPECT RATIO and ANTI-ALIASING, changed with left and right like the rows of the other pages, and DEFAULT there puts
them back (resolution `auto`, 60, a window, no vsync, 4:3). GRAPHICS stands in the main option menu where the PS2
game has SCREEN ADJUST, which moves the picture on a television and has nothing to move here.

| `dw2.ini` | Variable | Values |
|---|---|---|
| `resolution` | `DW2_RESOLUTION` | `1` to `6` times 640x448 (`5` is 3200x2240, `6` is 3840x2688), or `auto` (default): the smallest that covers the screen's height |
| `fps` | `DW2_FPS` | `30`, `60` (default), `120` or `unlocked`. The game always runs its 60 ticks; over 60 the pictures between two ticks are made up (Vulkan renderer): one a tick at 120, and unlocked three (240 pictures a second) without vsync, or with vsync as many whole pictures a tick as the display shows (60 at 60 Hz, 120 at 144 Hz, 240 at 240 Hz) |
| `vsync` | `DW2_VSYNC` | `0` (default): the newest picture at each refresh, no waiting, no tearing. `1`: wait for the refresh (only for a display at least as fast as `fps`) |
| `volume` | `DW2_VOLUME` | `0` to `100` (default) percent: everything the game plays. The game's own BGM and SE volumes are in its option screen |
| `gamefiles` | | the folder your disc images are looked for in (and the folders inside it): a full path, or empty (default) for the folder `game files` beside the program (`gamefiles`, as it was first called, is taken when there is no `game files`) |
| `antialiasing` | `DW2_AA` | `off` (default), `2x` or `4x`: the game is drawn 1.5 or 2 times as large each way and scaled down to the window, which smooths the edges (Vulkan renderer). `4x` asks four times the work of the GPU. Also Options > GRAPHICS > ANTI-ALIASING |
| `aspect` | `DW2_ASPECT` | `4:3` (default, the PS2's), `16:10` (a Steam Deck's screen), `16:9` or `21:9` (Vulkan renderer): the picture has more columns on each side and the game shows more of the scene there. Nothing is stretched: the battle HUD moves out to the corners, other 2D stays in the middle 4:3, and a 4:3 background picture has black beside it |
| `keys`, `buttons` | | the key and the controller button of each pad button, sixteen numbers each in the order the file's comment gives (a key is its Windows virtual-key number, a controller button 0 to 17); delete the two lines for the defaults. Which command a button gives in battle is the game's own Options > CONTROLLER > EDIT |
| `voice` | `DW2_VOICE` | the disc the voices come from: `disc` (default: English, the game's own disc or, for a French or German game, an English disc found under `gamefiles\`), `us` or `eu` (that disc's), or `undub` (Japanese, below). Also Options > SOUND > VOICE; it holds from the moment the option screen is left |
| `movies` | `DW2_MOVIES` | `original` (default) or `subtitled` (the UNDUB's character movies: Japanese sound, English subtitles). Also Options > GAME OPTIONS > MOVIES |
| `camera_stick` | `DW2_CAMERA_STICK` | `1` (default): the right stick turns the battle camera about the player and tilts it. `0`: the PS2's camera only. Also Options > CONTROLLER > CAMERA STICK |
| `camera_speed_x`, `camera_speed_y` | `DW2_CAMERA_SPEED_X`, `DW2_CAMERA_SPEED_Y` | how fast the right stick turns the camera sideways and tilts it: `0` (slow) to `15` (fast), `7` (default). Also the two bars on Options > CONTROLLER |
| `window` | `DW2_WINDOW` | `window` (default). `fullscreen`: the whole screen for the game alone when the GPU driver gives it (else the driver decides how it is shown); the game leaves the screen while another program is in front. `borderless`: a window without a frame over the whole screen, which stays a window of the desktop |

### The launcher

`DW2 Launcher.exe` (`settings.c`; built as `dw2-launcher.exe`) is a window to set the game up before it starts. It
shows the folder the game files are looked for in and what it finds there (the five releases and the UNDUB disc,
each with what it is for; one release is enough), with Browse to name another folder; the picture settings, text
and voice language, movies, volume, and the camera stick; and Play, which saves and starts `dw2.exe`. It reads and
writes `dw2.ini`, leaving the lines it does not know as they are, and knows a disc as the host does (`disc_id.h`).
A folder for use holds the launcher, `dw2.exe`, the five `dw2-*.exe`, an empty `game files` and an empty
`save folder`.

### Languages

The option screen has a row for each thing there is a choice of (a row with nothing to choose is not shown):

* **TEXT** (Options > SOUND): the releases found under `gamefiles\` whose game image is beside the program (JAPANESE, ENGLISH,
  FRENCH, GERMAN; ENGLISH US and ENGLISH EU when both are there). Each release is its own game, so another text
  language is that release's game in this one's place: about a second after the choice rests on a language the
  same page comes up in it, on the same row, with the settings and the game in hand as they were (not to or from
  Japanese, whose game keeps them otherwise). `game=` in `dw2.ini` keeps the choice.
* **VOICE** (Options > SOUND): ENGLISH or JAPANESE. English is the US or European disc's (the same recordings), Japanese the
  UNDUB's (below). The French and German discs have recordings of their own, which are not offered: a French or
  German game speaks English when a US or European disc is under `gamefiles\` too, and with its own disc's
  voices when none is (it then misses nothing; with English voices it misses one line of each officer's set,
  which only its own discs have). The Japanese game's sound banks are laid out otherwise, so it has only its own
  and the others cannot use its disc. Text and voices are independent: German text with Japanese voices is
  `game=de`, `voice=undub`. Another voice
  language holds from the moment the option screen is left.
* **MOVIES** (Options > GAME OPTIONS): with the UNDUB applied, its subtitled character movies.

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

A controller works as the first pad (with the keyboard); a second controller is the second pad. XInput controllers
(Xbox and the like) come first; a DUALSHOCK 4 or a DualSense is read directly, by USB or Bluetooth, with cross,
circle, square and triangle as themselves, L1/R1/L2/R2, OPTIONS as START and SHARE or CREATE as SELECT. One that
another program also presents as an XInput controller (Steam, DS4Windows) is then there twice, as the first
controller and once more after it. The game's vibration reaches an XInput controller, and a PlayStation one by
USB (not by Bluetooth).

Saves go to `save folder\` beside the program (the memory card's files, as the game writes them to a card). A
folder that has `saves\card1\`, where they were first kept, and no `save folder` goes on using that.
Sound plays through the default output device (waveOut, 48 kHz).

The port's environment switches work here too (`DW2_PAD`, `DW2_FRAMES`, `DW2_TRACE`, `DW2_HEAPLOG`, ...;
see `docs/pc_port/BUILD_PLAN.md`). The host adds:

| Switch | What it does |
|---|---|
| `DW2_HOSTSTATUS=1` | a line every 5 s: game frames, heap top, vertical blanks, where the game thread is and the functions on its stack |
| `DW2_HOSTPROFILE=1` | samples the game thread and the port's threads 1000 times a second; every 10 s the busiest functions of each (time in Windows or a driver under the program's function that called) |
| `DW2_DIGESTMAP=file` | with `DW2_DIGEST`: the Linux program's symbols (`nm -p`), so the tick digest hashes the game's pointers as the Linux program has them and the two programs' digests compare tick for tick (`tools/pc_port/win_ab.sh`) |
| `DW2_CANONTEST=in,out` | a test of the above: the words of a digest dump (`DW2_DIGESTDUMP`) as this program hashes them, into `out`; the program then ends |
| `DW2_FIXED_SEED=1` | the PS2 timers the game seeds its chance from stay at 0: the same demo and the same battle behaviour every run (for runs that are to repeat exactly) |
| `DW2_SHOTS=SEC,SEC:KEY,...` | screenshots at those seconds after the start; `SEC:KEY` sends a key instead (116-119 are F5-F8, 122 is F11) |
| `DW2_SHOTBURST=N` | each screenshot is N pictures in a row |
| `DW2_STICKS="tick:rx,ry,lx,ly;..."` | scripted analog sticks beside `DW2_PAD`: from that tick on the right and left stick stand there (0 to 255, 128 the middle) |
| `DW2_WAVOUT=file` | the sound as it is played, written to that file (48 kHz stereo .wav) |
| `DW2_REVERB=off` or `only` | the sound without its reverb, or the reverb alone (to compare) |
| `DW2_NOCRASHBOX=1` | no message box after a crash log is written (unattended runs) |
| `DW2_OPENINGLOG=1` | the opening: for each step taken without its picture, what the picture before took, and where the time went |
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

**One program.** `host_main.c` has the first constructor (`host_first`, before the port's own, which read the disc):
the folder, `dw2.log`, the crash filter, the game files and with them the release. A disc of another release starts
that release's program in this one's place, with the same environment, and this one waits for it and ends with its
exit code (`become`; the option screen's TEXT row does the same through `host_restart`). Then the port's and the
game's constructors run, in the Linux program's order, and `main` opens the window, the Vulkan renderer, the pad and
the sound, points `dw2_host` at them (`dw2_host.h`) and starts the game's `main` on a thread with a 16 MB stack and
the floating-point modes the port's constructors set (the EE's rounding and flushing); the first thread runs the
window. The image is relocatable and Windows puts it where it likes (`DYNAMIC_BASE`; its preferred base is high,
0x60000000, where the game's numbers seldom fall: the tick digest takes a word that points into the program's data,
or at one of its functions' first instruction, for a pointer). No PS2 address is mapped and no address range is held.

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

**Tests.** The program runs headless under Wine on the build guest in lockstep with the same environment as the
Linux program (`tools/pc_port/win_ab.sh`): its tick digest and its frames compare with the Linux program's baselines.
`DW2_DIGESTMAP` (the Linux program's symbols) makes its canonical words the Linux program's: this program lays out
its data and code otherwise, so a pointer into them is hashed as the address of the same object in the Linux
program (`win_canon` in `host_main.c`, called by the digest in `port/src/heap.c`). A word in the code's range is
taken for a pointer only when it is a function's first instruction: other words there are numbers (a float in a
game structure can fall in that range on Windows and not on Linux). Five releases' standing tests
(`tools/pc_port/standing5.sh` with `WIN=`) run the Windows programs under Wine against the Linux programs' records.

**Window, pad and sound.** `video.c` owns the window and the picture settings. `vk.c` is the Vulkan side: the
swapchain, the movie player's pictures handed to `dw2_host->present`, and the GPU renderer the port draws through
(`dw2_host->gpu`). `input.c` reads XInput, PlayStation controllers and the keyboard for `dw2_host->pad`. `audio.c`
plays what the port renders (`dw2_host->audio_start`) with waveOut; without an output device the mixer still runs
at its pace, as in the Linux program.
