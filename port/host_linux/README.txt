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
Change these in the game. They are kept in dw2.ini next to the program, which you
can also edit by hand.

Options > GRAPHICS
  Resolution      Higher numbers give a sharper picture but need a faster
                  graphics card.
  Frame rate      30, 60, 120, 240 (64-bit game) or Unlocked. Higher numbers
                  give smoother motion but need a faster PC. The game speed
                  stays the same.
  Screen mode     Window, Full screen or Borderless. Full screen and Borderless
                  both fill the screen.
  V-Sync          On keeps the picture in step with your screen. Off can make
                  the controls respond faster.
  Aspect ratio    4:3, 16:10, 16:9 or 21:9. Choose the shape that matches your
                  screen. A wide battle shows more of the field on each side.
                  In-game cutscenes use their own camera settings. Stage and
                  gate scenes use space in the black bars to keep entrances
                  outside the shot. Officer close-ups keep the full height.
                  NO BLACK BARS IN EVENTS hides any remaining bars. The
                  WIDER FIELD OF VIEW setting still applies to battles.
  Anti-aliasing   Smooths jagged edges. FXAA is the fastest. MSAA 2x and 4x
                  look cleaner but need a faster graphics card. The game lists
                  only the choices your graphics card can use.

Options > SOUND
  Text            The language of the menus and text. Each disc you have adds
                  its language.
  Voice           The language of the voices. Japanese voices need the UNDUB
                  disc, unless you play the Japanese disc.

Options > GAME OPTIONS
  Button prompts  Automatic follows the last device used. See CONTROLS below
                  to choose a fixed layout or the original disc labels.
  Movies          Original plays the character movies on your disc. Subtitled
                  plays them in Japanese with English subtitles (needs the
                  UNDUB disc).

Options > CONTROLLER
  Camera stick    Lets the right stick turn the camera during battle.
  Camera speed    X is how fast it turns left and right. Y is how fast it tilts
                  up and down.

For the volume of the whole game, set volume= in dw2.ini to a number from 0 to 100.

During battle, press START and choose Exit Battle below Fight. Confirming
returns to the main menu without saving the battle. Cancel is selected first.


CONTROLS
--------
Any controller SDL knows works: Xbox pads, PlayStation pads (DUALSHOCK 4, DualSense),
the Steam Deck's own. The game's vibration works on those that have motors (OPTIONS in
the game turns it on and off).

SDL handles Switch Pro Controllers and Joy-Cons. On a full controller, B (bottom)
is cross, A (right) is circle, Y (left) is square and X (top) is triangle.
In Steam, leave "Use Nintendo Button Layout" off for this layout.

Options > GAME OPTIONS > BUTTON PROMPTS defaults to AUTOMATIC. Release the
current controller and press a button or move a stick on the next one. A bound
key switches to keyboard labels. If SDL or Steam hides the controller type, choose
PLAYSTATION, XBOX, SWITCH, STEAM or KEYBOARD here. ORIGINAL keeps the button signs
from the disc. This setting only changes the labels.

The title screen always shows the game's original Start message. Press your
Start button or use Enter on the default keyboard layout.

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
OPTION > MODIFICATIONS includes the changes by Michaelmusou (see
"MODIFICATIONS CREDITS.txt") and the PC visibility controls. L1 and R1
switch categories. The help line explains the selected setting. Leaving
the menu saves your choices to modifications.ini in the save folder.

Under VISUALS, left and right adjust the sliders by one percentage point.
L2 and R2 adjust them by ten. On the keyboard use the left and right arrows
or the 1 and 3 keys.

  UNIT COUNT   0% keeps the original stage limit. 100% draws every unit
               in view. At 50%, half of the units above the original limit
               can join the fight. Changes apply from the next battle.
  FOG          0% removes distance fog and extends the view across the map.
               100% uses each stage's original fog, including weather.

For the old Every Unit Drawn and No Fog combination, use 100% units and
0% fog. Existing settings load automatically. Larger crowds and longer
sight lines can increase the load on the computer.


WHERE THINGS ARE KEPT
---------------------
Use Options > Save Data to save or load your progress. To make a backup,
close the game and copy the entire save folder.

  dw2.ini        the settings
  save folder/   your saved games and modifications.ini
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
