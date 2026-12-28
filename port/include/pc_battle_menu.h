/* Native battle pause only. Keep the six-entry briefing tables and their ABI intact. */
#ifndef PC_BATTLE_MENU_H
#define PC_BATTLE_MENU_H

enum { PC_PAUSE_EXIT_ROW = 6 };
enum { PC_PAUSE_NORMAL, PC_PAUSE_CANCEL, PC_PAUSE_CONFIRM };
struct PcPauseMenu {
    int prompt;
    int exit_ids[2]; /* the shadow and text cannot use the next briefing field */
};
extern struct PcPauseMenu dw2_pause_menu;

#if DW2_REGION == DW2_REGION_JP
#define PC_PAUSE_LABEL    "\220\355\223\254\217\111\227\271"
#define PC_PAUSE_QUESTION "\213\114\230\136\202\271\202\270"
#define PC_PAUSE_SECOND   "\217\111\227\271\201\110"
#define PC_PAUSE_STAY     "\226\337\202\351"
#define PC_PAUSE_LEAVE    "\217\111\227\271\202\267\202\351"
#define PC_PAUSE_HELP     "\213\114\230\136\202\271\202\270\202\311\215\305\217\211\202\314\211\346\226\312\202\311\226\337\202\350\202\334\202\267\201\102"
#elif DW2_REGION == DW2_REGION_FR
#define PC_PAUSE_LABEL    "Quitter"
#define PC_PAUSE_QUESTION "Quitter sans"
#define PC_PAUSE_SECOND   "sauvegarder?"
#define PC_PAUSE_STAY     "Annuler"
#define PC_PAUSE_LEAVE    "Quitter"
#define PC_PAUSE_HELP     "Retour au menu principal sans sauvegarder."
#elif DW2_REGION == DW2_REGION_DE
#define PC_PAUSE_LABEL    "Verlassen"
#define PC_PAUSE_QUESTION "Ohne"
#define PC_PAUSE_SECOND   "Speichern?"
#define PC_PAUSE_STAY     "Abbrechen"
#define PC_PAUSE_LEAVE    "Verlassen"
#define PC_PAUSE_HELP     "Ohne Speichern zum Hauptmenue."
#else
#define PC_PAUSE_LABEL    "Exit Battle"
#define PC_PAUSE_QUESTION "Exit without"
#define PC_PAUSE_SECOND   "saving?"
#define PC_PAUSE_STAY     "Cancel"
#define PC_PAUSE_LEAVE    "Exit Battle"
#define PC_PAUSE_HELP     "Return to the main menu without saving."
#endif

/* The original loop text field is 64 bytes including the terminator. */
typedef char PcPauseHelpFits[sizeof(PC_PAUSE_HELP) <= 64 ? 1 : -1];
#endif
