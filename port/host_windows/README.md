# DW2 PC port: Windows host

The game image is the same program as the Linux PC build (`tools/pc_port/pc_link.py`), linked once more
with `port/` compiled for this host (`dw2win.elf`). On Windows, `dw2.exe` and `dw2host.dll` load it and give it
what it expects from Linux: the PS2 address space at its PS2 addresses, the C library names it imports,
signals, threads, and a window and pad through `dw2_host.h`.

## Build (build guest)

```sh
python3 tools/pc_port/pc_link.py --out /tmp/pc-us --evidence LINKRUN/build/link --region us --jobs 14
sh port/host_windows/build.sh /tmp/win /tmp/pc-us us
```

`LINKRUN` is a verified `tools/link_build.py --region us --data` run. One game image is built per release (`us`,
`jp`, `eu`, `fr`, `de`: the same two commands with that region and its own link run, into the same `/tmp/win`). The guest's MinGW-w64 i686 cross
compiler builds the host; the Vulkan renderer also needs the guest's `libvulkan-dev` (headers) and
`glslang-tools` (the shaders become SPIR-V arrays at build time). `/tmp/win` then holds the program folder:

| File | What it is |
|---|---|
| `dw2.exe` | the launcher the user starts (`launcher.c`) |
| `dw2host.dll` | the host (`host_main.c`, `linux_abi.c`, `signals.c`, `video.c`, `vk.c`, `input.c`, `audio.c`) |
| `dw2-us.elf`, `dw2-jp.elf`, ... | the game image of each release built (`dw2-<region>.elf`) |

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
option screen has them as well (all but the renderer): Options > GRAPHICS shows RESOLUTION, FRAME RATE, SCREEN
MODE, VSYNC, ASPECT RATIO and ANTI-ALIASING, changed with left and right like the rows of the other pages, and DEFAULT there puts
them back (resolution `auto`, 60, a window, no vsync, 4:3). GRAPHICS stands in the main option menu where the PS2
game has SCREEN ADJUST, which moves the picture on a television and has nothing to move here.

| `dw2.ini` | Variable | Values |
|---|---|---|
| `renderer` | `DW2_RENDERER` | `vulkan`: the GPU draws at the internal resolution. The only renderer: the software GS and the GDI picture are gone (a PC needs Vulkan 1.3) |
| `native` | `DW2_NATIVE` | `all` (default): the PC does the PS2's vector-unit programs, and reads its drawing packets itself. `none`, or a list of `models`, `stage`, `clipped`, `effects`, `vu0`, `render`, `2d`: those only, the rest the PS2's way (for tests: the pictures are the same) |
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
A folder for use holds the launcher, `dw2.exe`, `dw2host.dll`, the five `dw2-*.elf`, an empty `game files` and an
empty `save folder`.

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

The port's environment switches work here too (`DW2_PAD`, `DW2_FRAMES`, `DW2_TRACE`, `DW2_HEAPLOG`,
`DW2_GSLOG`, `DW2_VRAMDUMP`, ...; see `docs/pc_port/BUILD_PLAN.md`). The host adds:

| Switch | What it does |
|---|---|
| `DW2_HOSTSTATUS=1` | a line every 5 s: game frames, heap top, vertical blanks, signal delivery, where the game thread is and the image functions on its stack |
| `DW2_HOSTPROFILE=1` | samples every thread that runs image code 1000 times a second; every 10 s the busiest functions of each (time in the host or Windows under the image function that called) |
| `DW2_HOSTTRACE=1` | lists the image's initialisers as they run |
| `DW2_WATCHPAGE=hex` | reports the first write to that page and the image functions on the writer's stack |
| `DW2_FIXED_SEED=1` | the PS2 timers the game seeds its chance from stay at 0: the same demo and the same battle behaviour every run (for runs that are to repeat exactly) |
| `DW2_SHOTS=SEC,SEC:KEY,...` | screenshots at those seconds after the start; `SEC:KEY` sends a key instead (116-119 are F5-F8, 122 is F11) |
| `DW2_SHOTBURST=N` | each screenshot is N pictures in a row |
| `DW2_STICKS="tick:rx,ry,lx,ly;..."` | scripted analog sticks beside `DW2_PAD`: from that tick on the right and left stick stand there (0 to 255, 128 the middle) |
| `DW2_WAVOUT=file` | the sound as it is played, written to that file (48 kHz stereo .wav) |
| `DW2_REVERB=off` or `only` | the sound without its reverb, or the reverb alone (to compare) |
| `DW2_NOCRASHBOX=1` | no message box after a crash log is written (unattended runs) |
| `DW2_VUC=0` or `check` | the VU1 programs interpreted instead of compiled, or run both ways with every difference reported |
| `DW2_VIFCHECK=1` | every UNPACK decoded in place is also decoded word by word and compared |
| `DW2_OPENINGLOG=1` | the opening: for each step taken without its picture, what the picture before took; where the VIF thread's time went |
| `DW2_SPRITELOG=N` | from vertical blank N on, every textured sprite once: its corners, its texture coordinates, its texture's size |
| `DW2_POKE=name+HEX=HEX[,...]` | for tests: a word written into a named global of the game at that offset, at every vertical blank (`gstatus+1e20=1`: OPENING EDIT unlocked) |
| `DW2_CRASHTEST=N` or `N,jump` | a fault in game code, or a jump to nowhere, at vertical blank N (to try the crash log) |
| `DW2_HEAPCHECK=1` | every allocator call checks the whole heap; the first damage is reported with its owner (slow) |
| `DW2_HEAPSPAN=1` | when the attract opening ends: what it left allocated, by who asked for it, or that it left nothing (a check only: nothing is freed for it; without the switch a line appears only if something is left) |
| `DW2_HOSTSTATUS=1` | every five seconds: where the game thread is, the tick counters and the delivery state |
| `DW2_KICKLOG=N`, `DW2_DIRECTLOG=N` | after vertical blank N: each kind of GS packet a VU1 program kicks, or the VIF sends directly, once |
| `DW2_GSLOG_NOT=HEX` | with `DW2_GSLOG`: leave out primitives drawn to that FRAME value |
| `DW2_CAMLOG=1` | a line a tick in `dw2.log` while a battle runs: the right stick, the camera's place from the player, its pitch and yaw |
| `DW2_SHOWLOG=1` | every 300 pictures: how far apart they were shown |
| `DW2_SHARP=1` | the window scales with hard pixels |

