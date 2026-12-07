Dynasty Warriors 2 (Linux, Steam Deck)
======================================

A native Linux version of the PlayStation 2 game, built from its decompiled code.
It contains no game data: it plays from your own disc image.


START
-----
1. Put your disc image in the folder "game files" (next to this file).
2. Run "Dynasty Warriors 2.sh".

If the files are not runnable after copying them (a copy through Windows or a zip
drops that), in a terminal in this folder:   chmod +x "Dynasty Warriors 2.sh" dw2-*


STEAM DECK
----------
1. In Desktop Mode, copy this folder to the Deck (for example to /home/deck/Games).
   Extracting the .tar.gz on the Deck itself keeps the files runnable.
2. Put your disc image into "game files".
3. In Steam: Games > Add a Non-Steam Game to My Library > Browse, and choose
   "Dynasty Warriors 2.sh" in this folder. Leave the compatibility (Proton) setting
   off: this is a Linux program.
4. Start it from Gaming Mode.

The Deck's own controls work as the PS2 pad: A is cross, B is circle, X is square,
Y is triangle, the shoulders and triggers are L1/R1 and L2/R2, View is SELECT and
Menu is START. The right stick turns the battle camera.

On the Deck's 1280x800 screen the game starts full screen in 16:10 by itself, drawn at
1280x896 (Resolution: automatic). All of this can be changed in the game:
Options > GRAPHICS.


GAME FILES
----------
A disc image is the game's data track as a .bin (2352-byte sectors) or an .iso.
The file name does not matter, and it may sit in a folder inside "game files".

One of these is necessary. Each further one adds its language:

  Dynasty Warriors 2 (USA)       SLUS-20079   English text and voices
  Dynasty Warriors 2 (Europe)    SLES-50057   English text and voices
  Dynasty Warriors 2 (France)    SLES-50058   French text
  Dynasty Warriors 2 (Germany)   SLES-50059   German text
  Shin Sangoku Musou (Japan)     SLPM-62005   the Japanese release

Optional:

  UNDUB disc                     a file named undub*.iso: Japanese voices and
                                 subtitled character movies for the USA, Europe,
                                 France and Germany games

Another folder can be named in dw2.ini:   gamefiles=/path/to/your/folder


SETTINGS
--------
The game's own option screen has them: Options > GRAPHICS (resolution, frame rate,
screen mode, V-Sync, aspect ratio 4:3 / 16:10 / 16:9 / 21:9, anti-aliasing),
Options > SOUND (text and voice language), Options > CONTROLLER (camera stick and
its speeds). They are kept in dw2.ini next to the program, which can also be edited
by hand; volume=0..100 there sets the overall volume.


CONTROLS
--------
Any controller SDL knows works: Xbox pads, PlayStation pads (DUALSHOCK 4, DualSense),
the Steam Deck's own. The game's vibration works on those that have motors (OPTIONS in
the game turns it on and off).

Keyboard:
  Arrows   directional buttons        W A S D     left stick
  J        square                     K           cross
  L        circle                     I           triangle
  Q  E     L1  R1                     1  3        L2  R2
  Z  C     L3  R3
  Enter    START                      Backspace   SELECT
  F11 or Alt+Enter   full screen      F12         screenshot


MODIFICATIONS
-------------
OPTION > MODIFICATIONS in the game's own menu turns on and off the cheats and
modifications made by Michaelmusou (see "MODIFICATIONS CREDITS.txt"): visuals,
gameplay, difficulty, the computer's features for the player, the weather, playing
as any character and the bodyguards. L1/R1 change the page, the help line says what
each one does. Everything is off unless you turn it on; no restart is needed.
The choices are kept in the save folder, in modifications.ini.

Two of them are this version's own. VISUALS > Every Unit Drawn: the PS2 game draws
only the nearest 20 or so soldiers in view (24 on the European discs), and the
others are left out of the fighting as well. With it on, every soldier in view is
drawn and fights. It takes effect from the next battle, and a big fight then asks
more of the computer.

VISUALS > No Fog takes away the distance fog: the whole battlefield is drawn, out
to the edge of the map. It too asks more of the computer.


WHERE THINGS ARE KEPT
---------------------
  dw2.ini        the settings
  save folder/   your saved games (the memory card's files); copy it to keep them
  screenshots/   F12
  dw2.log        what the last run reported; look here first if something fails
  crash log <date> <time>.txt
                 written beside the game whenever it stops because of an error:
                 what happened, your settings and that run's dw2.log. Nothing is
                 sent anywhere; the file is for you to keep or pass on.


REQUIREMENTS
------------
A 64-bit or 32-bit x86 Linux with the 32-bit libraries games use: the C library (2.34 or
newer), libstdc++, SDL2, and a Vulkan 1.3 graphics driver, all 32-bit. A Steam Deck has
them. Elsewhere, if the game says SDL2 is missing, install the 32-bit SDL2 package:
libsdl2-2.0-0:i386 (Debian, Ubuntu), lib32-sdl2 (Arch), SDL2.i686 (Fedora); for Vulkan,
your graphics driver's 32-bit Vulkan package (the one Steam asks for).

The 64-bit build of the game (its package says 64-bit) needs the same libraries in their
ordinary 64-bit form instead: libsdl2-2.0-0 (Debian, Ubuntu), sdl2 (Arch), SDL2
(Fedora), and your graphics driver's Vulkan package. A Steam Deck has them too. It plays
exactly as the 32-bit build.

The folder can be moved or copied anywhere; nothing is installed.
