#!/usr/bin/env python3
"""mods_table.py: the Modifications of the PC build, one table for everything that names them.

Writes  port/include/pc_mods.h        the numbers the game's code asks by (MOD_*), and the values' store
        port/include/pc_mods_text.h   the menu's categories, rows, labels and help lines in the release's language
Run it after a change here:  python3 tools/pc_port/mods_table.py

The modifications are the codes of a cheat file for the PS2 game's US release, "DW2 Pnach" by Michaelmusou (Michael of the Musou
Warriors community; credited in the game's folder, MODIFICATIONS CREDITS.txt). There each is a set of words
written over the program in memory; here each is a switch the game's own code asks, at the places those words
changed (PC guards in the game's sources; docs/pc_port/BUILD_PLAN.md, "Modifications"). A row of the menu is

    (id, kind, English, French, German, Japanese)   each language: (label, help)

kind 'toggle' is off or on; 'list:NAME' takes its choices from a list below (0 is off, the game as it is).
Texts are written as each release's text windows show them (tools/pc_port/option_text.py has the rules and the
encoders); a language left out falls back to English.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import option_text as OT
import mods_lists as L
import mods_jp as J

T = 'toggle'
# category id, (English, French, German, Japanese)
CATEGORIES = [
    ('VISUALS', ('VISUALS', 'VISUELS', 'GRAFIK', None)),
    ('GAMEPLAY', ('GAMEPLAY', 'JOUABILITE', 'SPIELABLAUF', None)),
    ('DIFFICULTY', ('DIFFICULTY', 'DIFFICULTE', 'SCHWIERIGKEIT', None)),
    ('CPU', ('CPU FEATURES', 'FONCTIONS CPU', 'CPU-FUNKTIONEN', None)),
    ('EXTRAS', ('EXTRAS', 'EXTRAS', 'EXTRAS', None)),
]

# (category, id, kind, {language: (label, help)})
def row(cat, ident, kind, en, fr=None, de=None, jp=None):
    return (cat, ident, kind, en, fr, de, jp)

ROWS = [
    # ---------------------------------------------------------------- visuals
    row('VISUALS', 'NO_INTERLACE', T,
        ('No Interlacing', 'Draws both fields alike: no shaking between the two.'),
        ('Sans entrelacement', "Dessine les deux trames à l'identique : plus de tremblement."),
        ('Kein Zeilensprung', 'Zeichnet beide Halbbilder gleich: kein Zittern mehr.')),
    row('VISUALS', 'DRAW_DISTANCE', T,
        ('Draw Distance', 'Increases the rendering and fog range.'),
        ("Distance d'affichage", "Augmente la distance d'affichage et du brouillard."),
        ('Sichtweite', 'Erhöht die Zeichen- und Nebelweite.')),
    row('VISUALS', 'NO_FOG', T,
        ('No Fog', 'No distance fog: the whole battlefield is drawn, out to the edge of the map.'),
        ('Sans brouillard', "Plus de brouillard : tout le champ de bataille est dessiné, jusqu'au bord de la carte."),
        ('Kein Nebel', 'Kein Entfernungsnebel: das ganze Schlachtfeld wird gezeichnet, bis zum Kartenrand.')),
    row('VISUALS', 'MAX_UNITS', T,
        ('More Units Rendered', 'Up to 27 units are drawn at once instead of 20.'),
        ('Plus d\'unités affichées', "Jusqu'à 27 unités dessinées à la fois au lieu de 20."),
        ('Mehr Einheiten sichtbar', 'Bis zu 27 Einheiten werden gleichzeitig gezeichnet statt 20.')),
    row('VISUALS', 'ALL_UNITS', T,
        ('Every Unit Drawn', 'Every unit in view is drawn and fights, not just the nearest. From the next battle.'),
        ('Toutes les unités', "Toutes les unités en vue sont affichées et combattent. Effet à la prochaine bataille."),
        ('Alle Einheiten', 'Alle Einheiten im Blick werden gezeigt und kämpfen. Ab der nächsten Schlacht.')),
    row('VISUALS', 'NO_MODEL_CULL', T,
        ('No Model Disappearing', 'Units no longer vanish with distance in the middle of a fight.'),
        ('Pas de disparition', 'Les unités ne disparaissent plus avec la distance en plein combat.'),
        ('Kein Verschwinden', 'Einheiten verschwinden mitten im Kampf nicht mehr mit der Entfernung.')),
    row('VISUALS', 'NO_BLACK_BARS', T,
        ('No Black Bars In Events', 'Shows the full picture in cinematic events.'),
        ('Sans bandes noires', "Affiche l'image entière pendant les événements."),
        ('Keine schwarzen Balken', 'Zeigt in Ereignissen das ganze Bild.')),
    row('VISUALS', 'WIDESCREEN', T,
        ('Widescreen', 'A 16:9 picture that shows more at the sides. The same as GRAPHICS, ASPECT RATIO.'),
        ('Ecran large', "Image 16:9 qui montre plus sur les côtés. Identique à GRAPHISMES, FORMAT IMAGE."),
        ('Breitbild', 'Ein 16:9-Bild, das an den Seiten mehr zeigt. Wie das Seitenverhältnis unter GRAFIK.')),
    row('VISUALS', 'FOV', T,
        ('Wider Field Of View', 'The camera sees a wider angle.'),
        ('Champ de vision large', 'La caméra voit un angle plus large.'),
        ('Weiteres Sichtfeld', 'Die Kamera sieht einen weiteren Winkel.')),
    row('VISUALS', 'HIGH_CAMERA', T,
        ('Higher Camera Angle', 'The camera looks from higher up: you see better what is in front of you.'),
        ('Caméra plus haute', 'La caméra regarde de plus haut : on voit mieux devant soi.'),
        ('Höhere Kamera', 'Die Kamera blickt von weiter oben: man sieht besser, was vor einem liegt.')),
    row('VISUALS', 'INTRO_BLUR_FIX', T,
        ('No Stage Intro Blur', 'Removes the blur effect of the stage title before a battle.'),
        ("Intro sans flou", "Supprime l'effet de flou du titre de la bataille."),
        ('Intro ohne Unschärfe', 'Entfernt den Unschärfe-Effekt des Schlachttitels.')),
    row('VISUALS', 'NO_HUD', T,
        ('No HUD', 'Hides the map, life bar, K.O. count and the rest of the battle display.'),
        ('Sans affichage', 'Masque la carte, la jauge de vie, le compteur de K.O. et le reste.'),
        ('Keine Anzeigen', 'Blendet Karte, Lebensleiste, K.O.-Zähler und die übrigen Anzeigen aus.')),
    row('VISUALS', 'HEALTHBARS', T,
        ('Alternate Health Bars', "Units' health bars drawn in another style."),
        ('Jauges alternatives', 'Les jauges de vie des unités dans un autre style.'),
        ('Andere Lebensleisten', 'Die Lebensleisten der Einheiten in einem anderen Stil.')),
    # ---------------------------------------------------------------- gameplay
    row('GAMEPLAY', 'NAME_LIFE', T,
        ('Name/Life Always On', 'The name and life indicators of the L2 button are always shown.'),
        ('Nom/Vie toujours', 'Les indicateurs de nom et de vie de la touche L2 restent affichés.'),
        ('Name/Leben immer an', 'Die Namens- und Lebensanzeigen der L2-Taste sind immer zu sehen.')),
    row('GAMEPLAY', 'NO_TURNLOCK', T,
        ('No Turn Lock', 'You can turn while attacking. Affects everyone, the enemy too.'),
        ('Rotation libre', "On peut se tourner en attaquant. Vaut pour tous, l'ennemi aussi."),
        ('Freies Drehen', 'Man kann sich beim Angreifen drehen. Gilt für alle, auch für den Feind.')),
    row('GAMEPLAY', 'NO_MUSOU_PAUSE', T,
        ('No Musou Pause', 'No pause before a Musou attack.'),
        ('Musou sans pause', "Pas de pause avant une attaque Musou."),
        ('Musou ohne Pause', 'Keine Pause vor einem Musou-Angriff.')),
    row('GAMEPLAY', 'L1_CAMERA', T,
        ('L1 Camera While Fighting', 'The L1 button also centers the camera while you attack.'),
        ('Caméra L1 en combat', "La touche L1 centre aussi la caméra pendant l'attaque."),
        ('L1-Kamera im Kampf', 'Die L1-Taste zentriert die Kamera auch während des Angriffs.')),
    row('GAMEPLAY', 'RIDE_ANYWHERE', T,
        ('Ride Anywhere', 'On a horse you can enter the areas that are closed to riders.'),
        ('Cheval partout', 'A cheval, on entre dans les zones interdites aux cavaliers.'),
        ('Reiten überall', 'Zu Pferd kommt man auch in die für Reiter gesperrten Gebiete.')),
    row('GAMEPLAY', 'MOUNTED_PICKUP', T,
        ('Pick Up Items Mounted', 'Items can be picked up from horseback.'),
        ('Objets à cheval', 'On ramasse les objets depuis le cheval.'),
        ('Aufheben zu Pferd', 'Gegenstände lassen sich vom Pferd aus aufheben.')),
    row('GAMEPLAY', 'INF_TIME', T,
        ('Infinite Time Limit', 'The battle does not end when the time runs out.'),
        ('Temps illimité', "La bataille ne s'arrête pas à la fin du temps."),
        ('Unbegrenzte Zeit', 'Die Schlacht endet nicht, wenn die Zeit abläuft.')),
    row('GAMEPLAY', 'NO_KO_STEAL', T,
        ('No Knockdown Damage', 'Units knocked over by a flying body take no damage, so no K.O. is lost to it.'),
        ('Chute sans dégâts', 'Les unités renversées par un corps ne subissent pas de dégâts : aucun K.O. perdu.'),
        ('Sturz ohne Schaden', 'Von einem Körper umgeworfene Einheiten nehmen keinen Schaden: kein K.O. geht verloren.')),
    row('GAMEPLAY', 'SKIP_WITH_X', T,
        ('Skip With The | Button', 'The | button skips the logos and the event scenes.'),
        ('Passer avec X', 'La touche X passe les logos et les scènes.'),
        ('Mit X überspringen', 'Die X-Taste überspringt Logos und Ereignisszenen.')),
    row('GAMEPLAY', 'NO_IDLE_TIMER', T,
        ('No Idle Menu Timer', 'The title screen no longer starts the movie, the demo or the opening by itself.'),
        ('Menu sans minuteur', "L'écran titre ne lance plus seul la cinématique, la démo ou l'ouverture."),
        ('Menü ohne Zeitlimit', 'Der Titelbildschirm startet Film, Demo und Vorspann nicht mehr von selbst.')),
    row('GAMEPLAY', 'ITEMS_60S', T,
        ('Items Last 60 Seconds', 'Dropped items stay three times as long before they disappear.'),
        ('Objets 60 secondes', 'Les objets restent trois fois plus longtemps avant de disparaître.'),
        ('Gegenstände 60 Sekunden', 'Gegenstände bleiben dreimal so lange liegen, bevor sie verschwinden.')),
    row('GAMEPLAY', 'CPU_HIT_SPARKS', T,
        ('Hit Sparks For Everyone', 'The hit and block effects are also shown for computer units.'),
        ('Etincelles pour tous', "Les effets d'impact et de parade s'affichent aussi pour les unités de l'ordinateur."),
        ('Treffereffekte für alle', 'Treffer- und Blockeffekte erscheinen auch bei Computereinheiten.')),
    row('GAMEPLAY', 'GUARD_SAME_MOTION', T,
        ('Bodyguards Fight Like You', 'Your bodyguards use your own moves. Bodyguards of the highest rank only.'),
        ('Gardes comme vous', 'Vos gardes utilisent vos mouvements. Gardes du rang maximal seulement.'),
        ('Leibwache wie du', 'Die Leibwache nutzt deine Bewegungen. Nur Leibwachen des höchsten Rangs.')),
    row('GAMEPLAY', 'NO_ITEM_GLOW', T,
        ('No Item Glow', 'Your body does not glow while a x2 item is active.'),
        ("Sans lueur d'objet", "Le corps ne brille pas quand un objet x2 est actif."),
        ('Kein Leuchten', 'Der Körper leuchtet nicht, während ein x2-Gegenstand wirkt.')),
    row('GAMEPLAY', 'MINIMAP_OFFICERS', T,
        ('Officers On The Map', 'Officers and sub-officers are told apart from the troops on the map.'),
        ('Officiers sur la carte', 'La carte distingue les officiers et sous-officiers des troupes.'),
        ('Offiziere auf der Karte', 'Die Karte unterscheidet Offiziere und Unteroffiziere von den Truppen.')),
    row('GAMEPLAY', 'CPU_JUGGLE', T,
        ('CPU Juggle For Everyone', 'Every hit launches as low as a computer unit\'s. Not together with Player Juggle.'),
        ('Projection CPU pour tous', "Chaque coup projette aussi bas que ceux de l'ordinateur. Pas avec Projection joueur."),
        ('CPU-Wurfhöhe für alle', 'Jeder Treffer wirft so niedrig wie der einer Computereinheit. Nicht mit Spieler-Wurfhöhe.')),
    row('GAMEPLAY', 'PLAYER_JUGGLE', T,
        ('Player Juggle For Everyone', 'Every hit launches as high as the player\'s. Not together with CPU Juggle.'),
        ('Projection joueur pour tous', "Chaque coup projette aussi haut que ceux du joueur. Pas avec Projection CPU."),
        ('Spieler-Wurfhöhe für alle', 'Jeder Treffer wirft so hoch wie der des Spielers. Nicht mit CPU-Wurfhöhe.')),
    row('GAMEPLAY', 'NO_MEET_EVENTS', T,
        ('No Meet/Defeat Events', 'No event scene when you first meet a playable officer or defeat one.'),
        ('Sans scènes de rencontre', "Pas de scène à la rencontre ou à la défaite d'un officier jouable."),
        ('Keine Begegnungsszenen', 'Keine Szene, wenn man einen spielbaren Offizier trifft oder besiegt.')),
    row('GAMEPLAY', 'HE_JIN_EVENT', T,
        ('He Jin Meet Event', 'Restores the unused meeting with He Jin in the Yellow Turban Rebellion.'),
        ('Rencontre de He Jin', 'Rétablit la rencontre inutilisée avec He Jin chez les Turbans Jaunes.'),
        ('Begegnung mit He Jin', 'Stellt die unbenutzte Begegnung mit He Jin bei den Gelben Turbanen wieder her.')),
    row('GAMEPLAY', 'ALLY_HEALTHBARS', T,
        ('Allied Troop Health Bars', 'Shows the health bars of allied troops too. It fills the screen.'),
        ('Jauges des alliés', 'Affiche aussi les jauges de vie des troupes alliées. Charge l\'écran.'),
        ('Leisten der Verbündeten', 'Zeigt auch die Lebensleisten verbündeter Truppen. Füllt den Bildschirm.')),
    row('GAMEPLAY', 'CPU_INVENTORY', T,
        ('Rebalanced CPU Items', 'Officers heal less after standing up.'),
        ('Objets CPU rééquilibrés', "Les officiers se soignent moins en se relevant."),
        ('Ausgewogene CPU-Items', 'Offiziere heilen sich nach dem Aufstehen weniger.')),
    row('GAMEPLAY', 'NO_ITEM_USE', T,
        ('No Items After Standing Up', 'Nobody uses health or x2 items after standing up. Makes the game much easier.'),
        ('Sans objets au relever', "Personne n'utilise d'objet de vie ou x2 en se relevant. Rend le jeu bien plus facile."),
        ('Keine Items beim Aufstehen', 'Niemand nutzt nach dem Aufstehen Lebens- oder x2-Gegenstände. Macht das Spiel viel leichter.')),
    row('GAMEPLAY', 'ARMY_ADVANCE', T,
        ('Army Advance', 'Forces advance to fight the enemy instead of waiting in one place.'),
        ("Avancée de l'armée", "Les forces avancent vers l'ennemi au lieu d'attendre sur place."),
        ('Vormarsch der Armee', 'Die Truppen rücken gegen den Feind vor, statt an einem Ort zu warten.')),
    row('GAMEPLAY', 'REVEAL_HIDDEN', T,
        ('Reveal Hidden Units', 'All hidden units appear at the start of the battle.'),
        ('Unités cachées visibles', 'Toutes les unités cachées apparaissent dès le début de la bataille.'),
        ('Verborgene sichtbar', 'Alle verborgenen Einheiten erscheinen schon zu Beginn der Schlacht.')),
    row('GAMEPLAY', 'GATES_FOREVER', T,
        ('Gates Never Stop', 'Gates keep bringing back fallen troops, whoever governs them.'),
        ('Portes sans fin', 'Les portes ramènent sans fin les troupes tombées, quel que soit leur chef.'),
        ('Tore ohne Ende', 'Tore bringen gefallene Truppen immer wieder zurück, wer sie auch hält.')),
    # ---------------------------------------------------------------- difficulty
    row('DIFFICULTY', 'AGGRESSIVE_AI', T,
        ('Aggressive AI', 'The enemy fights better and attacks without pause. Contains the AI mods below it.'),
        ('IA agressive', "L'ennemi se bat mieux et attaque sans répit. Contient les réglages d'IA suivants."),
        ('Aggressive KI', 'Der Feind kämpft besser und greift pausenlos an. Enthält die KI-Regeln darunter.')),
    row('DIFFICULTY', 'HIGHER_AI', T,
        ('Higher AI Level', 'The computer fights better.'),
        ("Niveau d'IA supérieur", "L'ordinateur se bat mieux."),
        ('Höhere KI-Stufe', 'Der Computer kämpft besser.')),
    row('DIFFICULTY', 'FULL_MUSOU', T,
        ('AI Full Musou Attacks', 'The computer always uses long Musou attacks, against everyone.'),
        ('Musou complet pour l\'IA', "L'ordinateur utilise toujours de longues attaques Musou, contre tous."),
        ('KI mit vollem Musou', 'Der Computer setzt immer lange Musou-Angriffe ein, gegen jeden.')),
    row('DIFFICULTY', 'SCALING_OVERRIDE', T,
        ('Same Scaling For Everyone', "The difficulty scales as it does for Zhao Yun, whoever you play."),
        ('Même échelle pour tous', "La difficulté suit l'échelle de Zhao Yun, quel que soit le personnage."),
        ('Gleiche Stufung für alle', 'Die Schwierigkeit steigt wie bei Zhao Yun, wen man auch spielt.')),
    row('DIFFICULTY', 'SCALING_CLEARED', T,
        ('Scaling As If Musou Cleared', 'The harder scaling of a character who has finished Musou Mode, always.'),
        ('Echelle Musou terminé', "L'échelle plus dure d'un personnage ayant fini le mode Musou, toujours."),
        ('Stufung wie nach Musou', 'Immer die härtere Stufung einer Figur, die den Musou-Modus beendet hat.')),
    row('DIFFICULTY', 'VERY_HARD', T,
        ('Very Hard', 'Harder than Hard. Set the difficulty to HARD with it.'),
        ('Très difficile', 'Plus dur que Difficile. A utiliser avec la difficulté DIFFICILE.'),
        ('Sehr schwer', 'Schwerer als Schwer. Dazu die Schwierigkeit auf SCHWER stellen.')),
    row('DIFFICULTY', 'GUARDS_STAY', T,
        ('Guards Do Not Retreat', "Guards go on fighting when their leader falls."),
        ('Gardes sans retraite', 'Les gardes continuent le combat quand leur chef tombe.'),
        ('Wachen bleiben', 'Wachen kämpfen weiter, wenn ihr Anführer fällt.')),
    row('DIFFICULTY', 'NO_GUARD_BREAK', T,
        ('No Guard Breaking', "Nobody's guard can be broken."),
        ('Garde incassable', "La garde de personne ne peut être brisée."),
        ('Kein Blockbruch', 'Niemandes Block kann gebrochen werden.')),
    row('DIFFICULTY', 'AI_ATTACKS', T,
        ('AI Attacks Instead Of Walking', 'The computer attacks where it would walk around you.'),
        ("L'IA attaque sans tourner", "L'ordinateur attaque au lieu de tourner autour de vous."),
        ('KI greift an statt zu gehen', 'Der Computer greift an, wo er sonst um einen herumginge.')),
    row('DIFFICULTY', 'OFFICER_KOS', T,
        ('Officers Get More K.O.s', 'Officers defeat more troops away from you: morale moves faster.'),
        ('Plus de K.O. des officiers', 'Les officiers battent plus de troupes loin de vous : le moral bouge plus vite.'),
        ('Offiziere mit mehr K.O.', 'Offiziere besiegen fern von dir mehr Truppen: die Moral ändert sich schneller.')),
    row('DIFFICULTY', 'ANTI_AIR_FIX', T,
        ('Air Juggle Bug Fix', 'The computer no longer juggles you in the air without having hit you.'),
        ('Correctif de jonglage', "L'ordinateur ne vous fait plus jongler en l'air sans vous avoir touché."),
        ('Luft-Jonglier-Korrektur', 'Der Computer jongliert einen nicht mehr in der Luft, ohne getroffen zu haben.')),
    row('DIFFICULTY', 'BETTER_ARCHERS', T,
        ('Better Aiming Archers', 'Archers aim more accurately and less at random.'),
        ('Archers plus précis', 'Les archers visent plus juste et moins au hasard.'),
        ('Genauere Bogenschützen', 'Bogenschützen zielen genauer und weniger zufällig.')),
    row('DIFFICULTY', 'OFFICERS_STAY', T,
        ('Officers Do Not Retreat', "Sub-officers go on fighting when their force's leader is defeated."),
        ('Officiers sans retraite', 'Les sous-officiers continuent le combat quand le chef de leur force est vaincu.'),
        ('Offiziere bleiben', 'Unteroffiziere kämpfen weiter, wenn der Anführer ihrer Truppe besiegt ist.')),
    row('DIFFICULTY', 'ALL_RESURRECT', T,
        ('Everyone Returns From Gates', 'Sub-officers and troops that do not come back now return from the gates.'),
        ('Tous reviennent des portes', 'Les sous-officiers et les troupes qui ne reviennent pas ressortent des portes.'),
        ('Alle kehren zurück', 'Auch Unteroffiziere und Truppen, die sonst nicht wiederkommen, kehren aus den Toren zurück.')),
    row('DIFFICULTY', 'FULL_STRINGS', T,
        ('AI Full Attack Strings', 'Troops especially use their whole attack strings.'),
        ("Enchaînements complets", 'Les troupes surtout utilisent tous leurs enchaînements.'),
        ('KI mit ganzen Kombos', 'Vor allem Truppen nutzen ihre ganzen Angriffsfolgen.')),
    # ---------------------------------------------------------------- CPU features
    row('CPU', 'AI_WALK', T,
        ('AI Walk With L2', 'Hold L2 while moving to walk as the computer does. Name/Life moves to R3.'),
        ('Marche IA avec L2', "Maintenir L2 en bougeant pour marcher comme l'ordinateur. Nom/Vie passe sur R3."),
        ('KI-Gang mit L2', 'L2 beim Bewegen halten, um wie der Computer zu gehen. Name/Leben liegt dann auf R3.')),
    row('CPU', 'CPU_GUARDS', T,
        ('CPU Guards', "Uses the computer's guards instead of your bodyguards. The officer must be in the battle."),
        ('Gardes CPU', "Utilise les gardes de l'ordinateur au lieu des vôtres. L'officier doit être dans la bataille."),
        ('CPU-Wachen', 'Nutzt die Wachen des Computers statt der eigenen. Der Offizier muss in der Schlacht sein.')),
    row('CPU', 'GUARD_FORMATION', T,
        ('Bodyguard Formation', 'Your guards move into formation as a computer officer\'s do.'),
        ('Formation des gardes', "Vos gardes se mettent en formation comme ceux d'un officier de l'ordinateur."),
        ('Formation der Leibwache', 'Deine Wachen gehen in Formation wie die eines Computeroffiziers.')),
    row('CPU', 'WALK_GATES', T,
        ('Walk Through Gates', 'You pass through the gate entry points as the computer does.'),
        ('Traverser les portes', "On franchit les points d'entrée des portes comme l'ordinateur."),
        ('Durch Tore gehen', 'Man geht durch die Toreingänge wie der Computer.')),
    row('CPU', 'CPU_FEATURES', T,
        ('Some CPU Behaviour', 'Items after standing up and computer targeting for the player. Has odd effects.'),
        ('Comportements CPU', "Objets au relever et ciblage de l'ordinateur pour le joueur. Effets étranges."),
        ('Etwas CPU-Verhalten', 'Items nach dem Aufstehen und Computer-Zielwahl für den Spieler. Mit seltsamen Folgen.')),
    row('CPU', 'PLAYER_KNOCKDOWN', T,
        ('Player Can Be Knocked Down', 'Flying bodies knock you down as they do computer units.'),
        ('Joueur renversable', "Les corps projetés vous renversent comme les unités de l'ordinateur."),
        ('Spieler kann stürzen', 'Fliegende Körper werfen dich um wie Computereinheiten.')),
    row('CPU', 'CPU_KILL_MSG', T,
        ('CPU Defeat Message', 'Defeating an officer shows the message the computer gets.'),
        ('Message de victoire CPU', "Vaincre un officier affiche le message de l'ordinateur."),
        ('CPU-Siegmeldung', 'Der Sieg über einen Offizier zeigt die Meldung des Computers.')),
    row('CPU', 'CPU_MESSAGES', T,
        ('CPU Only Messages', 'Shows your own morale rising and "has begun battle with" for you too.'),
        ('Messages réservés au CPU', 'Affiche aussi pour vous la hausse du moral et "a engagé le combat".'),
        ('Nur-CPU-Meldungen', 'Zeigt auch für dich die steigende Moral und "hat den Kampf begonnen".')),
    row('CPU', 'CPU_STATS', T,
        ('CPU Stats', "You fight with the stats of the computer's officer. Only characters that are in the battle."),
        ('Statistiques CPU', "Vous avez les statistiques de l'officier de l'ordinateur. Personnages de la bataille seulement."),
        ('CPU-Werte', 'Man kämpft mit den Werten des Computeroffiziers. Nur Figuren, die in der Schlacht sind.')),
    # ---------------------------------------------------------------- extras
    row('EXTRAS', 'WEATHER', 'list:WEATHER',
        ('Weather', 'The weather of every battle.'),
        ('Météo', 'La météo de chaque bataille.'),
        ('Wetter', 'Das Wetter jeder Schlacht.')),
    row('EXTRAS', 'PLAY_AS', 'list:NPC',
        ('Play As', 'Play as a character who cannot be chosen. Choose it here, then any character in the game.'),
        ('Jouer en tant que', "Jouer un personnage non jouable. Le choisir ici, puis n'importe quel personnage."),
        ('Spielen als', 'Eine nicht wählbare Figur spielen. Hier wählen, dann im Spiel eine beliebige Figur.')),
    row('EXTRAS', 'GUARD_MODEL', 'list:GUARD_MODEL',
        ('Bodyguard Model', 'The look of your bodyguards. Highest rank only; the model must be in the battle.'),
        ('Modèle des gardes', "L'apparence de vos gardes. Rang maximal seulement ; le modèle doit être dans la bataille."),
        ('Modell der Leibwache', 'Das Aussehen der Leibwache. Nur höchster Rang; das Modell muss in der Schlacht sein.')),
    row('EXTRAS', 'GUARD_MOTION', 'list:GUARD_MOTION',
        ('Bodyguard Weapon', 'The moves and weapon of your bodyguards. Highest rank only; must be in the battle.'),
        ('Arme des gardes', "Les mouvements et l'arme de vos gardes. Rang maximal seulement ; présents dans la bataille."),
        ('Waffe der Leibwache', 'Bewegungen und Waffe der Leibwache. Nur höchster Rang; muss in der Schlacht sein.')),
    row('EXTRAS', 'GUARD_COLOR_FIX', T,
        ('Bodyguard Color Fix', 'Keep it on when your bodyguards have the model of a playable character.'),
        ('Couleur des gardes', "A garder activé quand les gardes ont le modèle d'un personnage jouable."),
        ('Farbkorrektur Leibwache', 'Eingeschaltet lassen, wenn die Leibwache das Modell einer spielbaren Figur hat.')),
]

# the lists' own words (the names of characters are the game's: chara_name)
WORDS = {
    'OFF': ('Off', 'Non', 'Aus', None),
    'ON': ('On', 'Oui', 'Ein', None),
    'Clear': ('Clear', 'Dégagé', 'Klar', None), 'Snow': ('Snow', 'Neige', 'Schnee', None),
    'Rain': ('Rain', 'Pluie', 'Regen', None), 'Thunderstorm': ('Thunderstorm', 'Orage', 'Gewitter', None),
    'Fog': ('Fog', 'Brouillard', 'Nebel', None), 'Fog 2': ('Fog 2', 'Brouillard 2', 'Nebel 2', None),
    'Bow': ('Bow', 'Arc', 'Bogen', None), 'Crossbow': ('Crossbow', 'Arbalète', 'Armbrust', None),
    'Peon Sword': ('Peon Sword', 'Epée de soldat', 'Soldatenschwert', None), 'Sword': ('Sword', 'Epée', 'Schwert', None),
    'Ruler Sword': ('Ruler Sword', 'Epée de souverain', 'Herrscherschwert', None), 'Lady': ('Lady', 'Dame', 'Dame', None),
    'Peon Spear': ('Peon Spear', 'Lance de soldat', 'Soldatenspeer', None), 'Spear': ('Spear', 'Lance', 'Speer', None),
    'Peon Halberd': ('Peon Halberd', 'Hallebarde de soldat', 'Soldatenhellebarde', None),
    'Halberd': ('Halberd', 'Hallebarde', 'Hellebarde', None),
    'Private': ('Private', 'Soldat', 'Soldat', None), 'Major': ('Major', 'Major', 'Major', None),
    'Sergeant': ('Sergeant', 'Sergent', 'Feldwebel', None), 'Bowman': ('Bowman', 'Archer', 'Bogenschütze', None),
    'First Bow': ('First Bow', 'Premier archer', 'Erster Bogen', None), 'Trooper': ('Trooper', 'Cavalier', 'Reiter', None),
    'Captain': ('Captain', 'Capitaine', 'Hauptmann', None),
    'Caped General': ('Caped General', 'Général à cape', 'General mit Umhang', None),
    'Armored General': ('Armored General', 'Général en armure', 'General in Rüstung', None),
    'Strategist': ('Strategist', 'Stratège', 'Stratege', None),
    'TITLE': ('MODIFICATIONS', 'MODIFICATIONS', 'MODIFIKATIONEN', None),
    'TITLE_HELP': ('Turn the modifications and cheats On/Off.', 'Active/désactive les modifications et les codes.',
                   'Modifikationen und Cheats ein-/ausschalten.', None),
    'CATEGORY_HELP': ('Select a category using the directional button.', "Sélectionne une catégorie à l'aide de la touche directionnelle.",
                      'Eine Kategorie mit der Richtungstaste wählen.', None),
}

# the playable officers' numbers (0 to 27): a bodyguard list entry with such a name takes the game's own name
OFFICERS = ['Zhao Yun', 'Guan Yu', 'Zhang Fei', 'Xiahou Dun', 'Dian Wei', 'Xu Zhu', 'Zhou Yu', 'Lu Xun', 'Taishi Ci',
            'Diao Chan', 'Zhuge Liang', 'Cao Cao', 'Lu Bu', 'Sun Shang Xiang', 'Liu Bei', 'Sun Jian', 'Sun Quan',
            'Dong Zhuo', 'Yuan Shao', 'Ma Chao', 'Huang Zhong', 'Xiahou Yuan', 'Zhang Liao', 'Sima Yi', 'Lu Meng',
            'Gan Ning', 'Jiang Wei', 'Zhang Jiao']

LANGS = ['EN', 'FR', 'DE', 'JP']


def text(entry, lang, part):
    """label (part 0) or help (part 1) of a row in a language, English where the language has none"""
    k = LANGS.index(lang)
    if lang == 'JP' and entry[1] in J.ROWS:
        return J.ROWS[entry[1]][part]
    t = entry[3 + k] if 3 + k < len(entry) else None
    return (t or entry[3])[part]


def encode(s, lang, help_line):
    """a C string literal of s as that release's text windows show it"""
    if lang == 'FR':
        return OT.c_string(OT.encode(s, OT.FR_HELP))
    if lang == 'DE':
        return OT.c_string(OT.encode(s, dict(OT.DE_HELP, **{k: v for k, v in OT.DE_LABEL.items()})))
    if lang == 'JP':
        return OT.jp_string(jp_text(s))
    return OT.c_string(s.encode('ascii'))


