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

kind 'percent' is 0 through 100. 'toggle' is off or on. 'mode' selects an entry in MODES.
'list:NAME' takes its choices from a list below (0 is off, the game as it is).
The command font and the help window have different alphabets. Use the same encodings as option_text.py.
"""
import os, sys, unicodedata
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
    row('VISUALS', 'UNIT_PERCENT', 'percent',
        ('Unit Count', '0% keeps the original count. 100% draws all units in view. L2 and R2 change it by 10. Applies next battle.'),
        ('Unités visibles', "0% garde le nombre initial. 100% affiche toutes les unités en vue. L2 et R2 règlent par 10. Dès la prochaine bataille."),
        ('Einheiten', '0% zeigt die normale Anzahl, 100% alle Einheiten im Blick. L2 und R2 ändern den Wert um 10. Ab der nächsten Schlacht.')),
    row('VISUALS', 'FOG_PERCENT', 'percent',
        ('Fog', '0% clears the fog and shows the whole map. 100% restores the original fog. L2 and R2 change it by 10.'),
        ('Brouillard', "0% enlève le brouillard et montre toute la carte. 100% rétablit le brouillard initial. L2 et R2 règlent par 10."),
        ('Nebel', '0% zeigt die ganze Karte ohne Nebel. 100% stellt den normalen Nebel wieder her. L2 und R2 ändern den Wert um 10.')),
    row('VISUALS', 'NO_MODEL_CULL', T,
        ('No Model Disappearing', 'Keeps units already on screen when a crowd exceeds the Unit Count limit.'),
        ('Pas de disparition', "Garde les unités déjà affichées quand la limite est atteinte."),
        ('Kein Verschwinden', 'Hält bereits sichtbare Einheiten im Bild, wenn die Grenze erreicht ist.')),
    row('VISUALS', 'NO_BLACK_BARS', T,
        ('No Black Bars In Events', 'Shows the full picture in cinematic events.'),
        ('Sans bandes noires', "Affiche l'image entière pendant les événements."),
        ('Keine schwarzen Balken', 'Zeigt in Ereignissen das ganze Bild.')),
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
    row('VISUALS', 'MINIMAP_OFFICERS', T,
        ('Officers On The Map', 'Distinguishes officers and sub-officers from troops on the map. Requires the HUD.'),
        ('Officiers sur la carte', "La carte distingue les officiers et sous-officiers des troupes quand les infos sont affichées."),
        ('Offiziere auf der Karte', 'Die Karte unterscheidet Offiziere und Unteroffiziere von den Truppen. Das HUD muss sichtbar sein.')),
    row('VISUALS', 'NAME_DISPLAY', 'mode',
        ('Names And Life', 'Always On keeps names and life visible. Allied Bars shows health bars for both sides. Both combines them.'),
        ('Noms et vie', "Toujours garde les noms et la vie visibles. Jauges alliées affiche les jauges des deux camps. Les deux combine ces effets."),
        ('Namen und Leben', 'Immer zeigt Namen und Leben ständig an. Alle Balken zeigt die Lebensbalken beider Seiten. Beides kombiniert die Effekte.')),
    row('VISUALS', 'HEALTHBARS', T,
        ('Alternate Health Bars', "Units' health bars drawn in another style."),
        ('Jauges alternatives', 'Les jauges de vie des unités dans un autre style.'),
        ('Andere Lebensleisten', 'Die Lebensleisten der Einheiten in einem anderen Stil.')),
    # ---------------------------------------------------------------- gameplay
    row('GAMEPLAY', 'JUGGLE_HEIGHT', 'mode',
        ('Juggle Height', 'Vanilla keeps the original heights. CPU launches everyone lower. Player launches everyone higher.'),
        ('Hauteur de projection', 'Origine garde les hauteurs du jeu. CPU projette tout le monde moins haut. Joueur projette tout le monde plus haut.'),
        ('Wurfhöhe', 'Standard behält die ursprünglichen Höhen. CPU wirft alle niedrig, Spieler wirft alle hoch.')),
    row('GAMEPLAY', 'OFFICER_EVENTS', 'mode',
        ('Officer Events', 'He Jin adds his meeting in the Yellow Turban Rebellion. Off skips officer meeting and defeat scenes.'),
        ('Scènes des officiers', 'He Jin ajoute sa rencontre chez les Turbans Jaunes. Non passe les scènes de rencontre et de défaite des officiers.'),
        ('Offiziersszenen', 'He Jin fügt seine Begegnung bei den Gelben Turbanen hinzu. Aus überspringt Begegnungen und Niederlagen der Offiziere.')),
    row('GAMEPLAY', 'RECOVERY_ITEMS', 'mode',
        ('Recovery Items', 'Rebalanced reduces officer healing. None prevents health and x2 items after standing up.'),
        ('Objets au relever', 'Rééquilibrés réduit les soins des officiers. Aucun empêche les objets de vie et x2 au relever.'),
        ('Items beim Aufstehen', 'Angepasst verringert die Heilung der Offiziere. Keine verhindert Heilung und x2-Items beim Aufstehen.')),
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
    row('GAMEPLAY', 'NO_ITEM_GLOW', T,
        ('No Item Glow', 'Your body does not glow while a x2 item is active.'),
        ("Sans lueur d'objet", "Le corps ne brille pas quand un objet x2 est actif."),
        ('Kein Leuchten', 'Der Körper leuchtet nicht, während ein x2-Gegenstand wirkt.')),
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
        ('Aggressive AI Preset', 'Enemies attack more often. The five dimmed settings are on while this preset is active.'),
        ('Profil IA agressive', "Les ennemis attaquent plus souvent. Ce profil active les cinq réglages grisés."),
        ('Vorgabe aggressive KI', 'Gegner greifen häufiger an. Diese Vorgabe aktiviert die fünf abgedunkelten Optionen.')),
    row('DIFFICULTY', 'VERY_HARD', T,
        ('Very Hard Preset', 'Use with Hard difficulty. Boosts enemies and changes scaling, aim, attack strings and some AI ranks.'),
        ('Profil très difficile', 'A utiliser en Difficile. Renforce les ennemis et modifie la progression, la visée, les combos et certains rangs IA.'),
        ('Vorgabe sehr schwer', 'Auf Schwer verwenden. Stärkt Gegner und ändert Stufung, Zielen, Kombos und einige KI-Ränge.')),
    row('DIFFICULTY', 'HIGHER_AI', T,
        ('Higher AI Level', 'The computer fights better.'),
        ("Niveau d'IA supérieur", "L'ordinateur se bat mieux."),
        ('Höhere KI-Stufe', 'Der Computer kämpft besser.')),
    row('DIFFICULTY', 'SCALING_OVERRIDE', T,
        ('Same Scaling For Everyone', "The difficulty scales as it does for Zhao Yun, whoever you play."),
        ('Même échelle pour tous', "La difficulté suit l'échelle de Zhao Yun, quel que soit le personnage."),
        ('Gleiche Stufung für alle', 'Die Schwierigkeit steigt wie bei Zhao Yun, wen man auch spielt.')),
    row('DIFFICULTY', 'BETTER_ARCHERS', T,
        ('Better Aiming Archers', 'Archers aim more accurately and less at random.'),
        ('Archers plus précis', 'Les archers visent plus juste et moins au hasard.'),
        ('Genauere Bogenschützen', 'Bogenschützen zielen genauer und weniger zufällig.')),
    row('DIFFICULTY', 'FULL_STRINGS', T,
        ('AI Full Attack Strings', 'Troops especially use their whole attack strings.'),
        ("Enchaînements complets", 'Les troupes surtout utilisent tous leurs enchaînements.'),
        ('KI mit ganzen Kombos', 'Vor allem Truppen nutzen ihre ganzen Angriffsfolgen.')),
    row('DIFFICULTY', 'ANTI_AIR_FIX', T,
        ('Air Juggle Bug Fix', 'The computer no longer juggles you in the air without having hit you.'),
        ('Correctif de jonglage', "L'ordinateur ne vous fait plus jongler en l'air sans vous avoir touché."),
        ('Luft-Jonglier-Korrektur', 'Der Computer jongliert einen nicht mehr in der Luft, ohne getroffen zu haben.')),
    row('DIFFICULTY', 'FULL_MUSOU', T,
        ('AI Full Musou Attacks', 'The computer always uses long Musou attacks, against everyone.'),
        ('Musou complet pour l\'IA', "L'ordinateur utilise toujours de longues attaques Musou, contre tous."),
        ('KI mit vollem Musou', 'Der Computer setzt immer lange Musou-Angriffe ein, gegen jeden.')),
    row('DIFFICULTY', 'SCALING_CLEARED', T,
        ('Scaling As If Musou Cleared', 'The harder scaling of a character who has finished Musou Mode, always.'),
        ('Echelle Musou terminé', "L'échelle plus dure d'un personnage ayant fini le mode Musou, toujours."),
        ('Stufung wie nach Musou', 'Immer die härtere Stufung einer Figur, die den Musou-Modus beendet hat.')),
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
    row('DIFFICULTY', 'OFFICERS_STAY', T,
        ('Officers Do Not Retreat', "Sub-officers go on fighting when their force's leader is defeated."),
        ('Officiers sans retraite', 'Les sous-officiers continuent le combat quand le chef de leur force est vaincu.'),
        ('Offiziere bleiben', 'Unteroffiziere kämpfen weiter, wenn der Anführer ihrer Truppe besiegt ist.')),
    row('DIFFICULTY', 'ALL_RESURRECT', T,
        ('Everyone Returns From Gates', 'Sub-officers and troops that do not come back now return from the gates.'),
        ('Tous reviennent des portes', 'Les sous-officiers et les troupes qui ne reviennent pas ressortent des portes.'),
        ('Alle kehren zurück', 'Auch Unteroffiziere und Truppen, die sonst nicht wiederkommen, kehren aus den Toren zurück.')),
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
    row('EXTRAS', 'BODYGUARD_WEAPON', 'list:GUARD_MOTION',
        ('Bodyguard Weapon', 'Highest rank only. Match Player copies your moves. A specific weapon must be present in the battle.'),
        ('Arme des gardes', "Rang maximal seulement. Comme vous copie vos mouvements. Une arme choisie doit être présente dans la bataille."),
        ('Waffe der Leibwache', 'Nur für den höchsten Rang. Wie Spieler übernimmt deine Bewegungen. Die gewählte Waffe muss in der Schlacht sein.')),
    row('EXTRAS', 'GUARD_COLOR_FIX', T,
        ('Bodyguard Color Fix', 'Keep it on when your bodyguards have the model of a playable character.'),
        ('Couleur des gardes', "A garder activé quand les gardes ont le modèle d'un personnage jouable."),
        ('Farbkorrektur Leibwache', 'Eingeschaltet lassen, wenn die Leibwache das Modell einer spielbaren Figur hat.')),
]

# The index is the saved value. Zero is the original behavior in every selector.
# Keep these constants in the settings header so the resolver and menu agree.
MODES = {
    'JUGGLE_HEIGHT': [('JUGGLE_NORMAL', 'Vanilla', 'Origine', 'Standard'),
                      ('JUGGLE_CPU', 'CPU', 'CPU', 'CPU'), ('JUGGLE_PLAYER', 'Player', 'Joueur', 'Spieler')],
    'OFFICER_EVENTS': [('EVENTS_NORMAL', 'Vanilla', 'Origine', 'Standard'),
                       ('EVENTS_HE_JIN', 'He Jin', 'He Jin', 'He Jin'), ('EVENTS_OFF', 'Off', 'Non', 'Aus')],
    'RECOVERY_ITEMS': [('ITEMS_NORMAL', 'Vanilla', 'Origine', 'Standard'),
                       ('ITEMS_REBALANCED', 'Rebalanced', 'Rééquilibrés', 'Angepasst'), ('ITEMS_NONE', 'None', 'Aucun', 'Keine')],
    'NAME_DISPLAY': [('NAMES_NORMAL', 'Vanilla', 'Origine', 'Standard'),
                     ('NAMES_ALWAYS', 'Always On', 'Toujours', 'Immer'), ('NAMES_ALLIES', 'Allied Bars', 'Jauges alliées', 'Alle Balken'),
                     ('NAMES_BOTH', 'Both', 'Les deux', 'Beides')],
}

# Existing bodyguard weapon IDs stay at 1 through 24, even though the menu
# puts Match Player next to the original choice.
MATCH_PLAYER = 25

# the lists' own words (the names of characters are the game's: chara_name)
WORDS = {
    'Match Player': ('Match Player', 'Comme vous', 'Wie Spieler', None),
    'PARTIAL': ('Partial', 'Partiel', 'Teilweise', None),
    'COUNT_HELP': ('At 100% Unit Count every unit fits. Lower Unit Count to change this setting.',
                   'Avec toutes les unités visibles, ce réglage est inutile. Réduisez le nombre pour le modifier.',
                   'Bei 100% sind alle Einheiten sichtbar. Für diese Option den Wert verringern.', None),
    'HUD_HELP': ('No HUD hides the map. Turn it off to change the officer markers.',
                 'Sans affichage masque la carte. Rétablissez les infos pour modifier les repères.',
                 'Ohne HUD ist die Karte ausgeblendet. Zum Ändern der Markierungen das HUD einblenden.', None),
    'AI_HELP': ('Aggressive AI turns this on. Turn off that preset to restore your own setting.',
                'Le profil IA agressive active ce réglage. Désactivez ce profil pour retrouver votre choix.',
                'Die aggressive KI aktiviert diese Option. Vorgabe ausschalten, um die eigene Wahl wiederherzustellen.', None),
    'HARD_HELP': ('Very Hard turns this on. Turn off that preset to restore your own setting.',
                  'Le profil Très difficile active ce réglage. Désactivez ce profil pour retrouver votre choix.',
                  'Sehr schwer aktiviert diese Option. Vorgabe ausschalten, um die eigene Wahl wiederherzustellen.', None),
    'BOTH_HELP': ('Both presets turn this on. Turn off both to restore your own setting.',
                  'Les deux profils activent ce réglage. Désactivez les deux pour retrouver votre choix.',
                  'Beide Vorgaben aktivieren diese Option. Beide ausschalten, um die eigene Wahl wiederherzustellen.', None),
    'PARTIAL_HELP': ('Very Hard raises some AI ranks. Turn this on to apply both rank changes.',
                     'Très difficile améliore certains rangs IA. Activez ce réglage pour modifier tous les rangs.',
                     'Sehr schwer hebt einige KI-Ränge an. Einschalten, um beide Änderungen zu aktivieren.', None),
    'CATEGORY': ('CATEGORY', 'CATEGORIE', 'KATEGORIE', None),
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
    'TITLE_HELP': ('Adjust the visuals, gameplay and difficulty settings.', 'Modifiez les graphismes, le jeu et la difficulté.',
                   'Grafik, Spielablauf und Schwierigkeit anpassen.', None),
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


def help_text(s, lang):
    """a C string literal of s as that release's text windows show it"""
    if lang == 'FR':
        return OT.c_string(OT.encode(s, OT.FR_HELP))
    if lang == 'DE':
        return OT.c_string(OT.encode(s, dict(OT.DE_HELP, **{k: v for k, v in OT.DE_LABEL.items()})))
    if lang == 'JP':
        return OT.jp_string(jp_text(s))
    return OT.c_string(s.encode('ascii'))


