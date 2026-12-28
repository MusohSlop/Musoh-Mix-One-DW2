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

You can also run dw2.exe directly to use your last settings. On Windows x64,
this one game supports all five discs. If you used a shortcut to dw2-us.exe
or another regional program, point it to dw2.exe instead.

Choosing a different text language in the game reopens Options in the same
program. The Japanese disc has its own save format. Switching to or from
Japanese loads the selected disc's profile.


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

  Resolution      Higher numbers give a sharper picture but need a faster
                  graphics card. Automatic fits your screen.
  Frame rate      30, 60, 120, 240 or Unlocked. Higher numbers give smoother
                  motion but need a faster PC. The game speed stays the same.
                  240 is for battles. It is still being tested.
  Screen mode     Window, Full screen or Borderless window. Full screen and
                  Borderless both fill the screen. Borderless makes it easier
                  to switch to other programs.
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
  V-Sync          On keeps the picture in step with your screen. Off can make
                  the controls respond faster. With V-Sync on, the frame rate
                  is never higher than your screen can show.
  Text            The language of the menus and text. Each disc you have adds
                  its language.
  Voices          English or Japanese. Japanese voices need the UNDUB disc,
                  unless you play the Japanese disc.
  Movies          Original plays the character movies on your disc. Subtitled
                  plays them in Japanese with English subtitles (needs the
                  UNDUB disc).
  Volume          The loudness of the whole game.
  Camera          Lets the right stick turn the camera during battle. X is how
                  fast it turns left and right. Y is how fast it tilts up and
                  down.


CONTROLS
--------
A PlayStation controller (DUALSHOCK 4 or DualSense, by USB or Bluetooth) works as
itself. An Xbox-style controller works as the PS2 pad: A is cross, B is circle, X is square,
Y is triangle. The game's vibration (OPTIONS in the game turns it on and off) reaches an
Xbox-style controller, a Steam Controller, a Switch controller and a PlayStation one
connected by USB.

The dual-stick Steam Controller works over the Puck, USB or Bluetooth. The left
stick moves and the right stick turns the camera. A, B, X and Y use the Xbox-style
layout above. Steam Input can supply a custom layout.

For a non-Steam shortcut, keep DW2 Launcher.exe as the target and use a gamepad
layout. Press Start on the controller you want to use. Other pads can stay connected.

For extra buttons in direct mode, replace a number in the buttons= line in dw2.ini.
Use 18 for L4, 19 for R4, 20 for L5, 21 for R5, 22 for the left trackpad click
or 23 for the right trackpad click. For gyro or gestures, use a Steam Input layout.

Connect a Switch Pro Controller by USB or Bluetooth, or use a left and right
Joy-Con together. B (bottom) is cross, A (right) is circle, Y (left) is square
and X (top) is triangle. + is START and - is SELECT. In Steam, leave
"Use Nintendo Button Layout" off for this layout.

Hold a single Joy-Con sideways with SL and SR on top. Use the stick for menus,
+ or - for START, and HOME or CAPTURE for SELECT. Connect the other half to
switch back to a full controller.

Options > GAME OPTIONS > BUTTON PROMPTS defaults to AUTOMATIC. Release the
current controller and press a button or move a stick on the next one. A bound
key switches to keyboard labels. Prompts follow your keys= and buttons= settings.
If a mapper hides the controller type, choose PLAYSTATION, XBOX, SWITCH, STEAM
or KEYBOARD here. ORIGINAL keeps the button signs from the disc. This setting
only changes the labels.

The title screen always shows the game's original Start message. Press your
Start button or use Enter on the default keyboard layout.

Keyboard:
  Arrows   directional buttons        W A S D     left stick
  J        square                     K           cross
  L        circle                     I           triangle
  Q  E     L1  R1                     1  3        L2  R2
  Enter    START                      Backspace   SELECT
  F11 or Alt+Enter   full screen      F12         screenshot

Change battle controls under Options > CONTROLLER > EDIT.

To leave a battle, press START (Enter), choose Exit Battle below Fight,
then confirm Exit Battle. Cancel is selected first. Exiting returns to the
main menu without saving the battle. Choose Fight to resume play.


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

The aspect ratio is now under GRAPHICS. Related switches are grouped in
one selector for each of Juggle Height, Officer Events, Recovery Items,
Bodyguard Weapon and Names and Life. A dimmed setting is controlled by
another choice. Highlight it to see why. Turning off a preset restores
the individual choices you made before applying it.


WHERE THINGS ARE KEPT
---------------------
Use Options > Save Data to save or load your progress. To make a backup,
close the game and copy the entire save folder.

  dw2.ini        the settings
  save folder\   your saved games and modifications.ini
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