Without a debugger these find most problems: a hang shows in the status line's stack, a slow scene in the
profile.

## How it works

**Address space.** The image uses PS2 addresses as host addresses: main RAM at 0x00100000-0x02000000, its
uncached mirrors at 0x20100000 and 0x30100000, the EE registers, VU memory, GS privileged registers and the
scratchpad. In a 32-bit Windows process the kernel places the PEB, the TEBs, the first stacks, the process
parameters and the first heaps at the lowest free addresses before any code runs, which is inside the RAM
range. So `dw2.exe` is built at image base 0x00100000 with a 31 MB array that covers the range, and the kernel
puts all of that above 0x02000000. `dw2host_run` then unmaps the launcher's image and maps one 32 MB
page-file section at the window and both mirrors.

Two consequences:

* Windows keeps reading the program's PE headers at 0x00100000. Thread creation takes its default stack sizes
  from them, and fails with `ERROR_BAD_EXE_FORMAT` without them. Window creation reads them too. The first
  page of PS2 RAM therefore starts with a copy of the launcher's headers, with every data directory cleared.
  The game later writes over that page, so every thread is created at start-up. `pthread_create` hands out
  threads from a pool of 32 parked ones (`linux_abi.c`), and a later `CreateThread` puts the headers back for
  the call.
* `launcher.c` is an ordinary Windows program with the C runtime, version information and a manifest.
  `build.sh` removes the runtime's TLS directory, so no later thread start calls into the unmapped image. A
  launcher without the C runtime, version information or manifest was quarantined by Microsoft Defender's
  cloud heuristic as `Trojan:Win32/Prowloc.A!cl`. That was a false positive about its shape: a 6 KB program,
  one import, a huge empty section.

**Imports.** The image imports about 65 names from glibc, libm and libstdc++. `linux_abi.c` binds each to a
function with the Linux i386 behaviour: descriptors on Windows handles, `mmap`, `clock_gettime`, `nanosleep`,
formatted output (MinGW's C99 printf), `backtrace` and `dlsym` from the ELF symbol table, threads with the
creator's floating-point modes. Image code is always called on a 16-byte aligned stack (`call_image4`), as
the i386 System V ABI requires.

**Signals** (`signals.c`). SIGALRM from `setitimer` is the PS2 vertical blank, and game code busy-waits for
it, so it must arrive asynchronously. A high-resolution timer thread suspends the game thread. When the game
thread is in the image's code, the timer thread pushes a frame on its stack and resumes it in
`sig_trampoline`, which runs the handler and continues the interrupted context with `NtContinue`. While the
game thread is in a host call that may lock or block, the tick waits and that call runs it on the way out.
`pause` and the sleeps wake for it. CPU exceptions go through a vectored handler: access violations, the SSE
float exceptions and single steps of the float survey (`DW2_FPESITES`, `port/src/runtime.c`). Each becomes the Linux
handler call with a Linux i386 `siginfo` and `ucontext` (general registers, x87 and FXSAVE state), and what
the handler changes is copied back.

**Thread-local data.** The host gives every thread that runs image code a zeroed 4 KB block at `%fs:0x14`
(`dw2_host.h`). Port code compiled with `DW2_HOST_WINDOWS` keeps its per-thread state there instead of in ELF
TLS.

**Window, pad and sound.** `video.c` owns the window and the picture settings. `vk.c` is the Vulkan side: the
swapchain, the pictures the software GS and the movie player hand to `dw2_host->present`, and the GPU renderer the
port's GS draws through (`dw2_host->gpu`, see `port/src/gs_gpu.h`). The driver's calls run with the default
floating-point modes, not the EE's. Without Vulkan `video.c` paints each frame with GDI. `input.c` reads XInput and the keyboard for `dw2_host->pad`. `audio.c` plays what the port renders
(`dw2_host->audio_start`) with waveOut. The device is opened at start-up, because Windows creates threads for
it.