# The large italic command sheet has no apostrophe, slash or controller icons.
# Keep the original explanations (including button icons) in the help window.
CAPTIONS = {
    'EN': {'SKIP_WITH_X': 'Skip With X'},
    'FR': {'NO_ITEM_GLOW': 'Sans halo des objets',
           'ARMY_ADVANCE': 'Avancée des troupes', 'HIGHER_AI': 'Niveau IA supérieur',
           'FULL_MUSOU': 'Musou complet pour IA', 'AI_ATTACKS': 'IA offensive'},
    'DE': {},
}


def caption(s, lang, choice=False):
    """The exact alphabets shared by the option sheets of these releases."""
    s = s.upper()
    if lang == 'FR':
        s = ''.join(c for c in unicodedata.normalize('NFD', s) if not unicodedata.combining(c))
    data = OT.encode(s, OT.DE_LABEL if lang == 'DE' else {})
    allowed = b'0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ.'
    if lang in ('FR', 'DE'):
        allowed += b'[]^-'
    if choice and lang == 'EN':
        allowed += b':!?-'
    if not data or len(data) >= 96 or set(data) - set(allowed):
        raise ValueError('unsupported option text for %s: %r' % (lang, s))
    return OT.c_string(data)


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
    assert len(ids) == len(set(ids)) and {r[1] for r in ROWS if r[2] == 'mode'} == set(MODES)
    assert sorted(v + 1 for _, v, _ in L.GUARD_MOTION) == list(range(1, MATCH_PLAYER))
    motions = [('Match Player', MATCH_PLAYER - 1, None)] + L.GUARD_MOTION
    h = ['/* pc_mods.h: the Modifications of the PC build: what the game\'s code asks (PC build only).',
         '   Written by tools/pc_port/mods_table.py from the table there: change them there, not here.',
         '',
         '   A switch is 0 or 1. Selectors use the values below. Percentages range from 0 to 100.',
         '   The original game has 0% extra units and 100% fog. The MODIFICATIONS screen changes the values',
         '   (port/include/pc_mods_menu.h) and port/src/mods.c keeps them in the save folder. */',
         '#ifndef PC_MODS_H', '#define PC_MODS_H', 'enum {']
    h += ['    MOD_%s,' % i for i in ids]
    h += ['    DW2_PREF_COUNT,', '    /* Game flags derived from selectors. No separate menu rows or saved keys. */',
          '    MOD_CPU_JUGGLE = DW2_PREF_COUNT, MOD_PLAYER_JUGGLE, MOD_NO_MEET_EVENTS, MOD_NO_ITEM_USE, MOD_ALLY_HEALTHBARS,',
          '    DW2_MOD_COUNT', '};']
    for choices in MODES.values():
        h.append('enum { ' + ', '.join('DW2_' + c[0] for c in choices) + ' };')
    h += ['enum { DW2_MATCH_PLAYER = %d };' % MATCH_PLAYER,
          'extern int dw2_mods[DW2_MOD_COUNT];', '#define MOD(x) (dw2_mods[MOD_##x])',
          '/* their names in the file that keeps them (port/src/mods.c) */',
          '#define DW2_MOD_NAMES ' + ', '.join('"%s"' % i.lower() for i in ids),
          '#endif', '']
    open(os.path.join(root, 'port/include/pc_mods.h'), 'w', newline='\n').write('\n'.join(h))

    t = ['/* pc_mods_text.h: the MODIFICATIONS screen\'s categories, rows and texts, in each release\'s language.',
         '   Written by tools/pc_port/mods_table.py from the table there: change them there, not here. */',
         '#ifndef PC_MODS_TEXT_H', '#define PC_MODS_TEXT_H', '#include "pc_mods.h"',
         'typedef struct { int id, category, list; const char *label, *help; } PcmRow;',
         'typedef struct { const char *name; int value; int chara; } PcmChoice;   /* chara >= 0: the game\'s name of that character */',
         'typedef struct { int count; const char *text[%d]; } PcmMode;' % max(map(len, MODES.values())),
         'enum { PCM_LIST_NONE, PCM_LIST_PERCENT, PCM_LIST_WEATHER, PCM_LIST_NPC, PCM_LIST_GUARD_MODEL, PCM_LIST_GUARD_MOTION, PCM_LIST_MODE };']
    region = {'EN': None, 'FR': 'DW2_REGION == DW2_REGION_FR', 'DE': 'DW2_REGION == DW2_REGION_DE', 'JP': 'DW2_REGION == DW2_REGION_JP'}
    first = True
    for lang in ('FR', 'DE', 'JP', 'EN'):
        t.append(('#if %s' if first else '#elif %s') % region[lang] if region[lang] else '#else')
        first = False
        # Japan uses English command labels, with the Japanese text in the advice line.
        sheet = 'EN' if lang == 'JP' else lang
        t.append('#define PCM_CATEGORY %s' % caption(word('CATEGORY', sheet), sheet))
        t.append('static const char *const pcm_category[%d] = { %s };' % (
            len(CATEGORIES), ', '.join(caption(c[1][LANGS.index(sheet)], sheet, True) for c in CATEGORIES)))
        t.append('static const PcmMode pcm_modes[] = {')
        for key, choices in MODES.items():
            names = ', '.join(caption(c[1 + LANGS.index(sheet)], sheet, True) for c in choices)
            t.append('    { %d, { %s } },  /* %s */' % (len(choices), names, key))
        t.append('};')
        t.append('#define PCM_PARTIAL %s' % caption(word('PARTIAL', sheet), sheet, True))
        t.append('static const PcmRow pcm_row[%d] = {' % len(ROWS))
        lists = {'WEATHER': 'PCM_LIST_WEATHER', 'NPC': 'PCM_LIST_NPC', 'GUARD_MODEL': 'PCM_LIST_GUARD_MODEL', 'GUARD_MOTION': 'PCM_LIST_GUARD_MOTION'}
        for r in ROWS:
            cat = [c[0] for c in CATEGORIES].index(r[0])
            lst = 'PCM_LIST_PERCENT' if r[2] == 'percent' else 'PCM_LIST_NONE'
            if r[2] == 'mode':
                lst = 'PCM_LIST_MODE + %d' % list(MODES).index(r[1])
            elif r[2].startswith('list:'):
                lst = lists[r[2][5:]]
            label = CAPTIONS[sheet].get(r[1], text(r, sheet, 0))
            advice = text(r, lang, 1)
            if lang == 'JP':
                advice = text(r, lang, 0) + '　' + advice
            t.append('    { MOD_%s, %d, %s, %s, %s },' % (r[1], cat, lst, caption(label, sheet), help_text(advice, lang)))
        t.append('};')
        for key in ('TITLE_HELP', 'CATEGORY_HELP', 'COUNT_HELP', 'HUD_HELP', 'AI_HELP', 'HARD_HELP', 'BOTH_HELP', 'PARTIAL_HELP'):
            t.append('#define PCM_%s %s' % (key, help_text(word(key, lang), lang)))
        t.append('#define PCM_TITLE %s' % caption(word('TITLE', sheet), sheet))
        # the lists: a name of the table's, or the game's own name of a character
        usable = [w for w in L.WEATHER if 'Cannot' not in w[0]]
        t.append('static const PcmChoice pcm_weather[%d] = { %s };' % (
            len(usable), ', '.join('{ %s, %d, -1 }' % (caption(word(n, sheet), sheet, True), p[0][2] & 0xff) for n, p in usable)))
        def guard(items):
            out = []
            for n, v, ea in items:
                if n in OFFICERS and n not in WORDS:
                    out.append('{ 0, %d, %d }' % (v, OFFICERS.index(n)))
                else:
                    out.append('{ %s, %d, -1 }' % (caption(word(n, sheet), sheet, True), v))
            return ', '.join(out)
        t.append('static const PcmChoice pcm_guard_model[%d] = { %s };' % (len(L.GUARD_MODEL), guard(L.GUARD_MODEL)))
        t.append('static const PcmChoice pcm_guard_motion[%d] = { %s };' % (len(motions), guard(motions)))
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
          % (len(ROWS), len(CATEGORIES), len(usable), len(L.NPC), len(L.GUARD_MODEL), len(motions)))


if __name__ == '__main__':
    main()