# Japan's text windows have no half-width letters: a text that is not Japanese yet is written in the full-width
# capitals and digits its font has (data_only_knjfont: A to Z, 0 to 9, and a few signs).
JP_SIGNS = {' ': '　', '.': '．', ':': '：', '?': '？', '!': '！', '(': '（', ')': '）',
            '-': '−', "'": '’', '"': '”', ',': '、', '/': '・', '|': 'Ｘ', '&': '＆', ';': '、'}


def jp_text(s):
    if all(ord(c) > 0x7f for c in s if not c.isspace()):
        return s
    out = []
    for c in s:
        if 'a' <= c.lower() <= 'z':
            out.append(chr(0xff21 + ord(c.upper()) - 65))
        elif '0' <= c <= '9':
            out.append(chr(0xff10 + ord(c) - 48))
        elif c in JP_SIGNS:
            out.append(JP_SIGNS[c])
        elif ord(c) > 0x7f:
            out.append(c)
        else:
            raise ValueError('no Japanese sign for %r in %r' % (c, s))
    return ''.join(out)


def word(key, lang):
    if lang == 'JP' and key in J.WORDS:
        return J.WORDS[key]
    w = WORDS[key]
    return w[LANGS.index(lang)] or w[0]


def main():
    root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    ids = [r[1] for r in ROWS]
    h = ['/* pc_mods.h: the Modifications of the PC build: what the game\'s code asks (PC build only).',
         '   Written by tools/pc_port/mods_table.py from the table there: change them there, not here.',
         '',
         '   dw2_mods[MOD_x] is 0 while modification x is off (the game as it is on the PS2). A switch is 1 when on; a',
         '   list holds the number of the choice, from 1. The MODIFICATIONS screen of the option menu changes them',
         '   (port/include/pc_mods_menu.h) and port/src/mods.c keeps them in the save folder. */',
         '#ifndef PC_MODS_H', '#define PC_MODS_H', 'enum {']
    h += ['    MOD_%s,' % i for i in ids]
    h += ['    DW2_MOD_COUNT', '};', 'extern int dw2_mods[DW2_MOD_COUNT];', '#define MOD(x) (dw2_mods[MOD_##x])',
          '/* their names in the file that keeps them (port/src/mods.c) */',
          '#define DW2_MOD_NAMES ' + ', '.join('"%s"' % i.lower() for i in ids),
          '#endif', '']
    open(os.path.join(root, 'port/include/pc_mods.h'), 'w', newline='\n').write('\n'.join(h))

    t = ['/* pc_mods_text.h: the MODIFICATIONS screen\'s categories, rows and texts, in each release\'s language.',
         '   Written by tools/pc_port/mods_table.py from the table there: change them there, not here. */',
         '#ifndef PC_MODS_TEXT_H', '#define PC_MODS_TEXT_H', '#include "pc_mods.h"',
         'typedef struct { int id, category, list; const char *label, *help; } PcmRow;',
         'typedef struct { const char *name; int value; int chara; } PcmChoice;   /* chara >= 0: the game\'s name of that character */',
         'enum { PCM_LIST_NONE, PCM_LIST_WEATHER, PCM_LIST_NPC, PCM_LIST_GUARD_MODEL, PCM_LIST_GUARD_MOTION };']
    region = {'EN': None, 'FR': 'DW2_REGION == DW2_REGION_FR', 'DE': 'DW2_REGION == DW2_REGION_DE', 'JP': 'DW2_REGION == DW2_REGION_JP'}
    first = True
    for lang in ('FR', 'DE', 'JP', 'EN'):
        t.append(('#if %s' if first else '#elif %s') % region[lang] if region[lang] else '#else')
        first = False
        t.append('static const char *const pcm_category[%d] = { %s };' % (
            len(CATEGORIES), ', '.join(encode(J.CATEGORIES[c[0]] if lang == 'JP' else c[1][LANGS.index(lang)] or c[1][0], lang, False) for c in CATEGORIES)))
        t.append('static const PcmRow pcm_row[%d] = {' % len(ROWS))
        lists = {'WEATHER': 'PCM_LIST_WEATHER', 'NPC': 'PCM_LIST_NPC', 'GUARD_MODEL': 'PCM_LIST_GUARD_MODEL', 'GUARD_MOTION': 'PCM_LIST_GUARD_MOTION'}
        for r in ROWS:
            cat = [c[0] for c in CATEGORIES].index(r[0])
            lst = lists[r[2][5:]] if r[2].startswith('list:') else 'PCM_LIST_NONE'
            t.append('    { MOD_%s, %d, %s, %s, %s },' % (r[1], cat, lst, encode(text(r, lang, 0), lang, False), encode(text(r, lang, 1), lang, True)))
        t.append('};')
        for key in ('OFF', 'ON', 'TITLE_HELP', 'CATEGORY_HELP'):
            t.append('#define PCM_%s %s' % (key, encode(word(key, lang), lang, key.endswith('HELP'))))
        # (the title is a label in the option screen's own letters: plain capitals in every release)
        t.append('#define PCM_TITLE %s' % OT.c_string(word('TITLE', lang).encode('ascii')))
        # the lists: a name of the table's, or the game's own name of a character
        usable = [w for w in L.WEATHER if 'Cannot' not in w[0]]
        t.append('static const PcmChoice pcm_weather[%d] = { %s };' % (
            len(usable), ', '.join('{ %s, %d, -1 }' % (encode(word(n, lang), lang, False), p[0][2] & 0xff) for n, p in usable)))
        def guard(items):
            out = []
            for n, v, ea in items:
                if n in OFFICERS and n not in WORDS:
                    out.append('{ 0, %d, %d }' % (v, OFFICERS.index(n)))
                else:
                    out.append('{ %s, %d, -1 }' % (encode(word(n, lang), lang, False), v))
            return ', '.join(out)
        t.append('static const PcmChoice pcm_guard_model[%d] = { %s };' % (len(L.GUARD_MODEL), guard(L.GUARD_MODEL)))
        t.append('static const PcmChoice pcm_guard_motion[%d] = { %s };' % (len(L.GUARD_MOTION), guard(L.GUARD_MOTION)))
    t.append('#endif')
    t += ['#define PCM_ROWS %d' % len(ROWS), '#define PCM_CATEGORIES %d' % len(CATEGORIES),
          '/* PLAY AS: the characters 28 to 253, by the game\'s own names (chara_name) */',
          '#define PCM_NPC_FIRST %d' % min(v for n, v in L.NPC), '#define PCM_NPC_LAST %d' % max(v for n, v in L.NPC),
          '#endif', '']
    open(os.path.join(root, 'port/include/pc_mods_text.h'), 'w', newline='\n').write('\n'.join(t))
    d = ['/* pc_mods_data.h: table contents of the Modifications (port/src/mods.c).',
         '   Written by tools/pc_port/mods_table.py from tools/pc_port/mods_lists.py: change them there, not here. */',
         '#ifndef PC_MODS_DATA_H', '#define PC_MODS_DATA_H',
         '/* REBALANCED CPU ITEMS: the item byte of an entry of unit_data_table (seven bytes each, the item the last) */',
         'static const struct { unsigned short at; unsigned char value; } mods_cpu_inventory[%d] = {' % len(L.CPU_INVENTORY)]
    for k in range(0, len(L.CPU_INVENTORY), 8):
        d.append('    ' + ' '.join('{ %d, 0x%02x },' % av for av in L.CPU_INVENTORY[k:k + 8]))
    d += ['};', '#endif', '']
    open(os.path.join(root, 'port/include/pc_mods_data.h'), 'w', newline='\n').write('\n'.join(d))
    print('%d modifications in %d categories; lists: weather %d, play as %d, bodyguard model %d, motion %d'
          % (len(ROWS), len(CATEGORIES), len(usable), len(L.NPC), len(L.GUARD_MODEL), len(L.GUARD_MOTION)))


if __name__ == '__main__':
    main()
