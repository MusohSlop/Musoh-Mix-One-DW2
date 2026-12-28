/* pc_mods_text.h: the MODIFICATIONS screen's categories, rows and texts, in each release's language.
   Written by tools/pc_port/mods_table.py from the table there: change them there, not here. */
#ifndef PC_MODS_TEXT_H
#define PC_MODS_TEXT_H
#include "pc_mods.h"
typedef struct { int id, category, list; const char *label, *help; } PcmRow;
typedef struct { const char *name; int value; int chara; } PcmChoice;   /* chara >= 0: the game's name of that character */
typedef struct { int count; const char *text[4]; } PcmMode;
enum { PCM_LIST_NONE, PCM_LIST_PERCENT, PCM_LIST_WEATHER, PCM_LIST_NPC, PCM_LIST_GUARD_MODEL, PCM_LIST_GUARD_MOTION, PCM_LIST_MODE };
#if DW2_REGION == DW2_REGION_FR
#define PCM_CATEGORY "CATEGORIE"
static const char *const pcm_category[5] = { "VISUELS", "JOUABILITE", "DIFFICULTE", "FONCTIONS CPU", "EXTRAS" };
static const PcmMode pcm_modes[] = {
    { 3, { "ORIGINE", "CPU", "JOUEUR" } },  /* JUGGLE_HEIGHT */
    { 3, { "ORIGINE", "HE JIN", "NON" } },  /* OFFICER_EVENTS */
    { 3, { "ORIGINE", "REEQUILIBRES", "AUCUN" } },  /* RECOVERY_ITEMS */
    { 4, { "ORIGINE", "TOUJOURS", "JAUGES ALLIEES", "LES DEUX" } },  /* NAME_DISPLAY */
};
#define PCM_PARTIAL "PARTIEL"
static const PcmRow pcm_row[59] = {
    { MOD_NO_INTERLACE, 0, PCM_LIST_NONE, "SANS ENTRELACEMENT", "Dessine les deux trames \261 l'identique : plus de tremblement." },
    { MOD_UNIT_PERCENT, 0, PCM_LIST_PERCENT, "UNITES VISIBLES", "0% garde le nombre initial. 100% affiche toutes les unit\262s en vue. L2 et R2 r\263glent par 10. D\263s la prochaine bataille." },
    { MOD_FOG_PERCENT, 0, PCM_LIST_PERCENT, "BROUILLARD", "0% enl\263ve le brouillard et montre toute la carte. 100% r\262tablit le brouillard initial. L2 et R2 r\263glent par 10." },
    { MOD_NO_MODEL_CULL, 0, PCM_LIST_NONE, "PAS DE DISPARITION", "Garde les unit\262s d\262j\261 affich\262es quand la limite est atteinte." },
    { MOD_NO_BLACK_BARS, 0, PCM_LIST_NONE, "SANS BANDES NOIRES", "Affiche l'image enti\263re pendant les \262v\262nements." },
    { MOD_FOV, 0, PCM_LIST_NONE, "CHAMP DE VISION LARGE", "La cam\262ra voit un angle plus large." },
    { MOD_HIGH_CAMERA, 0, PCM_LIST_NONE, "CAMERA PLUS HAUTE", "La cam\262ra regarde de plus haut : on voit mieux devant soi." },
    { MOD_INTRO_BLUR_FIX, 0, PCM_LIST_NONE, "INTRO SANS FLOU", "Supprime l'effet de flou du titre de la bataille." },
    { MOD_NO_HUD, 0, PCM_LIST_NONE, "SANS AFFICHAGE", "Masque la carte, la jauge de vie, le compteur de K.O. et le reste." },
    { MOD_MINIMAP_OFFICERS, 0, PCM_LIST_NONE, "OFFICIERS SUR LA CARTE", "La carte distingue les officiers et sous-officiers des troupes quand les infos sont affich\262es." },
    { MOD_NAME_DISPLAY, 0, PCM_LIST_MODE + 3, "NOMS ET VIE", "Toujours garde les noms et la vie visibles. Jauges alli\262es affiche les jauges des deux camps. Les deux combine ces effets." },
    { MOD_HEALTHBARS, 0, PCM_LIST_NONE, "JAUGES ALTERNATIVES", "Les jauges de vie des unit\262s dans un autre style." },
    { MOD_JUGGLE_HEIGHT, 1, PCM_LIST_MODE + 0, "HAUTEUR DE PROJECTION", "Origine garde les hauteurs du jeu. CPU projette tout le monde moins haut. Joueur projette tout le monde plus haut." },
    { MOD_OFFICER_EVENTS, 1, PCM_LIST_MODE + 1, "SCENES DES OFFICIERS", "He Jin ajoute sa rencontre chez les Turbans Jaunes. Non passe les sc\263nes de rencontre et de d\262faite des officiers." },
    { MOD_RECOVERY_ITEMS, 1, PCM_LIST_MODE + 2, "OBJETS AU RELEVER", "R\262\262quilibr\262s r\262duit les soins des officiers. Aucun emp\264che les objets de vie et x2 au relever." },
    { MOD_NO_TURNLOCK, 1, PCM_LIST_NONE, "ROTATION LIBRE", "On peut se tourner en attaquant. Vaut pour tous, l'ennemi aussi." },
    { MOD_NO_MUSOU_PAUSE, 1, PCM_LIST_NONE, "MUSOU SANS PAUSE", "Pas de pause avant une attaque Musou." },
    { MOD_L1_CAMERA, 1, PCM_LIST_NONE, "CAMERA L1 EN COMBAT", "La touche L1 centre aussi la cam\262ra pendant l'attaque." },
    { MOD_RIDE_ANYWHERE, 1, PCM_LIST_NONE, "CHEVAL PARTOUT", "A cheval, on entre dans les zones interdites aux cavaliers." },
    { MOD_MOUNTED_PICKUP, 1, PCM_LIST_NONE, "OBJETS A CHEVAL", "On ramasse les objets depuis le cheval." },
    { MOD_INF_TIME, 1, PCM_LIST_NONE, "TEMPS ILLIMITE", "La bataille ne s'arr\264te pas \261 la fin du temps." },
    { MOD_NO_KO_STEAL, 1, PCM_LIST_NONE, "CHUTE SANS DEGATS", "Les unit\262s renvers\262es par un corps ne subissent pas de d\262g\274ts : aucun K.O. perdu." },
    { MOD_SKIP_WITH_X, 1, PCM_LIST_NONE, "PASSER AVEC X", "La touche X passe les logos et les sc\263nes." },
    { MOD_NO_IDLE_TIMER, 1, PCM_LIST_NONE, "MENU SANS MINUTEUR", "L'\262cran titre ne lance plus seul la cin\262matique, la d\262mo ou l'ouverture." },
    { MOD_ITEMS_60S, 1, PCM_LIST_NONE, "OBJETS 60 SECONDES", "Les objets restent trois fois plus longtemps avant de dispara\266tre." },
    { MOD_CPU_HIT_SPARKS, 1, PCM_LIST_NONE, "ETINCELLES POUR TOUS", "Les effets d'impact et de parade s'affichent aussi pour les unit\262s de l'ordinateur." },
    { MOD_NO_ITEM_GLOW, 1, PCM_LIST_NONE, "SANS HALO DES OBJETS", "Le corps ne brille pas quand un objet x2 est actif." },
    { MOD_ARMY_ADVANCE, 1, PCM_LIST_NONE, "AVANCEE DES TROUPES", "Les forces avancent vers l'ennemi au lieu d'attendre sur place." },
    { MOD_REVEAL_HIDDEN, 1, PCM_LIST_NONE, "UNITES CACHEES VISIBLES", "Toutes les unit\262s cach\262es apparaissent d\263s le d\262but de la bataille." },
    { MOD_GATES_FOREVER, 1, PCM_LIST_NONE, "PORTES SANS FIN", "Les portes ram\263nent sans fin les troupes tomb\262es, quel que soit leur chef." },
    { MOD_AGGRESSIVE_AI, 2, PCM_LIST_NONE, "PROFIL IA AGRESSIVE", "Les ennemis attaquent plus souvent. Ce profil active les cinq r\262glages gris\262s." },
    { MOD_VERY_HARD, 2, PCM_LIST_NONE, "PROFIL TRES DIFFICILE", "A utiliser en Difficile. Renforce les ennemis et modifie la progression, la vis\262e, les combos et certains rangs IA." },
    { MOD_HIGHER_AI, 2, PCM_LIST_NONE, "NIVEAU IA SUPERIEUR", "L'ordinateur se bat mieux." },
    { MOD_SCALING_OVERRIDE, 2, PCM_LIST_NONE, "MEME ECHELLE POUR TOUS", "La difficult\262 suit l'\262chelle de Zhao Yun, quel que soit le personnage." },
    { MOD_BETTER_ARCHERS, 2, PCM_LIST_NONE, "ARCHERS PLUS PRECIS", "Les archers visent plus juste et moins au hasard." },
    { MOD_FULL_STRINGS, 2, PCM_LIST_NONE, "ENCHAINEMENTS COMPLETS", "Les troupes surtout utilisent tous leurs encha\266nements." },
    { MOD_ANTI_AIR_FIX, 2, PCM_LIST_NONE, "CORRECTIF DE JONGLAGE", "L'ordinateur ne vous fait plus jongler en l'air sans vous avoir touch\262." },
    { MOD_FULL_MUSOU, 2, PCM_LIST_NONE, "MUSOU COMPLET POUR IA", "L'ordinateur utilise toujours de longues attaques Musou, contre tous." },
    { MOD_SCALING_CLEARED, 2, PCM_LIST_NONE, "ECHELLE MUSOU TERMINE", "L'\262chelle plus dure d'un personnage ayant fini le mode Musou, toujours." },
    { MOD_GUARDS_STAY, 2, PCM_LIST_NONE, "GARDES SANS RETRAITE", "Les gardes continuent le combat quand leur chef tombe." },
    { MOD_NO_GUARD_BREAK, 2, PCM_LIST_NONE, "GARDE INCASSABLE", "La garde de personne ne peut \264tre bris\262e." },
    { MOD_AI_ATTACKS, 2, PCM_LIST_NONE, "IA OFFENSIVE", "L'ordinateur attaque au lieu de tourner autour de vous." },
    { MOD_OFFICER_KOS, 2, PCM_LIST_NONE, "PLUS DE K.O. DES OFFICIERS", "Les officiers battent plus de troupes loin de vous : le moral bouge plus vite." },
    { MOD_OFFICERS_STAY, 2, PCM_LIST_NONE, "OFFICIERS SANS RETRAITE", "Les sous-officiers continuent le combat quand le chef de leur force est vaincu." },
    { MOD_ALL_RESURRECT, 2, PCM_LIST_NONE, "TOUS REVIENNENT DES PORTES", "Les sous-officiers et les troupes qui ne reviennent pas ressortent des portes." },
    { MOD_AI_WALK, 3, PCM_LIST_NONE, "MARCHE IA AVEC L2", "Maintenir L2 en bougeant pour marcher comme l'ordinateur. Nom/Vie passe sur R3." },
    { MOD_CPU_GUARDS, 3, PCM_LIST_NONE, "GARDES CPU", "Utilise les gardes de l'ordinateur au lieu des v\272tres. L'officier doit \264tre dans la bataille." },
    { MOD_GUARD_FORMATION, 3, PCM_LIST_NONE, "FORMATION DES GARDES", "Vos gardes se mettent en formation comme ceux d'un officier de l'ordinateur." },
    { MOD_WALK_GATES, 3, PCM_LIST_NONE, "TRAVERSER LES PORTES", "On franchit les points d'entr\262e des portes comme l'ordinateur." },
    { MOD_CPU_FEATURES, 3, PCM_LIST_NONE, "COMPORTEMENTS CPU", "Objets au relever et ciblage de l'ordinateur pour le joueur. Effets \262tranges." },
    { MOD_PLAYER_KNOCKDOWN, 3, PCM_LIST_NONE, "JOUEUR RENVERSABLE", "Les corps projet\262s vous renversent comme les unit\262s de l'ordinateur." },
    { MOD_CPU_KILL_MSG, 3, PCM_LIST_NONE, "MESSAGE DE VICTOIRE CPU", "Vaincre un officier affiche le message de l'ordinateur." },
    { MOD_CPU_MESSAGES, 3, PCM_LIST_NONE, "MESSAGES RESERVES AU CPU", "Affiche aussi pour vous la hausse du moral et \"a engag\262 le combat\"." },
    { MOD_CPU_STATS, 3, PCM_LIST_NONE, "STATISTIQUES CPU", "Vous avez les statistiques de l'officier de l'ordinateur. Personnages de la bataille seulement." },
    { MOD_WEATHER, 4, PCM_LIST_WEATHER, "METEO", "La m\262t\262o de chaque bataille." },
    { MOD_PLAY_AS, 4, PCM_LIST_NPC, "JOUER EN TANT QUE", "Jouer un personnage non jouable. Le choisir ici, puis n'importe quel personnage." },
    { MOD_GUARD_MODEL, 4, PCM_LIST_GUARD_MODEL, "MODELE DES GARDES", "L'apparence de vos gardes. Rang maximal seulement ; le mod\263le doit \264tre dans la bataille." },
    { MOD_BODYGUARD_WEAPON, 4, PCM_LIST_GUARD_MOTION, "ARME DES GARDES", "Rang maximal seulement. Comme vous copie vos mouvements. Une arme choisie doit \264tre pr\262sente dans la bataille." },
    { MOD_GUARD_COLOR_FIX, 4, PCM_LIST_NONE, "COULEUR DES GARDES", "A garder activ\262 quand les gardes ont le mod\263le d'un personnage jouable." },
};
#define PCM_TITLE_HELP "Modifiez les graphismes, le jeu et la difficult\262."
#define PCM_CATEGORY_HELP "S\262lectionne une cat\262gorie \261 l'aide de la touche directionnelle."
#define PCM_COUNT_HELP "Avec toutes les unit\262s visibles, ce r\262glage est inutile. R\262duisez le nombre pour le modifier."
#define PCM_HUD_HELP "Sans affichage masque la carte. R\262tablissez les infos pour modifier les rep\263res."
#define PCM_AI_HELP "Le profil IA agressive active ce r\262glage. D\262sactivez ce profil pour retrouver votre choix."
#define PCM_HARD_HELP "Le profil Tr\263s difficile active ce r\262glage. D\262sactivez ce profil pour retrouver votre choix."
#define PCM_BOTH_HELP "Les deux profils activent ce r\262glage. D\262sactivez les deux pour retrouver votre choix."
#define PCM_PARTIAL_HELP "Tr\263s difficile am\262liore certains rangs IA. Activez ce r\262glage pour modifier tous les rangs."
#define PCM_TITLE "MODIFICATIONS"
static const PcmChoice pcm_weather[6] = { { "DEGAGE", 0, -1 }, { "NEIGE", 1, -1 }, { "PLUIE", 2, -1 }, { "ORAGE", 3, -1 }, { "BROUILLARD", 4, -1 }, { "BROUILLARD 2", 5, -1 } };
static const PcmChoice pcm_guard_model[39] = { { 0, 0, 0 }, { 0, 1, 1 }, { 0, 2, 2 }, { 0, 3, 3 }, { 0, 4, 4 }, { 0, 5, 5 }, { 0, 6, 6 }, { 0, 7, 7 }, { 0, 8, 8 }, { 0, 9, 9 }, { 0, 10, 10 }, { 0, 11, 11 }, { 0, 12, 12 }, { 0, 13, 13 }, { 0, 14, 14 }, { 0, 15, 15 }, { 0, 16, 16 }, { 0, 17, 17 }, { 0, 18, 18 }, { 0, 19, 19 }, { 0, 20, 20 }, { 0, 21, 21 }, { 0, 22, 22 }, { 0, 23, 23 }, { 0, 24, 24 }, { 0, 25, 25 }, { 0, 26, 26 }, { 0, 27, 27 }, { "SOLDAT", 28, -1 }, { "MAJOR", 29, -1 }, { "DAME", 30, -1 }, { "SERGENT", 31, -1 }, { "ARCHER", 32, -1 }, { "PREMIER ARCHER", 33, -1 }, { "CAVALIER", 34, -1 }, { "CAPITAINE", 35, -1 }, { "GENERAL A CAPE", 36, -1 }, { "GENERAL EN ARMURE", 37, -1 }, { "STRATEGE", 38, -1 } };
static const PcmChoice pcm_guard_motion[25] = { { "COMME VOUS", 24, -1 }, { 0, 0, 0 }, { 0, 1, 1 }, { 0, 2, 2 }, { 0, 3, 3 }, { 0, 4, 4 }, { 0, 5, 5 }, { 0, 6, 6 }, { 0, 7, 7 }, { 0, 8, 8 }, { 0, 9, 9 }, { 0, 10, 10 }, { 0, 11, 11 }, { 0, 12, 12 }, { 0, 13, 13 }, { "ARC", 14, -1 }, { "ARBALETE", 15, -1 }, { "EPEE DE SOLDAT", 16, -1 }, { "EPEE", 17, -1 }, { "EPEE DE SOUVERAIN", 18, -1 }, { "DAME", 19, -1 }, { "LANCE DE SOLDAT", 20, -1 }, { "LANCE", 21, -1 }, { "HALLEBARDE DE SOLDAT", 22, -1 }, { "HALLEBARDE", 23, -1 } };
#elif DW2_REGION == DW2_REGION_DE
#define PCM_CATEGORY "KATEGORIE"
static const char *const pcm_category[5] = { "GRAFIK", "SPIELABLAUF", "SCHWIERIGKEIT", "CPU-FUNKTIONEN", "EXTRAS" };
static const PcmMode pcm_modes[] = {
    { 3, { "STANDARD", "CPU", "SPIELER" } },  /* JUGGLE_HEIGHT */
    { 3, { "STANDARD", "HE JIN", "AUS" } },  /* OFFICER_EVENTS */
    { 3, { "STANDARD", "ANGEPASST", "KEINE" } },  /* RECOVERY_ITEMS */
    { 4, { "STANDARD", "IMMER", "ALLE BALKEN", "BEIDES" } },  /* NAME_DISPLAY */
};
#define PCM_PARTIAL "TEILWEISE"
static const PcmRow pcm_row[59] = {
    { MOD_NO_INTERLACE, 0, PCM_LIST_NONE, "KEIN ZEILENSPRUNG", "Zeichnet beide Halbbilder gleich: kein Zittern mehr." },
    { MOD_UNIT_PERCENT, 0, PCM_LIST_PERCENT, "EINHEITEN", "0% zeigt die normale Anzahl, 100% alle Einheiten im Blick. L2 und R2 {ndern den Wert um 10. Ab der n{chsten Schlacht." },
    { MOD_FOG_PERCENT, 0, PCM_LIST_PERCENT, "NEBEL", "0% zeigt die ganze Karte ohne Nebel. 100% stellt den normalen Nebel wieder her. L2 und R2 {ndern den Wert um 10." },
    { MOD_NO_MODEL_CULL, 0, PCM_LIST_NONE, "KEIN VERSCHWINDEN", "H{lt bereits sichtbare Einheiten im Bild, wenn die Grenze erreicht ist." },
    { MOD_NO_BLACK_BARS, 0, PCM_LIST_NONE, "KEINE SCHWARZEN BALKEN", "Zeigt in Ereignissen das ganze Bild." },
    { MOD_FOV, 0, PCM_LIST_NONE, "WEITERES SICHTFELD", "Die Kamera sieht einen weiteren Winkel." },
    { MOD_HIGH_CAMERA, 0, PCM_LIST_NONE, "H]HERE KAMERA", "Die Kamera blickt von weiter oben: man sieht besser, was vor einem liegt." },
    { MOD_INTRO_BLUR_FIX, 0, PCM_LIST_NONE, "INTRO OHNE UNSCH[RFE", "Entfernt den Unsch{rfe-Effekt des Schlachttitels." },
    { MOD_NO_HUD, 0, PCM_LIST_NONE, "KEINE ANZEIGEN", "Blendet Karte, Lebensleiste, K.O.-Z{hler und die |brigen Anzeigen aus." },
    { MOD_MINIMAP_OFFICERS, 0, PCM_LIST_NONE, "OFFIZIERE AUF DER KARTE", "Die Karte unterscheidet Offiziere und Unteroffiziere von den Truppen. Das HUD muss sichtbar sein." },
    { MOD_NAME_DISPLAY, 0, PCM_LIST_MODE + 3, "NAMEN UND LEBEN", "Immer zeigt Namen und Leben st{ndig an. Alle Balken zeigt die Lebensbalken beider Seiten. Beides kombiniert die Effekte." },
    { MOD_HEALTHBARS, 0, PCM_LIST_NONE, "ANDERE LEBENSLEISTEN", "Die Lebensleisten der Einheiten in einem anderen Stil." },
    { MOD_JUGGLE_HEIGHT, 1, PCM_LIST_MODE + 0, "WURFH]HE", "Standard beh{lt die urspr|nglichen H}hen. CPU wirft alle niedrig, Spieler wirft alle hoch." },
    { MOD_OFFICER_EVENTS, 1, PCM_LIST_MODE + 1, "OFFIZIERSSZENEN", "He Jin f|gt seine Begegnung bei den Gelben Turbanen hinzu. Aus |berspringt Begegnungen und Niederlagen der Offiziere." },
    { MOD_RECOVERY_ITEMS, 1, PCM_LIST_MODE + 2, "ITEMS BEIM AUFSTEHEN", "Angepasst verringert die Heilung der Offiziere. Keine verhindert Heilung und x2-Items beim Aufstehen." },
    { MOD_NO_TURNLOCK, 1, PCM_LIST_NONE, "FREIES DREHEN", "Man kann sich beim Angreifen drehen. Gilt f|r alle, auch f|r den Feind." },
    { MOD_NO_MUSOU_PAUSE, 1, PCM_LIST_NONE, "MUSOU OHNE PAUSE", "Keine Pause vor einem Musou-Angriff." },
    { MOD_L1_CAMERA, 1, PCM_LIST_NONE, "L1-KAMERA IM KAMPF", "Die L1-Taste zentriert die Kamera auch w{hrend des Angriffs." },
    { MOD_RIDE_ANYWHERE, 1, PCM_LIST_NONE, "REITEN ^BERALL", "Zu Pferd kommt man auch in die f|r Reiter gesperrten Gebiete." },
    { MOD_MOUNTED_PICKUP, 1, PCM_LIST_NONE, "AUFHEBEN ZU PFERD", "Gegenst{nde lassen sich vom Pferd aus aufheben." },
    { MOD_INF_TIME, 1, PCM_LIST_NONE, "UNBEGRENZTE ZEIT", "Die Schlacht endet nicht, wenn die Zeit abl{uft." },
    { MOD_NO_KO_STEAL, 1, PCM_LIST_NONE, "STURZ OHNE SCHADEN", "Von einem K}rper umgeworfene Einheiten nehmen keinen Schaden: kein K.O. geht verloren." },
    { MOD_SKIP_WITH_X, 1, PCM_LIST_NONE, "MIT X ^BERSPRINGEN", "Die X-Taste |berspringt Logos und Ereignisszenen." },
    { MOD_NO_IDLE_TIMER, 1, PCM_LIST_NONE, "MEN^ OHNE ZEITLIMIT", "Der Titelbildschirm startet Film, Demo und Vorspann nicht mehr von selbst." },
    { MOD_ITEMS_60S, 1, PCM_LIST_NONE, "GEGENST[NDE 60 SEKUNDEN", "Gegenst{nde bleiben dreimal so lange liegen, bevor sie verschwinden." },
    { MOD_CPU_HIT_SPARKS, 1, PCM_LIST_NONE, "TREFFEREFFEKTE F^R ALLE", "Treffer- und Blockeffekte erscheinen auch bei Computereinheiten." },
    { MOD_NO_ITEM_GLOW, 1, PCM_LIST_NONE, "KEIN LEUCHTEN", "Der K}rper leuchtet nicht, w{hrend ein x2-Gegenstand wirkt." },
    { MOD_ARMY_ADVANCE, 1, PCM_LIST_NONE, "VORMARSCH DER ARMEE", "Die Truppen r|cken gegen den Feind vor, statt an einem Ort zu warten." },
    { MOD_REVEAL_HIDDEN, 1, PCM_LIST_NONE, "VERBORGENE SICHTBAR", "Alle verborgenen Einheiten erscheinen schon zu Beginn der Schlacht." },
    { MOD_GATES_FOREVER, 1, PCM_LIST_NONE, "TORE OHNE ENDE", "Tore bringen gefallene Truppen immer wieder zur|ck, wer sie auch h{lt." },
    { MOD_AGGRESSIVE_AI, 2, PCM_LIST_NONE, "VORGABE AGGRESSIVE KI", "Gegner greifen h{ufiger an. Diese Vorgabe aktiviert die f|nf abgedunkelten Optionen." },
    { MOD_VERY_HARD, 2, PCM_LIST_NONE, "VORGABE SEHR SCHWER", "Auf Schwer verwenden. St{rkt Gegner und {ndert Stufung, Zielen, Kombos und einige KI-R{nge." },
    { MOD_HIGHER_AI, 2, PCM_LIST_NONE, "H]HERE KI-STUFE", "Der Computer k{mpft besser." },
    { MOD_SCALING_OVERRIDE, 2, PCM_LIST_NONE, "GLEICHE STUFUNG F^R ALLE", "Die Schwierigkeit steigt wie bei Zhao Yun, wen man auch spielt." },
    { MOD_BETTER_ARCHERS, 2, PCM_LIST_NONE, "GENAUERE BOGENSCH^TZEN", "Bogensch|tzen zielen genauer und weniger zuf{llig." },
    { MOD_FULL_STRINGS, 2, PCM_LIST_NONE, "KI MIT GANZEN KOMBOS", "Vor allem Truppen nutzen ihre ganzen Angriffsfolgen." },
    { MOD_ANTI_AIR_FIX, 2, PCM_LIST_NONE, "LUFT-JONGLIER-KORREKTUR", "Der Computer jongliert einen nicht mehr in der Luft, ohne getroffen zu haben." },
    { MOD_FULL_MUSOU, 2, PCM_LIST_NONE, "KI MIT VOLLEM MUSOU", "Der Computer setzt immer lange Musou-Angriffe ein, gegen jeden." },
    { MOD_SCALING_CLEARED, 2, PCM_LIST_NONE, "STUFUNG WIE NACH MUSOU", "Immer die h{rtere Stufung einer Figur, die den Musou-Modus beendet hat." },
    { MOD_GUARDS_STAY, 2, PCM_LIST_NONE, "WACHEN BLEIBEN", "Wachen k{mpfen weiter, wenn ihr Anf|hrer f{llt." },
    { MOD_NO_GUARD_BREAK, 2, PCM_LIST_NONE, "KEIN BLOCKBRUCH", "Niemandes Block kann gebrochen werden." },
    { MOD_AI_ATTACKS, 2, PCM_LIST_NONE, "KI GREIFT AN STATT ZU GEHEN", "Der Computer greift an, wo er sonst um einen herumginge." },
    { MOD_OFFICER_KOS, 2, PCM_LIST_NONE, "OFFIZIERE MIT MEHR K.O.", "Offiziere besiegen fern von dir mehr Truppen: die Moral {ndert sich schneller." },
    { MOD_OFFICERS_STAY, 2, PCM_LIST_NONE, "OFFIZIERE BLEIBEN", "Unteroffiziere k{mpfen weiter, wenn der Anf|hrer ihrer Truppe besiegt ist." },
    { MOD_ALL_RESURRECT, 2, PCM_LIST_NONE, "ALLE KEHREN ZUR^CK", "Auch Unteroffiziere und Truppen, die sonst nicht wiederkommen, kehren aus den Toren zur|ck." },
    { MOD_AI_WALK, 3, PCM_LIST_NONE, "KI-GANG MIT L2", "L2 beim Bewegen halten, um wie der Computer zu gehen. Name/Leben liegt dann auf R3." },
    { MOD_CPU_GUARDS, 3, PCM_LIST_NONE, "CPU-WACHEN", "Nutzt die Wachen des Computers statt der eigenen. Der Offizier muss in der Schlacht sein." },
    { MOD_GUARD_FORMATION, 3, PCM_LIST_NONE, "FORMATION DER LEIBWACHE", "Deine Wachen gehen in Formation wie die eines Computeroffiziers." },
    { MOD_WALK_GATES, 3, PCM_LIST_NONE, "DURCH TORE GEHEN", "Man geht durch die Toreing{nge wie der Computer." },
    { MOD_CPU_FEATURES, 3, PCM_LIST_NONE, "ETWAS CPU-VERHALTEN", "Items nach dem Aufstehen und Computer-Zielwahl f|r den Spieler. Mit seltsamen Folgen." },
    { MOD_PLAYER_KNOCKDOWN, 3, PCM_LIST_NONE, "SPIELER KANN ST^RZEN", "Fliegende K}rper werfen dich um wie Computereinheiten." },
    { MOD_CPU_KILL_MSG, 3, PCM_LIST_NONE, "CPU-SIEGMELDUNG", "Der Sieg |ber einen Offizier zeigt die Meldung des Computers." },
    { MOD_CPU_MESSAGES, 3, PCM_LIST_NONE, "NUR-CPU-MELDUNGEN", "Zeigt auch f|r dich die steigende Moral und \"hat den Kampf begonnen\"." },
    { MOD_CPU_STATS, 3, PCM_LIST_NONE, "CPU-WERTE", "Man k{mpft mit den Werten des Computeroffiziers. Nur Figuren, die in der Schlacht sind." },
    { MOD_WEATHER, 4, PCM_LIST_WEATHER, "WETTER", "Das Wetter jeder Schlacht." },
    { MOD_PLAY_AS, 4, PCM_LIST_NPC, "SPIELEN ALS", "Eine nicht w{hlbare Figur spielen. Hier w{hlen, dann im Spiel eine beliebige Figur." },
    { MOD_GUARD_MODEL, 4, PCM_LIST_GUARD_MODEL, "MODELL DER LEIBWACHE", "Das Aussehen der Leibwache. Nur h}chster Rang; das Modell muss in der Schlacht sein." },
    { MOD_BODYGUARD_WEAPON, 4, PCM_LIST_GUARD_MOTION, "WAFFE DER LEIBWACHE", "Nur f|r den h}chsten Rang. Wie Spieler |bernimmt deine Bewegungen. Die gew{hlte Waffe muss in der Schlacht sein." },
    { MOD_GUARD_COLOR_FIX, 4, PCM_LIST_NONE, "FARBKORREKTUR LEIBWACHE", "Eingeschaltet lassen, wenn die Leibwache das Modell einer spielbaren Figur hat." },
};
#define PCM_TITLE_HELP "Grafik, Spielablauf und Schwierigkeit anpassen."
#define PCM_CATEGORY_HELP "Eine Kategorie mit der Richtungstaste w{hlen."
#define PCM_COUNT_HELP "Bei 100% sind alle Einheiten sichtbar. F|r diese Option den Wert verringern."
#define PCM_HUD_HELP "Ohne HUD ist die Karte ausgeblendet. Zum [ndern der Markierungen das HUD einblenden."
#define PCM_AI_HELP "Die aggressive KI aktiviert diese Option. Vorgabe ausschalten, um die eigene Wahl wiederherzustellen."
#define PCM_HARD_HELP "Sehr schwer aktiviert diese Option. Vorgabe ausschalten, um die eigene Wahl wiederherzustellen."
#define PCM_BOTH_HELP "Beide Vorgaben aktivieren diese Option. Beide ausschalten, um die eigene Wahl wiederherzustellen."
#define PCM_PARTIAL_HELP "Sehr schwer hebt einige KI-R{nge an. Einschalten, um beide [nderungen zu aktivieren."
#define PCM_TITLE "MODIFIKATIONEN"
static const PcmChoice pcm_weather[6] = { { "KLAR", 0, -1 }, { "SCHNEE", 1, -1 }, { "REGEN", 2, -1 }, { "GEWITTER", 3, -1 }, { "NEBEL", 4, -1 }, { "NEBEL 2", 5, -1 } };
static const PcmChoice pcm_guard_model[39] = { { 0, 0, 0 }, { 0, 1, 1 }, { 0, 2, 2 }, { 0, 3, 3 }, { 0, 4, 4 }, { 0, 5, 5 }, { 0, 6, 6 }, { 0, 7, 7 }, { 0, 8, 8 }, { 0, 9, 9 }, { 0, 10, 10 }, { 0, 11, 11 }, { 0, 12, 12 }, { 0, 13, 13 }, { 0, 14, 14 }, { 0, 15, 15 }, { 0, 16, 16 }, { 0, 17, 17 }, { 0, 18, 18 }, { 0, 19, 19 }, { 0, 20, 20 }, { 0, 21, 21 }, { 0, 22, 22 }, { 0, 23, 23 }, { 0, 24, 24 }, { 0, 25, 25 }, { 0, 26, 26 }, { 0, 27, 27 }, { "SOLDAT", 28, -1 }, { "MAJOR", 29, -1 }, { "DAME", 30, -1 }, { "FELDWEBEL", 31, -1 }, { "BOGENSCH^TZE", 32, -1 }, { "ERSTER BOGEN", 33, -1 }, { "REITER", 34, -1 }, { "HAUPTMANN", 35, -1 }, { "GENERAL MIT UMHANG", 36, -1 }, { "GENERAL IN R^STUNG", 37, -1 }, { "STRATEGE", 38, -1 } };
static const PcmChoice pcm_guard_motion[25] = { { "WIE SPIELER", 24, -1 }, { 0, 0, 0 }, { 0, 1, 1 }, { 0, 2, 2 }, { 0, 3, 3 }, { 0, 4, 4 }, { 0, 5, 5 }, { 0, 6, 6 }, { 0, 7, 7 }, { 0, 8, 8 }, { 0, 9, 9 }, { 0, 10, 10 }, { 0, 11, 11 }, { 0, 12, 12 }, { 0, 13, 13 }, { "BOGEN", 14, -1 }, { "ARMBRUST", 15, -1 }, { "SOLDATENSCHWERT", 16, -1 }, { "SCHWERT", 17, -1 }, { "HERRSCHERSCHWERT", 18, -1 }, { "DAME", 19, -1 }, { "SOLDATENSPEER", 20, -1 }, { "SPEER", 21, -1 }, { "SOLDATENHELLEBARDE", 22, -1 }, { "HELLEBARDE", 23, -1 } };
#elif DW2_REGION == DW2_REGION_JP
#define PCM_CATEGORY "CATEGORY"
static const char *const pcm_category[5] = { "VISUALS", "GAMEPLAY", "DIFFICULTY", "CPU FEATURES", "EXTRAS" };
static const PcmMode pcm_modes[] = {
    { 3, { "VANILLA", "CPU", "PLAYER" } },  /* JUGGLE_HEIGHT */
    { 3, { "VANILLA", "HE JIN", "OFF" } },  /* OFFICER_EVENTS */
    { 3, { "VANILLA", "REBALANCED", "NONE" } },  /* RECOVERY_ITEMS */
    { 4, { "VANILLA", "ALWAYS ON", "ALLIED BARS", "BOTH" } },  /* NAME_DISPLAY */
};
#define PCM_PARTIAL "PARTIAL"
static const PcmRow pcm_row[59] = {
    { MOD_NO_INTERLACE, 0, PCM_LIST_NONE, "NO INTERLACING", "\203\103\203\223\203\136\201\133\203\214\201\133\203\130\226\263\214\370\201\100\223\361\202\302\202\314\203\164\203\102\201\133\203\213\203\150\202\360\223\257\202\266\210\312\222\165\202\311\202\246\202\252\202\253\201\101\211\346\226\312\202\314\227\150\202\352\202\360\202\310\202\255\202\265\202\334\202\267\201\102" },
    { MOD_UNIT_PERCENT, 0, PCM_LIST_PERCENT, "UNIT COUNT", "\225\134\216\246\220\154\220\224\201\100\202\117\202\305\222\312\217\355\202\314\220\154\220\224\201\101\202\120\202\117\202\117\202\305\214\251\202\246\202\351\225\272\216\155\202\360\202\267\202\327\202\304\225\134\216\246\202\265\202\334\202\267\201\102\202\153\202\121\202\306\202\161\202\121\202\305\202\120\202\117\202\270\202\302\225\317\215\130\201\102\216\237\202\314\220\355\223\254\202\251\202\347\227\114\214\370\202\305\202\267\201\102" },
    { MOD_FOG_PERCENT, 0, PCM_LIST_PERCENT, "FOG", "\202\253\202\350\201\100\202\117\202\305\202\253\202\350\202\360\202\310\202\255\202\265\201\101\220\355\217\352\221\123\221\314\202\360\225\134\216\246\202\265\202\334\202\267\201\102\202\120\202\117\202\117\202\305\222\312\217\355\202\314\202\253\202\350\202\311\226\337\202\350\202\334\202\267\201\102\202\153\202\121\202\306\202\161\202\121\202\305\202\120\202\117\202\270\202\302\225\317\215\130\201\102" },
    { MOD_NO_MODEL_CULL, 0, PCM_LIST_NONE, "NO MODEL DISAPPEARING", "\225\272\216\155\202\252\217\301\202\246\202\351\202\314\202\360\226\150\202\256\201\100\220\355\223\254\222\206\202\311\211\223\202\255\202\314\225\272\216\155\202\252\213\175\202\311\217\301\202\246\202\351\202\314\202\360\226\150\202\254\202\334\202\267\201\102" },
    { MOD_NO_BLACK_BARS, 0, PCM_LIST_NONE, "NO BLACK BARS IN EVENTS", "\203\103\203\170\203\223\203\147\202\314\217\343\211\272\202\314\202\250\202\321\202\310\202\265\201\100\203\103\203\170\203\223\203\147\222\206\201\101\211\346\226\312\202\314\217\343\211\272\202\360\202\251\202\255\202\263\202\270\202\311\221\123\221\314\202\360\225\134\216\246\202\265\202\334\202\267\201\102" },
    { MOD_FOV, 0, PCM_LIST_NONE, "WIDER FIELD OF VIEW", "\216\213\226\354\202\360\215\114\202\260\202\351\201\100\203\112\203\201\203\211\202\314\216\213\226\354\202\252\215\114\202\255\202\310\202\350\202\334\202\267\201\102" },
    { MOD_HIGH_CAMERA, 0, PCM_LIST_NONE, "HIGHER CAMERA ANGLE", "\203\112\203\201\203\211\202\360\215\202\202\255\202\267\202\351\201\100\203\112\203\201\203\211\202\252\215\202\202\242\210\312\222\165\202\251\202\347\214\251\211\272\202\353\202\265\201\101\221\117\225\373\202\252\214\251\202\342\202\267\202\255\202\310\202\350\202\334\202\267\201\102" },
    { MOD_INTRO_BLUR_FIX, 0, PCM_LIST_NONE, "NO STAGE INTRO BLUR", "\203\130\203\145\201\133\203\127\212\112\216\156\202\314\202\332\202\251\202\265\226\263\214\370\201\100\220\355\223\254\221\117\202\314\203\130\203\145\201\133\203\127\226\274\211\346\226\312\202\314\202\332\202\251\202\265\214\370\211\312\202\360\202\310\202\255\202\265\202\334\202\267\201\102" },
    { MOD_NO_HUD, 0, PCM_LIST_NONE, "NO HUD", "\211\346\226\312\225\134\216\246\202\360\217\301\202\267\201\100\203\175\203\142\203\166\201\101\221\314\227\315\203\121\201\133\203\127\201\101\214\202\224\152\220\224\202\310\202\307\202\314\220\355\223\254\222\206\202\314\225\134\216\246\202\360\217\301\202\265\202\334\202\267\201\102" },
    { MOD_MINIMAP_OFFICERS, 0, PCM_LIST_NONE, "OFFICERS ON THE MAP", "\203\175\203\142\203\166\202\311\225\220\217\253\202\360\225\134\216\246\201\100\203\175\203\142\203\166\217\343\202\305\225\220\217\253\202\342\225\224\217\253\202\360\225\272\216\155\202\306\214\251\225\252\202\257\202\347\202\352\202\334\202\267\201\102" },
    { MOD_NAME_DISPLAY, 0, PCM_LIST_MODE + 3, "NAMES AND LIFE", "\226\274\221\117\202\306\221\314\227\315\202\314\225\134\216\246\201\100\217\355\202\311\225\134\216\246\201\101\226\241\225\373\202\314\221\314\227\315\202\340\225\134\216\246\201\101\227\274\225\373\202\314\214\370\211\312\202\251\202\347\221\111\202\321\202\334\202\267\201\102" },
    { MOD_HEALTHBARS, 0, PCM_LIST_NONE, "ALTERNATE HEALTH BARS", "\221\314\227\315\203\157\201\133\202\314\214\251\202\275\226\332\225\317\215\130\201\100\223\252\217\343\202\314\221\314\227\315\203\157\201\133\202\360\225\312\202\314\214\251\202\275\226\332\202\305\225\134\216\246\202\265\202\334\202\267\201\102" },
    { MOD_JUGGLE_HEIGHT, 1, PCM_LIST_MODE + 0, "JUGGLE HEIGHT", "\225\202\202\251\202\271\202\351\215\202\202\263\201\100\222\312\217\355\201\101\202\335\202\361\202\310\202\142\202\157\202\164\202\314\202\346\202\244\202\311\222\341\202\255\201\101\202\335\202\361\202\310\203\166\203\214\203\103\203\204\201\133\202\314\202\346\202\244\202\311\215\202\202\255\201\101\202\251\202\347\221\111\202\321\202\334\202\267\201\102" },
    { MOD_OFFICER_EVENTS, 1, PCM_LIST_MODE + 1, "OFFICER EVENTS", "\225\220\217\253\202\314\203\103\203\170\203\223\203\147\201\100\211\275\220\151\202\305\211\251\213\320\202\314\227\220\202\314\217\157\211\357\202\242\202\360\222\307\211\301\201\102\202\156\202\145\202\145\202\305\225\220\217\253\202\314\217\157\211\357\202\242\202\306\214\202\224\152\202\314\203\103\203\170\203\223\203\147\202\360\217\301\202\265\202\334\202\267\201\102" },
    { MOD_RECOVERY_ITEMS, 1, PCM_LIST_MODE + 2, "RECOVERY ITEMS", "\213\116\202\253\217\343\202\252\202\350\202\314\203\101\203\103\203\145\203\200\201\100\225\220\217\253\202\314\211\361\225\234\202\360\202\326\202\347\202\267\202\251\201\101\213\116\202\253\217\343\202\252\202\301\202\275\216\236\202\311\221\314\227\315\202\306\223\361\224\173\202\314\203\101\203\103\203\145\203\200\202\360\216\147\202\355\202\310\202\255\202\265\202\334\202\267\201\102" },
    { MOD_NO_TURNLOCK, 1, PCM_LIST_NONE, "NO TURN LOCK", "\215\125\214\202\222\206\202\340\214\374\202\253\202\360\225\317\202\246\202\351\201\100\215\125\214\202\202\265\202\310\202\252\202\347\214\374\202\253\202\360\225\317\202\246\202\347\202\352\202\334\202\267\201\102\223\107\202\360\202\323\202\255\202\336\202\335\202\361\202\310\202\311\214\370\202\253\202\334\202\267\201\102" },
    { MOD_NO_MUSOU_PAUSE, 1, PCM_LIST_NONE, "NO MUSOU PAUSE", "\226\263\221\157\227\220\225\221\202\314\212\324\202\360\202\310\202\255\202\267\201\100\226\263\221\157\227\220\225\221\202\314\221\117\202\314\210\352\217\165\202\314\222\342\216\176\202\360\202\310\202\255\202\265\202\334\202\267\201\102" },
    { MOD_L1_CAMERA, 1, PCM_LIST_NONE, "L1 CAMERA WHILE FIGHTING", "\215\125\214\202\222\206\202\340\202\153\202\120\202\305\203\112\203\201\203\211\201\100\215\125\214\202\222\206\202\305\202\340\202\153\202\120\203\173\203\136\203\223\202\305\203\112\203\201\203\211\202\360\220\263\226\312\202\311\226\337\202\271\202\334\202\267\201\102" },
    { MOD_RIDE_ANYWHERE, 1, PCM_LIST_NONE, "RIDE ANYWHERE", "\224\156\202\305\202\307\202\261\202\305\202\340\220\151\202\337\202\351\201\100\224\156\202\311\217\346\202\301\202\275\202\334\202\334\202\305\202\315\223\374\202\352\202\310\202\242\217\352\217\212\202\311\202\340\223\374\202\352\202\334\202\267\201\102" },
    { MOD_MOUNTED_PICKUP, 1, PCM_LIST_NONE, "PICK UP ITEMS MOUNTED", "\224\156\217\343\202\305\203\101\203\103\203\145\203\200\202\360\216\346\202\351\201\100\224\156\202\311\217\346\202\301\202\275\202\334\202\334\203\101\203\103\203\145\203\200\202\360\216\346\202\352\202\334\202\267\201\102" },
    { MOD_INF_TIME, 1, PCM_LIST_NONE, "INFINITE TIME LIMIT", "\216\236\212\324\220\247\214\300\202\310\202\265\201\100\220\247\214\300\216\236\212\324\202\252\211\337\202\254\202\304\202\340\220\355\223\254\202\252\217\111\202\355\202\350\202\334\202\271\202\361\201\102" },
    { MOD_NO_KO_STEAL, 1, PCM_LIST_NONE, "NO KNOCKDOWN DAMAGE", "\212\252\202\253\202\261\202\335\202\305\221\314\227\315\202\252\214\270\202\347\202\310\202\242\201\100\224\362\202\316\202\263\202\352\202\275\225\272\216\155\202\311\223\226\202\275\202\301\202\304\223\174\202\352\202\304\202\340\221\314\227\315\202\252\214\270\202\347\202\270\201\101\214\202\224\152\220\224\202\360\216\270\202\242\202\334\202\271\202\361\201\102" },
    { MOD_SKIP_WITH_X, 1, PCM_LIST_NONE, "SKIP WITH X", "\201\176\203\173\203\136\203\223\202\305\203\130\203\114\203\142\203\166\201\100\201\176\203\173\203\136\203\223\202\305\203\201\201\133\203\112\201\133\225\134\216\246\202\342\203\103\203\170\203\223\203\147\202\360\224\362\202\316\202\271\202\334\202\267\201\102" },
    { MOD_NO_IDLE_TIMER, 1, PCM_LIST_NONE, "NO IDLE MENU TIMER", "\203\136\203\103\203\147\203\213\202\314\216\251\223\256\215\304\220\266\202\310\202\265\201\100\203\136\203\103\203\147\203\213\211\346\226\312\202\305\225\372\222\165\202\265\202\304\202\340\203\200\201\133\203\162\201\133\202\342\203\146\203\202\202\252\216\156\202\334\202\350\202\334\202\271\202\361\201\102" },
    { MOD_ITEMS_60S, 1, PCM_LIST_NONE, "ITEMS LAST 60 SECONDS", "\203\101\203\103\203\145\203\200\202\252\202\125\202\117\202\321\202\345\202\244\216\143\202\351\201\100\227\216\202\277\202\275\203\101\203\103\203\145\203\200\202\252\217\301\202\246\202\351\202\334\202\305\202\314\216\236\212\324\202\252\216\117\224\173\202\311\202\310\202\350\202\334\202\267\201\102" },
    { MOD_CPU_HIT_SPARKS, 1, PCM_LIST_NONE, "HIT SPARKS FOR EVERYONE", "\202\142\202\157\202\164\202\311\202\340\226\275\222\206\214\370\211\312\201\100\215\125\214\202\202\342\226\150\214\344\202\314\214\370\211\312\202\360\202\142\202\157\202\164\202\314\225\272\216\155\202\311\202\340\225\134\216\246\202\265\202\334\202\267\201\102" },
    { MOD_NO_ITEM_GLOW, 1, PCM_LIST_NONE, "NO ITEM GLOW", "\203\101\203\103\203\145\203\200\202\314\214\365\202\310\202\265\201\100\223\361\224\173\203\101\203\103\203\145\203\200\202\314\214\370\211\312\222\206\201\101\221\314\202\252\214\365\202\350\202\334\202\271\202\361\201\102" },
    { MOD_ARMY_ADVANCE, 1, PCM_LIST_NONE, "ARMY ADVANCE", "\214\122\202\252\220\151\214\122\202\267\202\351\201\100\225\224\221\340\202\252\210\352\202\251\217\212\202\305\221\322\202\275\202\270\201\101\223\107\202\311\214\374\202\251\202\301\202\304\220\151\202\335\202\334\202\267\201\102" },
    { MOD_REVEAL_HIDDEN, 1, PCM_LIST_NONE, "REVEAL HIDDEN UNITS", "\225\232\225\272\202\360\215\305\217\211\202\251\202\347\217\157\202\267\201\100\202\251\202\255\202\352\202\304\202\242\202\351\225\224\221\340\202\252\220\355\223\254\202\314\215\305\217\211\202\251\202\347\221\123\202\304\214\273\202\352\202\334\202\267\201\102" },
    { MOD_GATES_FOREVER, 1, PCM_LIST_NONE, "GATES NEVER STOP", "\213\222\223\137\202\252\216\176\202\334\202\347\202\310\202\242\201\100\202\276\202\352\202\252\216\347\202\301\202\304\202\242\202\304\202\340\201\101\213\222\223\137\202\251\202\347\225\272\216\155\202\252\217\157\221\261\202\257\202\334\202\267\201\102" },
    { MOD_AGGRESSIVE_AI, 2, PCM_LIST_NONE, "AGGRESSIVE AI PRESET", "\215\125\214\202\223\111\202\310\202\140\202\150\201\100\223\107\202\314\215\125\214\202\202\252\221\275\202\255\202\310\202\350\202\334\202\267\201\102\211\272\202\314\214\334\202\302\202\314\220\335\222\350\202\252\227\114\214\370\202\311\202\310\202\350\202\334\202\267\201\102" },
    { MOD_VERY_HARD, 2, PCM_LIST_NONE, "VERY HARD PRESET", "\202\306\202\304\202\340\223\357\202\265\202\242\201\100\223\357\210\325\223\170\202\360\201\165\223\357\202\265\202\242\201\166\202\311\202\265\202\304\216\147\202\242\202\334\202\267\201\102\223\107\202\252\213\255\202\255\202\310\202\350\201\101\210\352\225\224\202\314\202\140\202\150\202\342\230\101\221\261\215\125\214\202\202\252\225\317\202\355\202\350\202\334\202\267\201\102" },
    { MOD_HIGHER_AI, 2, PCM_LIST_NONE, "HIGHER AI LEVEL", "\202\140\202\150\203\214\203\170\203\213\217\343\217\270\201\100\202\142\202\157\202\164\202\314\220\355\202\242\225\373\202\252\213\255\202\255\202\310\202\350\202\334\202\267\201\102" },
    { MOD_SCALING_OVERRIDE, 2, PCM_LIST_NONE, "SAME SCALING FOR EVERYONE", "\202\335\202\361\202\310\223\257\202\266\223\357\210\325\223\170\225\317\211\273\201\100\202\276\202\352\202\360\216\147\202\301\202\304\202\340\201\101\346\342\211\137\202\306\223\257\202\266\202\346\202\244\202\311\223\357\210\325\223\170\202\252\225\317\202\355\202\350\202\334\202\267\201\102" },
    { MOD_BETTER_ARCHERS, 2, PCM_LIST_NONE, "BETTER AIMING ARCHERS", "\213\174\225\272\202\314\221\137\202\242\202\252\220\263\212\155\201\100\213\174\225\272\202\252\202\346\202\350\220\263\212\155\202\311\221\137\202\242\202\334\202\267\201\102" },
    { MOD_FULL_STRINGS, 2, PCM_LIST_NONE, "AI FULL ATTACK STRINGS", "\202\140\202\150\202\252\230\101\221\261\215\125\214\202\202\360\217\157\202\265\220\330\202\351\201\100\202\306\202\255\202\311\225\272\216\155\202\252\230\101\221\261\215\125\214\202\202\360\215\305\214\343\202\334\202\305\217\157\202\265\202\334\202\267\201\102" },
    { MOD_ANTI_AIR_FIX, 2, PCM_LIST_NONE, "AIR JUGGLE BUG FIX", "\213\363\222\206\203\122\203\223\203\173\202\314\203\157\203\117\217\103\220\263\201\100\202\142\202\157\202\164\202\252\215\125\214\202\202\360\223\226\202\304\202\270\202\311\213\363\222\206\202\305\225\202\202\251\202\271\221\261\202\257\202\351\202\261\202\306\202\252\202\310\202\255\202\310\202\350\202\334\202\267\201\102" },
    { MOD_FULL_MUSOU, 2, PCM_LIST_NONE, "AI FULL MUSOU ATTACKS", "\202\140\202\150\202\252\222\267\202\242\226\263\221\157\227\220\225\221\201\100\202\142\202\157\202\164\202\252\202\276\202\352\202\311\221\316\202\265\202\304\202\340\222\267\202\242\226\263\221\157\227\220\225\221\202\360\216\147\202\242\202\334\202\267\201\102" },
    { MOD_SCALING_CLEARED, 2, PCM_LIST_NONE, "SCALING AS IF MUSOU CLEARED", "\226\263\221\157\203\116\203\212\203\101\214\343\202\314\223\357\210\325\223\170\201\100\226\263\221\157\203\202\201\133\203\150\202\360\203\116\203\212\203\101\202\265\202\275\225\220\217\253\202\314\215\202\202\242\223\357\210\325\223\170\202\311\217\355\202\311\202\310\202\350\202\334\202\267\201\102" },
    { MOD_GUARDS_STAY, 2, PCM_LIST_NONE, "GUARDS DO NOT RETREAT", "\214\354\211\161\202\252\221\336\213\160\202\265\202\310\202\242\201\100\221\340\222\267\202\252\223\174\202\352\202\304\202\340\214\354\211\161\202\252\220\355\202\242\221\261\202\257\202\334\202\267\201\102" },
    { MOD_NO_GUARD_BREAK, 2, PCM_LIST_NONE, "NO GUARD BREAKING", "\226\150\214\344\202\252\202\255\202\270\202\352\202\310\202\242\201\100\202\276\202\352\202\314\226\150\214\344\202\340\202\255\202\270\202\271\202\310\202\255\202\310\202\350\202\334\202\267\201\102" },
    { MOD_AI_ATTACKS, 2, PCM_LIST_NONE, "AI ATTACKS INSTEAD OF WALKING", "\202\140\202\150\202\252\202\240\202\351\202\251\202\270\215\125\214\202\201\100\202\142\202\157\202\164\202\252\202\261\202\277\202\347\202\314\216\374\202\350\202\360\202\240\202\351\202\255\217\212\202\305\215\125\214\202\202\265\202\334\202\267\201\102" },
    { MOD_OFFICER_KOS, 2, PCM_LIST_NONE, "OFFICERS GET MORE K.O.S", "\225\220\217\253\202\314\214\202\224\152\220\224\221\235\211\301\201\100\225\220\217\253\202\252\227\243\202\352\202\275\217\212\202\305\225\272\216\155\202\360\221\275\202\255\223\174\202\265\201\101\216\155\213\103\202\252\221\254\202\255\223\256\202\253\202\334\202\267\201\102" },
    { MOD_OFFICERS_STAY, 2, PCM_LIST_NONE, "OFFICERS DO NOT RETREAT", "\225\224\217\253\202\252\221\336\213\160\202\265\202\310\202\242\201\100\214\122\202\314\221\345\217\253\202\252\223\174\202\352\202\304\202\340\225\224\217\253\202\252\220\355\202\242\221\261\202\257\202\334\202\267\201\102" },
    { MOD_ALL_RESURRECT, 2, PCM_LIST_NONE, "EVERYONE RETURNS FROM GATES", "\202\335\202\361\202\310\213\222\223\137\202\251\202\347\226\337\202\351\201\100\226\337\202\347\202\310\202\242\202\315\202\270\202\314\225\224\217\253\202\342\225\272\216\155\202\340\213\222\223\137\202\251\202\347\226\337\202\301\202\304\202\253\202\334\202\267\201\102" },
    { MOD_AI_WALK, 3, PCM_LIST_NONE, "AI WALK WITH L2", "\202\153\202\121\202\305\202\140\202\150\202\240\202\351\202\253\201\100\210\332\223\256\222\206\202\311\202\153\202\121\202\360\211\237\202\267\202\306\202\142\202\157\202\164\202\314\202\346\202\244\202\311\202\240\202\351\202\253\202\334\202\267\201\102\226\274\221\117\201\105\221\314\227\315\225\134\216\246\202\315\202\161\202\122\202\311\210\332\202\350\202\334\202\267\201\102" },
    { MOD_CPU_GUARDS, 3, PCM_LIST_NONE, "CPU GUARDS", "\202\142\202\157\202\164\202\314\214\354\211\161\201\100\216\251\225\252\202\314\214\354\211\161\225\272\202\314\221\343\202\355\202\350\202\311\202\142\202\157\202\164\202\314\214\354\211\161\202\360\216\147\202\242\202\334\202\267\201\102\202\273\202\314\225\220\217\253\202\252\220\355\217\352\202\311\202\242\202\351\216\236\202\314\202\335\201\102" },
    { MOD_GUARD_FORMATION, 3, PCM_LIST_NONE, "BODYGUARD FORMATION", "\214\354\211\161\225\272\202\314\220\167\214\140\201\100\214\354\211\161\225\272\202\252\202\142\202\157\202\164\225\220\217\253\202\314\214\354\211\161\202\314\202\346\202\244\202\311\220\167\214\140\202\360\202\255\202\335\202\334\202\267\201\102" },
    { MOD_WALK_GATES, 3, PCM_LIST_NONE, "WALK THROUGH GATES", "\213\222\223\137\202\360\222\312\202\350\224\262\202\257\202\351\201\100\202\142\202\157\202\164\202\314\202\346\202\244\202\311\213\222\223\137\202\314\217\157\223\374\214\373\202\360\222\312\202\350\224\262\202\257\202\347\202\352\202\334\202\267\201\102" },
    { MOD_CPU_FEATURES, 3, PCM_LIST_NONE, "SOME CPU BEHAVIOUR", "\202\142\202\157\202\164\202\314\223\256\215\354\202\360\210\352\225\224\216\147\202\244\201\100\213\116\202\253\217\343\202\252\202\350\202\314\203\101\203\103\203\145\203\200\202\342\202\142\202\157\202\164\202\314\221\137\202\242\225\373\202\252\203\166\203\214\203\103\203\204\201\133\202\311\225\164\202\253\202\334\202\267\201\102\223\256\202\253\202\252\225\317\202\311\202\310\202\350\202\334\202\267\201\102" },
    { MOD_PLAYER_KNOCKDOWN, 3, PCM_LIST_NONE, "PLAYER CAN BE KNOCKED DOWN", "\203\166\203\214\203\103\203\204\201\133\202\340\212\252\202\253\202\261\202\334\202\352\202\351\201\100\224\362\202\316\202\263\202\352\202\275\225\272\216\155\202\311\223\226\202\275\202\351\202\306\201\101\202\142\202\157\202\164\202\306\223\257\202\266\202\346\202\244\202\311\223\174\202\352\202\334\202\267\201\102" },
    { MOD_CPU_KILL_MSG, 3, PCM_LIST_NONE, "CPU DEFEAT MESSAGE", "\202\142\202\157\202\164\202\314\214\202\224\152\203\201\203\142\203\132\201\133\203\127\201\100\225\220\217\253\202\360\223\174\202\265\202\275\216\236\201\101\202\142\202\157\202\164\202\252\223\174\202\265\202\275\216\236\202\314\203\201\203\142\203\132\201\133\203\127\202\360\217\157\202\265\202\334\202\267\201\102" },
    { MOD_CPU_MESSAGES, 3, PCM_LIST_NONE, "CPU ONLY MESSAGES", "\202\142\202\157\202\164\220\352\227\160\203\201\203\142\203\132\201\133\203\127\201\100\216\251\214\122\202\314\216\155\213\103\217\343\217\270\202\342\201\165\214\360\220\355\212\112\216\156\201\166\202\314\203\201\203\142\203\132\201\133\203\127\202\360\216\251\225\252\202\311\202\340\217\157\202\265\202\334\202\267\201\102" },
    { MOD_CPU_STATS, 3, PCM_LIST_NONE, "CPU STATS", "\202\142\202\157\202\164\202\314\224\134\227\315\201\100\202\142\202\157\202\164\225\220\217\253\202\314\224\134\227\315\202\305\220\355\202\242\202\334\202\267\201\102\202\273\202\314\220\355\217\352\202\311\202\242\202\351\225\220\217\253\202\314\202\335\201\102" },
    { MOD_WEATHER, 4, PCM_LIST_WEATHER, "WEATHER", "\223\126\213\103\201\100\221\123\202\304\202\314\220\355\217\352\202\314\223\126\213\103\202\360\221\111\202\321\202\334\202\267\201\102" },
    { MOD_PLAY_AS, 4, PCM_LIST_NPC, "PLAY AS", "\216\147\227\160\225\220\217\253\201\100\221\111\202\327\202\310\202\242\225\220\217\253\202\305\227\126\202\321\202\334\202\267\201\102\202\261\202\261\202\305\221\111\202\321\201\101\203\121\201\133\203\200\202\305\202\315\202\276\202\352\202\251\202\360\221\111\202\361\202\305\202\255\202\276\202\263\202\242\201\102" },
    { MOD_GUARD_MODEL, 4, PCM_LIST_GUARD_MODEL, "BODYGUARD MODEL", "\214\354\211\161\225\272\202\314\203\202\203\146\203\213\201\100\214\354\211\161\225\272\202\314\214\251\202\275\226\332\202\305\202\267\201\102\215\305\215\202\203\211\203\223\203\116\202\314\202\335\201\102\203\202\203\146\203\213\202\252\220\355\217\352\202\311\202\242\202\351\202\261\202\306\201\102" },
    { MOD_BODYGUARD_WEAPON, 4, PCM_LIST_GUARD_MOTION, "BODYGUARD WEAPON", "\214\354\211\161\225\272\202\314\225\220\212\355\201\100\215\305\215\202\203\211\203\223\203\116\202\314\202\335\201\102\216\251\225\252\202\306\223\257\202\266\223\256\202\253\202\251\201\101\220\355\217\352\202\311\202\240\202\351\225\220\212\355\202\360\221\111\202\327\202\334\202\267\201\102" },
    { MOD_GUARD_COLOR_FIX, 4, PCM_LIST_NONE, "BODYGUARD COLOR FIX", "\214\354\211\161\225\272\202\314\220\106\217\103\220\263\201\100\214\354\211\161\225\272\202\252\216\147\227\160\202\305\202\253\202\351\225\220\217\253\202\314\203\202\203\146\203\213\202\314\216\236\202\315\202\156\202\155\202\311\202\265\202\304\202\255\202\276\202\263\202\242\201\102" },
};
#define PCM_TITLE_HELP "\211\346\226\312\201\101\220\355\223\254\201\101\223\357\210\325\223\170\202\310\202\307\202\314\220\335\222\350\202\360\225\317\215\130\202\265\202\334\202\267\201\102"
#define PCM_CATEGORY_HELP "\225\373\214\374\203\114\201\133\202\305\225\252\227\336\202\360\221\111\202\361\202\305\202\255\202\276\202\263\202\242\201\102"
#define PCM_COUNT_HELP "\225\134\216\246\220\154\220\224\202\252\202\120\202\117\202\117\202\314\216\236\202\315\202\267\202\327\202\304\225\134\216\246\202\263\202\352\202\334\202\267\201\102\220\154\220\224\202\360\202\326\202\347\202\267\202\306\225\317\215\130\202\305\202\253\202\334\202\267\201\102"
#define PCM_HUD_HELP "\203\175\203\142\203\166\202\252\217\301\202\246\202\304\202\242\202\334\202\267\201\102\211\346\226\312\225\134\216\246\202\360\226\337\202\267\202\306\225\317\215\130\202\305\202\253\202\334\202\267\201\102"
#define PCM_AI_HELP "\215\125\214\202\223\111\202\310\202\140\202\150\202\305\227\114\214\370\202\305\202\267\201\102\215\125\214\202\223\111\202\310\202\140\202\150\202\360\202\156\202\145\202\145\202\311\202\267\202\351\202\306\214\263\202\314\220\335\222\350\202\311\226\337\202\350\202\334\202\267\201\102"
#define PCM_HARD_HELP "\202\306\202\304\202\340\223\357\202\265\202\242\202\305\227\114\214\370\202\305\202\267\201\102\202\306\202\304\202\340\223\357\202\265\202\242\202\360\202\156\202\145\202\145\202\311\202\267\202\351\202\306\214\263\202\314\220\335\222\350\202\311\226\337\202\350\202\334\202\267\201\102"
#define PCM_BOTH_HELP "\223\361\202\302\202\314\220\335\222\350\202\305\227\114\214\370\202\305\202\267\201\102\227\274\225\373\202\360\202\156\202\145\202\145\202\311\202\267\202\351\202\306\214\263\202\314\220\335\222\350\202\311\226\337\202\350\202\334\202\267\201\102"
#define PCM_PARTIAL_HELP "\202\306\202\304\202\340\223\357\202\265\202\242\202\305\210\352\225\224\202\314\202\140\202\150\202\252\213\255\202\255\202\310\202\350\202\334\202\267\201\102\202\156\202\155\202\305\227\274\225\373\202\314\225\317\215\130\202\252\227\114\214\370\202\305\202\267\201\102"
#define PCM_TITLE "MODIFICATIONS"
static const PcmChoice pcm_weather[6] = { { "CLEAR", 0, -1 }, { "SNOW", 1, -1 }, { "RAIN", 2, -1 }, { "THUNDERSTORM", 3, -1 }, { "FOG", 4, -1 }, { "FOG 2", 5, -1 } };
static const PcmChoice pcm_guard_model[39] = { { 0, 0, 0 }, { 0, 1, 1 }, { 0, 2, 2 }, { 0, 3, 3 }, { 0, 4, 4 }, { 0, 5, 5 }, { 0, 6, 6 }, { 0, 7, 7 }, { 0, 8, 8 }, { 0, 9, 9 }, { 0, 10, 10 }, { 0, 11, 11 }, { 0, 12, 12 }, { 0, 13, 13 }, { 0, 14, 14 }, { 0, 15, 15 }, { 0, 16, 16 }, { 0, 17, 17 }, { 0, 18, 18 }, { 0, 19, 19 }, { 0, 20, 20 }, { 0, 21, 21 }, { 0, 22, 22 }, { 0, 23, 23 }, { 0, 24, 24 }, { 0, 25, 25 }, { 0, 26, 26 }, { 0, 27, 27 }, { "PRIVATE", 28, -1 }, { "MAJOR", 29, -1 }, { "LADY", 30, -1 }, { "SERGEANT", 31, -1 }, { "BOWMAN", 32, -1 }, { "FIRST BOW", 33, -1 }, { "TROOPER", 34, -1 }, { "CAPTAIN", 35, -1 }, { "CAPED GENERAL", 36, -1 }, { "ARMORED GENERAL", 37, -1 }, { "STRATEGIST", 38, -1 } };
static const PcmChoice pcm_guard_motion[25] = { { "MATCH PLAYER", 24, -1 }, { 0, 0, 0 }, { 0, 1, 1 }, { 0, 2, 2 }, { 0, 3, 3 }, { 0, 4, 4 }, { 0, 5, 5 }, { 0, 6, 6 }, { 0, 7, 7 }, { 0, 8, 8 }, { 0, 9, 9 }, { 0, 10, 10 }, { 0, 11, 11 }, { 0, 12, 12 }, { 0, 13, 13 }, { "BOW", 14, -1 }, { "CROSSBOW", 15, -1 }, { "PEON SWORD", 16, -1 }, { "SWORD", 17, -1 }, { "RULER SWORD", 18, -1 }, { "LADY", 19, -1 }, { "PEON SPEAR", 20, -1 }, { "SPEAR", 21, -1 }, { "PEON HALBERD", 22, -1 }, { "HALBERD", 23, -1 } };
#else
#define PCM_CATEGORY "CATEGORY"
static const char *const pcm_category[5] = { "VISUALS", "GAMEPLAY", "DIFFICULTY", "CPU FEATURES", "EXTRAS" };
static const PcmMode pcm_modes[] = {
    { 3, { "VANILLA", "CPU", "PLAYER" } },  /* JUGGLE_HEIGHT */
    { 3, { "VANILLA", "HE JIN", "OFF" } },  /* OFFICER_EVENTS */
    { 3, { "VANILLA", "REBALANCED", "NONE" } },  /* RECOVERY_ITEMS */
    { 4, { "VANILLA", "ALWAYS ON", "ALLIED BARS", "BOTH" } },  /* NAME_DISPLAY */
};
#define PCM_PARTIAL "PARTIAL"
static const PcmRow pcm_row[59] = {
    { MOD_NO_INTERLACE, 0, PCM_LIST_NONE, "NO INTERLACING", "Draws both fields alike: no shaking between the two." },
    { MOD_UNIT_PERCENT, 0, PCM_LIST_PERCENT, "UNIT COUNT", "0% keeps the original count. 100% draws all units in view. L2 and R2 change it by 10. Applies next battle." },
    { MOD_FOG_PERCENT, 0, PCM_LIST_PERCENT, "FOG", "0% clears the fog and shows the whole map. 100% restores the original fog. L2 and R2 change it by 10." },
    { MOD_NO_MODEL_CULL, 0, PCM_LIST_NONE, "NO MODEL DISAPPEARING", "Keeps units already on screen when a crowd exceeds the Unit Count limit." },
    { MOD_NO_BLACK_BARS, 0, PCM_LIST_NONE, "NO BLACK BARS IN EVENTS", "Shows the full picture in cinematic events." },
    { MOD_FOV, 0, PCM_LIST_NONE, "WIDER FIELD OF VIEW", "The camera sees a wider angle." },
    { MOD_HIGH_CAMERA, 0, PCM_LIST_NONE, "HIGHER CAMERA ANGLE", "The camera looks from higher up: you see better what is in front of you." },
    { MOD_INTRO_BLUR_FIX, 0, PCM_LIST_NONE, "NO STAGE INTRO BLUR", "Removes the blur effect of the stage title before a battle." },
    { MOD_NO_HUD, 0, PCM_LIST_NONE, "NO HUD", "Hides the map, life bar, K.O. count and the rest of the battle display." },
    { MOD_MINIMAP_OFFICERS, 0, PCM_LIST_NONE, "OFFICERS ON THE MAP", "Distinguishes officers and sub-officers from troops on the map. Requires the HUD." },
    { MOD_NAME_DISPLAY, 0, PCM_LIST_MODE + 3, "NAMES AND LIFE", "Always On keeps names and life visible. Allied Bars shows health bars for both sides. Both combines them." },
    { MOD_HEALTHBARS, 0, PCM_LIST_NONE, "ALTERNATE HEALTH BARS", "Units' health bars drawn in another style." },
    { MOD_JUGGLE_HEIGHT, 1, PCM_LIST_MODE + 0, "JUGGLE HEIGHT", "Vanilla keeps the original heights. CPU launches everyone lower. Player launches everyone higher." },
    { MOD_OFFICER_EVENTS, 1, PCM_LIST_MODE + 1, "OFFICER EVENTS", "He Jin adds his meeting in the Yellow Turban Rebellion. Off skips officer meeting and defeat scenes." },
    { MOD_RECOVERY_ITEMS, 1, PCM_LIST_MODE + 2, "RECOVERY ITEMS", "Rebalanced reduces officer healing. None prevents health and x2 items after standing up." },
    { MOD_NO_TURNLOCK, 1, PCM_LIST_NONE, "NO TURN LOCK", "You can turn while attacking. Affects everyone, the enemy too." },
    { MOD_NO_MUSOU_PAUSE, 1, PCM_LIST_NONE, "NO MUSOU PAUSE", "No pause before a Musou attack." },
    { MOD_L1_CAMERA, 1, PCM_LIST_NONE, "L1 CAMERA WHILE FIGHTING", "The L1 button also centers the camera while you attack." },
    { MOD_RIDE_ANYWHERE, 1, PCM_LIST_NONE, "RIDE ANYWHERE", "On a horse you can enter the areas that are closed to riders." },
    { MOD_MOUNTED_PICKUP, 1, PCM_LIST_NONE, "PICK UP ITEMS MOUNTED", "Items can be picked up from horseback." },
    { MOD_INF_TIME, 1, PCM_LIST_NONE, "INFINITE TIME LIMIT", "The battle does not end when the time runs out." },
    { MOD_NO_KO_STEAL, 1, PCM_LIST_NONE, "NO KNOCKDOWN DAMAGE", "Units knocked over by a flying body take no damage, so no K.O. is lost to it." },
    { MOD_SKIP_WITH_X, 1, PCM_LIST_NONE, "SKIP WITH X", "The | button skips the logos and the event scenes." },
    { MOD_NO_IDLE_TIMER, 1, PCM_LIST_NONE, "NO IDLE MENU TIMER", "The title screen no longer starts the movie, the demo or the opening by itself." },
    { MOD_ITEMS_60S, 1, PCM_LIST_NONE, "ITEMS LAST 60 SECONDS", "Dropped items stay three times as long before they disappear." },
    { MOD_CPU_HIT_SPARKS, 1, PCM_LIST_NONE, "HIT SPARKS FOR EVERYONE", "The hit and block effects are also shown for computer units." },
    { MOD_NO_ITEM_GLOW, 1, PCM_LIST_NONE, "NO ITEM GLOW", "Your body does not glow while a x2 item is active." },
    { MOD_ARMY_ADVANCE, 1, PCM_LIST_NONE, "ARMY ADVANCE", "Forces advance to fight the enemy instead of waiting in one place." },
    { MOD_REVEAL_HIDDEN, 1, PCM_LIST_NONE, "REVEAL HIDDEN UNITS", "All hidden units appear at the start of the battle." },
    { MOD_GATES_FOREVER, 1, PCM_LIST_NONE, "GATES NEVER STOP", "Gates keep bringing back fallen troops, whoever governs them." },
    { MOD_AGGRESSIVE_AI, 2, PCM_LIST_NONE, "AGGRESSIVE AI PRESET", "Enemies attack more often. The five dimmed settings are on while this preset is active." },
    { MOD_VERY_HARD, 2, PCM_LIST_NONE, "VERY HARD PRESET", "Use with Hard difficulty. Boosts enemies and changes scaling, aim, attack strings and some AI ranks." },
    { MOD_HIGHER_AI, 2, PCM_LIST_NONE, "HIGHER AI LEVEL", "The computer fights better." },
    { MOD_SCALING_OVERRIDE, 2, PCM_LIST_NONE, "SAME SCALING FOR EVERYONE", "The difficulty scales as it does for Zhao Yun, whoever you play." },
    { MOD_BETTER_ARCHERS, 2, PCM_LIST_NONE, "BETTER AIMING ARCHERS", "Archers aim more accurately and less at random." },
    { MOD_FULL_STRINGS, 2, PCM_LIST_NONE, "AI FULL ATTACK STRINGS", "Troops especially use their whole attack strings." },
    { MOD_ANTI_AIR_FIX, 2, PCM_LIST_NONE, "AIR JUGGLE BUG FIX", "The computer no longer juggles you in the air without having hit you." },
    { MOD_FULL_MUSOU, 2, PCM_LIST_NONE, "AI FULL MUSOU ATTACKS", "The computer always uses long Musou attacks, against everyone." },
    { MOD_SCALING_CLEARED, 2, PCM_LIST_NONE, "SCALING AS IF MUSOU CLEARED", "The harder scaling of a character who has finished Musou Mode, always." },
    { MOD_GUARDS_STAY, 2, PCM_LIST_NONE, "GUARDS DO NOT RETREAT", "Guards go on fighting when their leader falls." },
    { MOD_NO_GUARD_BREAK, 2, PCM_LIST_NONE, "NO GUARD BREAKING", "Nobody's guard can be broken." },
    { MOD_AI_ATTACKS, 2, PCM_LIST_NONE, "AI ATTACKS INSTEAD OF WALKING", "The computer attacks where it would walk around you." },
    { MOD_OFFICER_KOS, 2, PCM_LIST_NONE, "OFFICERS GET MORE K.O.S", "Officers defeat more troops away from you: morale moves faster." },
    { MOD_OFFICERS_STAY, 2, PCM_LIST_NONE, "OFFICERS DO NOT RETREAT", "Sub-officers go on fighting when their force's leader is defeated." },
    { MOD_ALL_RESURRECT, 2, PCM_LIST_NONE, "EVERYONE RETURNS FROM GATES", "Sub-officers and troops that do not come back now return from the gates." },
    { MOD_AI_WALK, 3, PCM_LIST_NONE, "AI WALK WITH L2", "Hold L2 while moving to walk as the computer does. Name/Life moves to R3." },
    { MOD_CPU_GUARDS, 3, PCM_LIST_NONE, "CPU GUARDS", "Uses the computer's guards instead of your bodyguards. The officer must be in the battle." },
    { MOD_GUARD_FORMATION, 3, PCM_LIST_NONE, "BODYGUARD FORMATION", "Your guards move into formation as a computer officer's do." },
    { MOD_WALK_GATES, 3, PCM_LIST_NONE, "WALK THROUGH GATES", "You pass through the gate entry points as the computer does." },
    { MOD_CPU_FEATURES, 3, PCM_LIST_NONE, "SOME CPU BEHAVIOUR", "Items after standing up and computer targeting for the player. Has odd effects." },
    { MOD_PLAYER_KNOCKDOWN, 3, PCM_LIST_NONE, "PLAYER CAN BE KNOCKED DOWN", "Flying bodies knock you down as they do computer units." },
    { MOD_CPU_KILL_MSG, 3, PCM_LIST_NONE, "CPU DEFEAT MESSAGE", "Defeating an officer shows the message the computer gets." },
    { MOD_CPU_MESSAGES, 3, PCM_LIST_NONE, "CPU ONLY MESSAGES", "Shows your own morale rising and \"has begun battle with\" for you too." },
    { MOD_CPU_STATS, 3, PCM_LIST_NONE, "CPU STATS", "You fight with the stats of the computer's officer. Only characters that are in the battle." },
    { MOD_WEATHER, 4, PCM_LIST_WEATHER, "WEATHER", "The weather of every battle." },
    { MOD_PLAY_AS, 4, PCM_LIST_NPC, "PLAY AS", "Play as a character who cannot be chosen. Choose it here, then any character in the game." },
    { MOD_GUARD_MODEL, 4, PCM_LIST_GUARD_MODEL, "BODYGUARD MODEL", "The look of your bodyguards. Highest rank only; the model must be in the battle." },
    { MOD_BODYGUARD_WEAPON, 4, PCM_LIST_GUARD_MOTION, "BODYGUARD WEAPON", "Highest rank only. Match Player copies your moves. A specific weapon must be present in the battle." },
    { MOD_GUARD_COLOR_FIX, 4, PCM_LIST_NONE, "BODYGUARD COLOR FIX", "Keep it on when your bodyguards have the model of a playable character." },
};
#define PCM_TITLE_HELP "Adjust the visuals, gameplay and difficulty settings."
#define PCM_CATEGORY_HELP "Select a category using the directional button."
#define PCM_COUNT_HELP "At 100% Unit Count every unit fits. Lower Unit Count to change this setting."
#define PCM_HUD_HELP "No HUD hides the map. Turn it off to change the officer markers."
#define PCM_AI_HELP "Aggressive AI turns this on. Turn off that preset to restore your own setting."
#define PCM_HARD_HELP "Very Hard turns this on. Turn off that preset to restore your own setting."
#define PCM_BOTH_HELP "Both presets turn this on. Turn off both to restore your own setting."
#define PCM_PARTIAL_HELP "Very Hard raises some AI ranks. Turn this on to apply both rank changes."
#define PCM_TITLE "MODIFICATIONS"
static const PcmChoice pcm_weather[6] = { { "CLEAR", 0, -1 }, { "SNOW", 1, -1 }, { "RAIN", 2, -1 }, { "THUNDERSTORM", 3, -1 }, { "FOG", 4, -1 }, { "FOG 2", 5, -1 } };
static const PcmChoice pcm_guard_model[39] = { { 0, 0, 0 }, { 0, 1, 1 }, { 0, 2, 2 }, { 0, 3, 3 }, { 0, 4, 4 }, { 0, 5, 5 }, { 0, 6, 6 }, { 0, 7, 7 }, { 0, 8, 8 }, { 0, 9, 9 }, { 0, 10, 10 }, { 0, 11, 11 }, { 0, 12, 12 }, { 0, 13, 13 }, { 0, 14, 14 }, { 0, 15, 15 }, { 0, 16, 16 }, { 0, 17, 17 }, { 0, 18, 18 }, { 0, 19, 19 }, { 0, 20, 20 }, { 0, 21, 21 }, { 0, 22, 22 }, { 0, 23, 23 }, { 0, 24, 24 }, { 0, 25, 25 }, { 0, 26, 26 }, { 0, 27, 27 }, { "PRIVATE", 28, -1 }, { "MAJOR", 29, -1 }, { "LADY", 30, -1 }, { "SERGEANT", 31, -1 }, { "BOWMAN", 32, -1 }, { "FIRST BOW", 33, -1 }, { "TROOPER", 34, -1 }, { "CAPTAIN", 35, -1 }, { "CAPED GENERAL", 36, -1 }, { "ARMORED GENERAL", 37, -1 }, { "STRATEGIST", 38, -1 } };
static const PcmChoice pcm_guard_motion[25] = { { "MATCH PLAYER", 24, -1 }, { 0, 0, 0 }, { 0, 1, 1 }, { 0, 2, 2 }, { 0, 3, 3 }, { 0, 4, 4 }, { 0, 5, 5 }, { 0, 6, 6 }, { 0, 7, 7 }, { 0, 8, 8 }, { 0, 9, 9 }, { 0, 10, 10 }, { 0, 11, 11 }, { 0, 12, 12 }, { 0, 13, 13 }, { "BOW", 14, -1 }, { "CROSSBOW", 15, -1 }, { "PEON SWORD", 16, -1 }, { "SWORD", 17, -1 }, { "RULER SWORD", 18, -1 }, { "LADY", 19, -1 }, { "PEON SPEAR", 20, -1 }, { "SPEAR", 21, -1 }, { "PEON HALBERD", 22, -1 }, { "HALBERD", 23, -1 } };
#endif
#define PCM_ROWS 59
#define PCM_CATEGORIES 5
/* PLAY AS: the characters 28 to 253, by the game's own names (chara_name) */
#define PCM_NPC_FIRST 28
#define PCM_NPC_LAST 253
#endif
