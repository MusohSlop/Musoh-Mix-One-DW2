Dynasty Warriors 2
==================

A native Windows version of the PlayStation 2 game, built from its decompiled code.
It contains no game data: it plays from your own disc image.


START
-----
1. Put your disc image in the folder "game files" (next to this file), or keep it
   anywhere and choose that folder in the launcher.
2. Run "DW2 Launcher.exe". It lists what it found, lets you choose the settings,
   and starts the game with Play.

You can also run dw2.exe directly; it uses the settings last saved.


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
                                 France and Germany games (the UNDUB v1.4 patch
                                 applied to the USA disc)

Voices are English or Japanese. A French or German game speaks English when a USA
or Europe disc is in the folder as well, and with its own disc's voices when not.

Every release runs at the same speed and frame rates.


SETTINGS
--------
The launcher writes dw2.ini next to the program. The game's own option screen
changes the same settings (Options > GRAPHICS, SOUND, CONTROLLER).

  Resolution      Automatic, or 1x to 6x of 640x448
  Frame rate      30, 60, 120 or Unlocked (up to 240; over 60 the extra
                  pictures are made up between two of the game's)
  Screen mode     Window, Full screen, Borderless window
  Aspect ratio    4:3, 16:10, 16:9, 21:9
  Anti-aliasing   Off, 2x, 4x (the picture is drawn larger and scaled down)
  V-Sync          wait for the display's refresh
  Text            the language, among the releases found
  Voices          English or Japanese (Japanese needs the UNDUB disc)
  Movies          Original or Subtitled (needs the UNDUB disc)
  Volume          everything the game plays
  Camera          the right stick turns the battle camera; its speed sideways (X)
                  and up and down (Y)


CONTROLS
--------
A PlayStation controller (DUALSHOCK 4 or DualSense, by USB or Bluetooth) works as
itself. An Xbox-style controller works as the PS2 pad: A is cross, B is circle, X is square,
Y is triangle. The game's vibration (OPTIONS in the game turns it on and off) reaches an
Xbox-style controller, and a PlayStation one connected by USB.

Keyboard:
  Arrows   directional buttons        W A S D     left stick
  J        square                     K           cross
  L        circle                     I           triangle
  Q  E     L1  R1                     1  3        L2  R2
  Enter    START                      Backspace   SELECT
  F11 or Alt+Enter   full screen      F12         screenshot

What each button does in battle is set in the game: Options > CONTROLLER > EDIT.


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
  save folder\   your saved games (the memory card's files); copy it to keep them
  screenshots\   F12
  dw2.log        what the last run reported; look here first if something fails
  crash log <date> <time>.txt
                 written beside the game whenever it stops because of an error:
                 what happened, your settings and that run's dw2.log. Nothing is
                 sent anywhere; the file is for you to keep or pass on.


REQUIREMENTS
------------
Windows 10 or 11 and a graphics card with Vulkan 1.3 (keep its driver up to date;
without it the game says so and ends).

The folder can be moved or copied anywhere; nothing is installed.
