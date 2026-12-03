/* Data of 050_memcard.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
#endif

extern u_char MMcCardChk[];
extern u_char MMcChDir[];
extern u_char MMcCreateInp[];
extern u_char MMcFormatInp[];
extern u_char MMcFormat[];
#if DW2_REGION >= DW2_REGION_US
extern u_char MMcLoad2Game0[];
extern u_char MMcLoad2Game1[];
extern u_char MMcLoad2Game2[];
extern u_char MMcLoad2Game3[];
#endif
extern u_char MMcLoadEnd[];
extern u_char MMcLoadGame0[];
extern u_char MMcLoadGame1[];
extern u_char MMcLoadGame2[];
extern u_char MMcLoadGame3[];
extern u_char MMcLoadInp[];
extern u_char MMcMkdir[];
#if DW2_REGION >= DW2_REGION_US
extern u_char MMcSave2Game0[];
extern u_char MMcSave2Game1[];
extern u_char MMcSave2Game2[];
extern u_char MMcSave2Game3[];
#endif
extern u_char MMcSaveEnd[];
extern u_char MMcSaveGame0[];
extern u_char MMcSaveGame1[];
extern u_char MMcSaveGame2[];
extern u_char MMcSaveGame3[];
extern u_char MMcSaveIco0[];
extern u_char MMcSaveIco1[];
extern u_char MMcSaveIco2[];
extern u_char MMcSaveIco3[];
extern u_char MMcSaveInp[];
extern u_char MMcSaveSys0[];
extern u_char MMcSaveSys1[];
extern u_char MMcSaveSys2[];
extern u_char MMcSaveSys3[];
extern u_char MMcSizeChk[];

#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern char *fchkname[6];
#else
extern u_int fchkname[6];
#endif
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern char *fchkname[5];
#else
extern u_int fchkname[5];
#endif
#endif
static u_int lkpos[8];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *mcmsg[52];
#else
static u_int mcmsg[52];
#endif
#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static void *mmc_func00[35];
#else
static u_int mmc_func00[35];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *mmc_func01[35];
#else
extern u_int mmc_func01[35];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *mmc_func02[35];
#else
extern u_int mmc_func02[35];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Mc2Data[92] __attribute__((aligned(16)));
#else
extern u_int Mc2Data[43];
#endif
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static void *mmc_func00[27];
#else
static u_int mmc_func00[27];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *mmc_func01[27];
#else
extern u_int mmc_func01[27];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *mmc_func02[27];
#else
extern u_int mmc_func02[27];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Mc2Data[92] __attribute__((aligned(16)));
#else
extern u_int Mc2Data[38];
#endif
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int musou_loadp[2] __attribute__((aligned(16)));
#else
extern u_int musou_loadp[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern char *dirname[1];
#else
extern u_int dirname[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern char *sysname[1];
#else
extern u_int sysname[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern char *iconname[1];
#else
extern u_int iconname[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern char *filename[1];
#else
extern u_int filename[1];
#endif
#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern char *file2name[1];
#else
extern u_int file2name[1];
#endif
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern char *iconname_cr[1];
#else
extern u_int iconname_cr[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern char *dirlistname[1];
#else
extern u_int dirlistname[1];
#endif
#if DW2_REGION >= DW2_REGION_EU
static u_int continue_process[1];
static u_int continue_sno[1];
static u_int continue_count[1];
static u_int continue_per[1];
static u_int MCARD_GameVol[1];
static u_int MCARD_VolCounter[1];
#elif DW2_REGION >= DW2_REGION_US
static u_int continue_process[1];
static u_int continue_sno[1];
static u_int continue_count[1];
static u_int continue_per[1];
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if DW2_REGION >= DW2_REGION_US
/* .data 24 B */
char *fchkname[6] = {
#else
/* .data 20 B */
char *fchkname[5] = {
#endif
    ".", "..", "icon.sys", "musou.ico",
#if DW2_REGION == DW2_REGION_FR
    "BESLES-50058XXXXXXXX", "BESLES-50058-2XXXXXX"
#elif DW2_REGION == DW2_REGION_DE
    "BESLES-50059XXXXXXXX", "BESLES-50059-2XXXXXX"
#elif DW2_REGION >= DW2_REGION_EU
    "BESLES-50057XXXXXXXX", "BESLES-50057-2XXXXXX"
#elif DW2_REGION >= DW2_REGION_US
    "BASLUS-20079XXXXXXXX", "BASLUS-20079-2XXXXXX"
#else
    "BISLPM-62005XXXXXXXX"
#endif
};
#else
#if DW2_REGION >= DW2_REGION_US
/* .data 24 B */
u_int fchkname[6] = {
#else
/* .data 20 B */
u_int fchkname[5] = {
#endif
    (u_int)".", (u_int)"..", (u_int)"icon.sys", (u_int)"musou.ico",
#if DW2_REGION == DW2_REGION_FR
    (u_int)"BESLES-50058XXXXXXXX", (u_int)"BESLES-50058-2XXXXXX"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"BESLES-50059XXXXXXXX", (u_int)"BESLES-50059-2XXXXXX"
#elif DW2_REGION >= DW2_REGION_EU
    (u_int)"BESLES-50057XXXXXXXX", (u_int)"BESLES-50057-2XXXXXX"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"BASLUS-20079XXXXXXXX", (u_int)"BASLUS-20079-2XXXXXX"
#else
    (u_int)"BISLPM-62005XXXXXXXX"
#endif
};
#endif
/* .data 32 B */
static u_int lkpos[8] = {
#if DW2_REGION == DW2_REGION_FR
    0x0000f8ab, 0x00000031, 0x0000f8dc, 0x00000031,
    0x0000f90d, 0x00000031, 0x0000f87a, 0x00000031
#elif DW2_REGION == DW2_REGION_DE
    0x0000f7c3, 0x00000031, 0x0000f7f4, 0x00000031,
    0x0000f825, 0x00000031, 0x0000f792, 0x00000031
#elif DW2_REGION >= DW2_REGION_EU
    0x0000e97f, 0x00000031, 0x0000e9b0, 0x00000031,
    0x0000e9e1, 0x00000031, 0x0000e94e, 0x00000031
#elif DW2_REGION >= DW2_REGION_US
    0x0000f136, 0x00000031, 0x0000f167, 0x00000031,
    0x0000f198, 0x00000031, 0x0000f105, 0x00000031
#else
    0x0000f1d7, 0x00000031, 0x0000f208, 0x00000031,
    0x0000f239, 0x00000031, 0x0000f1a6, 0x00000031
#endif
};
#if DW2_REGION >= DW2_REGION_US
/* bgcolor.246 (.data, 64 B): function-local static, defined by its function source */
/* lightdir.247 (.data, 48 B): function-local static, defined by its function source */
/* lightcol.248 (.data, 48 B): function-local static, defined by its function source */
/* ambient.249 (.data, 16 B): function-local static, defined by its function source */
#else
/* bgcolor.243 (.data, 64 B): function-local static, defined by its function source */
/* lightdir.244 (.data, 48 B): function-local static, defined by its function source */
/* lightcol.245 (.data, 48 B): function-local static, defined by its function source */
/* ambient.246 (.data, 16 B): function-local static, defined by its function source */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .data 208 B */
static char *mcmsg[52] = {
#if DW2_REGION == DW2_REGION_FR
    "V\262rification de la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1.", "Aucune Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1. Ins\262rez une Memory Card (carte m\262moire) (8MB) (pour PlayStation 2).", "Ins\262rez une Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans la fente pour MEMORY CARD (carte m\262moire) N`1.", "Une Pocket Station est reli\262e au fente pour MEMORY CARD (carte m\262moire) N`1. Ins\262rez une Memory Card (carte m\262moire) (8MB) (pour PlayStation 2).",
    "La Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1 n'est pas format\262e.", "La Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1 contient des donn\262es enregistr\262es.", "La Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1 ne contient pas de donn\262es enregistr\262es.", "M\262moire insuffisante sur la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1.",
    "La Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1 n'a pas pu \264tre format\262e.", "Les donn\262es n'ont pas pu \264tre enregistr\262es.", "Les donn\262es n'ont pas pu \264tre charg\262es.", "Les donn\262es ont \262t\262 enregistr\262es sur la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1.",
    "Des donn\262es existent sur la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans la fente pour MEMORY CARD (carte m\262moire) N`1.", "Les donn\262es ont \262t\262 charg\262es \261 partir de la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1.", "Voulez-vous la formater ?", "Voulez-vous commencer un nouvel enregistrement ?",
    "Voulez-vous remplacer ces donn\262es ?", "Voulez-vous charger ces donn\262es ?", "Formatage de la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2).", "Enregistrement sur la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2).",
    "Chargement \261 partir de la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2).", "Formatage annul\262.", "Enregistrement annul\262.", "Chargement annul\262.",
    "La Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1 a \262t\262 chang\262e.", "Les donn\262es enregistr\262es sont endommag\262es.", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", ""
#elif DW2_REGION == DW2_REGION_DE
    "Die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 wird gepr|ft.", "MEMORY CARD-Steckplatz 1 enth{lt keine Memory Card (8MB) (f|r PlayStation 2). Bitte legen Sie eine Memory Card (8MB) (f|r PlayStation 2) ein.", "Bitte eine Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 einstecken.", "An MEMORY CARD-Steckplatz 1 ist eine Pocket-Station angeschlossen. Bitte legen Sie eine Memory Card (8MB) (f|r PlayStation 2) ein.",
    "Die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 ist unformatiert.", "Die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 enth{lt gespeicherte Daten.", "Die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 enth{lt keine gespeicherte Daten.", "Die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 hat nicht ausreichend freien Speicherplatz.",
    "Der Versuch, die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 zu formatieren, ist fehlgeschlagen.", "Der Versuch, Daten zu speichern, ist fehlgeschlagen.", "Der Versuch, Daten zu laden, ist fehlgeschlagen.", "Daten wurden auf die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 gespeichert.",
    "Es wurden Daten auf der Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 gefunden.", "Daten wurden von der Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 geladen.", "M}chten Sie sie formatieren?", "M}chten Sie einen neuen Datensatz beginnen?",
    "M}chten Sie diese Daten |berschreiben?", "Sollen diese Daten geladen werden?", "Die Memory Card (8MB) (f|r PlayStation 2) wird formatiert.", "Daten werden auf der Memory Card (8MB) (f|r PlayStation 2) gespeichert.",
    "Daten werden von der Memory Card (8MB) (f|r PlayStation 2) geladen.", "Die Formatierung wurde abgebrochen.", "Der Speichervorgang wurde abgebrochen.", "Der Ladevorgang wurde abgebrochen.",
    "Die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 wurde ge{ndert.", "Die gespeicherten Daten sind besch{digt.", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", ""
#elif DW2_REGION >= DW2_REGION_EU
    "Checking the Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1.", "There is no Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1. Please insert a Memory Card (8MB) (for PlayStation 2).", "There is no Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1.", "A PocketStation is attached to MEMORY CARD slot 1. Please insert a Memory Card (8MB) (for PlayStation 2).",
    "The Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1 is unformatted.", "The Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1 has saved data.", "The Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1 has no saved data.", "There is insufficient free memory on the Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1. ",
    "The format attempt failed for the Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1.", "The attempt to save data failed.", "The attempt to load data failed.", "Data was saved to the Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1.",
    "Data has been found on the Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1.", "Data was loaded from the Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1.", "Do you wish to format it?", "Will you start a new record?",
    "Will you overwrite this data?", "Will you load this data?", "Formatting the Memory Card (8MB) (for PlayStation 2).", "Saving to the Memory Card (8MB) (for PlayStation 2).",
    "Loading from the Memory Card (8MB) (for PlayStation 2).", "The Format was cancelled.", "The Save was cancelled.", "The Load was cancelled.",
    "The Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1 was changed.", "The saved data is damaged.", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", ""
#elif DW2_REGION >= DW2_REGION_US
    "Checking the memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1.", "There is no memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1. Please insert a memory card (8MB) (for PlayStation(R)2).", "There is a memory card (for PlayStation(R)) in MEMORY CARD slot 1. Please insert a memory card (8MB) (for PlayStation(R)2).", "A PocketStation is attached to MEMORY CARD slot 1. Please insert a memory card (8MB) (for PlayStation(R)2).",
    "The memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1 is unformatted.", "The memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1 has saved data.", "The memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1 has no saved data.", "There is insufficient free space on the memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1. ",
    "The format attempt failed for the memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1.", "The attempt to save data failed.", "The attempt to load data failed.", "Data was saved to the memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1.",
    "Data will be loaded from the memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1.", "Data was loaded from the memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1.", "Do you wish to format it?", "Will you start a new record?",
    "Will you overwrite this data?", "Will you read this data?", "Formatting the memory card (8MB) (for PlayStation(R)2).", "Saving to the memory card (8MB) (for PlayStation(R)2).",
    "Loading from the memory card (8MB) (for PlayStation(R)2).", "The Format was cancelled.", "The Save was cancelled.", "The Load was cancelled.",
    "The memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1 was changed.", "The saved data is damaged.", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", "",
    "", "", "", ""
#else
    "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\360\203`\203F\203b\203N\222\206\202\305\202\267", "\203X\203\215\203b\203g\202P\202\311\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\252\203Z\203b\203g\202\263\202\352\202\304\202\242\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\203Z\203b\203g\202\265\202\304\n\202\255\202\276\202\263\202\242", "\203X\203\215\203b\203g\202P\202\311\203v\203\214\203C\203X\203e\201[\203V\203\207\203\223\227p\202\314\n\203\201\203\202\203\212\201[\203J\201[\203h\202\252\203Z\203b\203g\202\263\202\352\202\304\202\242\202\334\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\203Z\203b\203g\202\265\202\304\n\202\255\202\276\202\263\202\242", "\203X\203\215\203b\203g\202P\202\311\203|\203P\203b\203g\203X\203e\201[\203V\203\207\203\223\202\252\203Z\203b\203g\n\202\263\202\352\202\304\202\242\202\334\202\267\201B\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\n\203Z\203b\203g\202\265\202\304\202\255\202\276\202\263\202\242",
    "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\252\n\203t\203H\201[\203}\203b\203g\202\263\202\352\202\304\202\242\202\334\202\271\202\361", "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\311\n\203Z\201[\203u\203f\201[\203^\202\252\202\240\202\350\202\334\202\267", "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\311\n\203Z\201[\203u\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361", "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\314\n\213\363\202\253\227e\227\312\202\252\221\253\202\350\202\334\202\271\202\361\201B",
    "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\314\n\203t\203H\201[\203}\203b\203g\202\311\216\270\224s\202\265\202\334\202\265\202\275", "\203f\201[\203^\202\314\203Z\201[\203u\202\311\216\270\224s\202\265\202\334\202\265\202\275", "\203f\201[\203^\202\314\203\215\201[\203h\202\311\216\270\224s\202\265\202\334\202\265\202\275", "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\311\n\203f\201[\203^\202\360\203Z\201[\203u\202\265\202\334\202\265\202\275",
    "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\251\202\347\n\203f\201[\203^\202\360\223\307\202\335\202\261\202\335\202\334\202\267", "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\251\202\347\n\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\334\202\265\202\275", "\203t\203H\201[\203}\203b\203g\202\265\202\334\202\267\202\251\201H", "\220V\213K\215\354\220\254\202\265\202\334\202\267\202\251\201H",
    "\217\343\217\221\202\253\202\265\202\334\202\267\202\251\201H", "\223\307\202\335\202\261\202\335\202\334\202\267\202\251\201H", "\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\n\203t\203H\201[\203}\203b\203g\222\206\202\305\202\267", "\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\311\203Z\201[\203u\222\206\202\305\202\267",
    "\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\203\215\201[\203h\222\206\202\305\202\267", "\203t\203H\201[\203}\203b\203g\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275", "\203Z\201[\203u\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275", "\203\215\201[\203h\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275",
    "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\252\n\215\267\202\265\221\326\202\246\202\347\202\352\202\334\202\265\202\275", "\203Z\201[\203u\203f\201[\203^\202\252\211\363\202\352\202\304\202\334\202\267", "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n \202\360\203`\203F\203b\203N\222\206\202\305\202\267", "\203X\203\215\203b\203g\202P\202\311\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n \202\252\203Z\203b\203g\202\263\202\352\202\304\202\242\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\203Z\203b\203g\202\265\202\304\n\202\255\202\276\202\263\202\242",
    "\203X\203\215\203b\203g\202P\202\311\203v\203\214\203C\203X\203e\201[\203V\203\207\203\223\227p\202\314\n\203\201\203\202\203\212\201[\203J\201[\203h\202\252\203Z\203b\203g\202\263\202\352\202\304\202\242\202\334\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\203Z\203b\203g\202\265\202\304\n\202\255\202\276\202\263\202\242", "\203X\203\215\203b\203g\202P\202\311\203|\203P\203b\203g\203X\203e\201[\203V\203\207\203\223\202\252\n\203Z\203b\203g\202\263\202\352\202\304\202\242\202\334\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\203Z\203b\203g\202\265\202\304\n\202\255\202\276\202\263\202\242", "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\252\203t\203H\201[\203}\203b\203g\202\263\202\352\202\304\202\242\202\334\202\271\202\361", "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\311\203Z\201[\203u\203f\201[\203^\202\252\202\240\202\350\202\334\202\267",
    "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\311\203Z\201[\203u\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361", "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\314\213\363\202\253\227e\227\312\202\252\221\253\202\350\202\334\202\271\202\361\201B", "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\314\203t\203H\201[\203}\203b\203g\202\311\216\270\224s\202\265\202\334\202\265\202\275", "\203f\201[\203^\202\314\203Z\201[\203u\202\311\216\270\224s\202\265\202\334\202\265\202\275",
    "\203f\201[\203^\202\314\203\215\201[\203h\202\311\216\270\224s\202\265\202\334\202\265\202\275", "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\311\203f\201[\203^\202\360\203Z\201[\203u\202\265\202\334\202\265\202\275", "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\251\202\347\203f\201[\203^\202\360\223\307\202\335\202\261\202\335\202\334\202\267", "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\251\202\347\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\334\202\265\202\275",
    "\203t\203H\201[\203}\203b\203g\202\265\202\334\202\267\202\251\201H", "\220V\213K\215\354\220\254\202\265\202\334\202\267\202\251\201H", "\217\343\217\221\202\253\202\265\202\334\202\267\202\251\201H", "\223\307\202\335\202\261\202\335\202\334\202\267\202\251\201H",
    "\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\n\203t\203H\201[\203}\203b\203g\222\206\202\305\202\267", "\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\311\203Z\201[\203u\222\206\202\305\202\267", "\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\360\203\215\201[\203h\222\206\202\305\202\267", "\203t\203H\201[\203}\203b\203g\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275",
    "\203Z\201[\203u\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275", "\203\215\201[\203h\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275", "\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\252\215\267\202\265\221\326\202\246\202\347\202\352\202\334\202\265\202\275", "\203Z\201[\203u\203f\201[\203^\202\252\211\363\202\352\202\304\202\334\202\267"
#endif
};
#else
/* .data 208 B */
static u_int mcmsg[52] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"V\262rification de la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1.", (u_int)"Aucune Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1. Ins\262rez une Memory Card (carte m\262moire) (8MB) (pour PlayStation 2).", (u_int)"Ins\262rez une Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans la fente pour MEMORY CARD (carte m\262moire) N`1.", (u_int)"Une Pocket Station est reli\262e au fente pour MEMORY CARD (carte m\262moire) N`1. Ins\262rez une Memory Card (carte m\262moire) (8MB) (pour PlayStation 2).",
    (u_int)"La Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1 n'est pas format\262e.", (u_int)"La Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1 contient des donn\262es enregistr\262es.", (u_int)"La Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1 ne contient pas de donn\262es enregistr\262es.", (u_int)"M\262moire insuffisante sur la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1.",
    (u_int)"La Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1 n'a pas pu \264tre format\262e.", (u_int)"Les donn\262es n'ont pas pu \264tre enregistr\262es.", (u_int)"Les donn\262es n'ont pas pu \264tre charg\262es.", (u_int)"Les donn\262es ont \262t\262 enregistr\262es sur la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1.",
    (u_int)"Des donn\262es existent sur la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans la fente pour MEMORY CARD (carte m\262moire) N`1.", (u_int)"Les donn\262es ont \262t\262 charg\262es \261 partir de la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1.", (u_int)"Voulez-vous la formater ?", (u_int)"Voulez-vous commencer un nouvel enregistrement ?",
    (u_int)"Voulez-vous remplacer ces donn\262es ?", (u_int)"Voulez-vous charger ces donn\262es ?", (u_int)"Formatage de la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2).", (u_int)"Enregistrement sur la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2).",
    (u_int)"Chargement \261 partir de la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2).", (u_int)"Formatage annul\262.", (u_int)"Enregistrement annul\262.", (u_int)"Chargement annul\262.",
    (u_int)"La Memory Card (carte m\262moire) (8MB) (pour PlayStation 2) dans le fente pour MEMORY CARD (carte m\262moire) N`1 a \262t\262 chang\262e.", (u_int)"Les donn\262es enregistr\262es sont endommag\262es.", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)""
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 wird gepr|ft.", (u_int)"MEMORY CARD-Steckplatz 1 enth{lt keine Memory Card (8MB) (f|r PlayStation 2). Bitte legen Sie eine Memory Card (8MB) (f|r PlayStation 2) ein.", (u_int)"Bitte eine Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 einstecken.", (u_int)"An MEMORY CARD-Steckplatz 1 ist eine Pocket-Station angeschlossen. Bitte legen Sie eine Memory Card (8MB) (f|r PlayStation 2) ein.",
    (u_int)"Die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 ist unformatiert.", (u_int)"Die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 enth{lt gespeicherte Daten.", (u_int)"Die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 enth{lt keine gespeicherte Daten.", (u_int)"Die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 hat nicht ausreichend freien Speicherplatz.",
    (u_int)"Der Versuch, die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 zu formatieren, ist fehlgeschlagen.", (u_int)"Der Versuch, Daten zu speichern, ist fehlgeschlagen.", (u_int)"Der Versuch, Daten zu laden, ist fehlgeschlagen.", (u_int)"Daten wurden auf die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 gespeichert.",
    (u_int)"Es wurden Daten auf der Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 gefunden.", (u_int)"Daten wurden von der Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 geladen.", (u_int)"M}chten Sie sie formatieren?", (u_int)"M}chten Sie einen neuen Datensatz beginnen?",
    (u_int)"M}chten Sie diese Daten |berschreiben?", (u_int)"Sollen diese Daten geladen werden?", (u_int)"Die Memory Card (8MB) (f|r PlayStation 2) wird formatiert.", (u_int)"Daten werden auf der Memory Card (8MB) (f|r PlayStation 2) gespeichert.",
    (u_int)"Daten werden von der Memory Card (8MB) (f|r PlayStation 2) geladen.", (u_int)"Die Formatierung wurde abgebrochen.", (u_int)"Der Speichervorgang wurde abgebrochen.", (u_int)"Der Ladevorgang wurde abgebrochen.",
    (u_int)"Die Memory Card (8MB) (f|r PlayStation 2) in MEMORY CARD-Steckplatz 1 wurde ge{ndert.", (u_int)"Die gespeicherten Daten sind besch{digt.", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)""
#elif DW2_REGION >= DW2_REGION_EU
    (u_int)"Checking the Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1.", (u_int)"There is no Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1. Please insert a Memory Card (8MB) (for PlayStation 2).", (u_int)"There is no Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1.", (u_int)"A PocketStation is attached to MEMORY CARD slot 1. Please insert a Memory Card (8MB) (for PlayStation 2).",
    (u_int)"The Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1 is unformatted.", (u_int)"The Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1 has saved data.", (u_int)"The Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1 has no saved data.", (u_int)"There is insufficient free memory on the Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1. ",
    (u_int)"The format attempt failed for the Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1.", (u_int)"The attempt to save data failed.", (u_int)"The attempt to load data failed.", (u_int)"Data was saved to the Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1.",
    (u_int)"Data has been found on the Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1.", (u_int)"Data was loaded from the Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1.", (u_int)"Do you wish to format it?", (u_int)"Will you start a new record?",
    (u_int)"Will you overwrite this data?", (u_int)"Will you load this data?", (u_int)"Formatting the Memory Card (8MB) (for PlayStation 2).", (u_int)"Saving to the Memory Card (8MB) (for PlayStation 2).",
    (u_int)"Loading from the Memory Card (8MB) (for PlayStation 2).", (u_int)"The Format was cancelled.", (u_int)"The Save was cancelled.", (u_int)"The Load was cancelled.",
    (u_int)"The Memory Card (8MB) (for PlayStation 2) in MEMORY CARD slot 1 was changed.", (u_int)"The saved data is damaged.", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)""
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Checking the memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1.", (u_int)"There is no memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1. Please insert a memory card (8MB) (for PlayStation(R)2).", (u_int)"There is a memory card (for PlayStation(R)) in MEMORY CARD slot 1. Please insert a memory card (8MB) (for PlayStation(R)2).", (u_int)"A PocketStation is attached to MEMORY CARD slot 1. Please insert a memory card (8MB) (for PlayStation(R)2).",
    (u_int)"The memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1 is unformatted.", (u_int)"The memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1 has saved data.", (u_int)"The memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1 has no saved data.", (u_int)"There is insufficient free space on the memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1. ",
    (u_int)"The format attempt failed for the memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1.", (u_int)"The attempt to save data failed.", (u_int)"The attempt to load data failed.", (u_int)"Data was saved to the memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1.",
    (u_int)"Data will be loaded from the memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1.", (u_int)"Data was loaded from the memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1.", (u_int)"Do you wish to format it?", (u_int)"Will you start a new record?",
    (u_int)"Will you overwrite this data?", (u_int)"Will you read this data?", (u_int)"Formatting the memory card (8MB) (for PlayStation(R)2).", (u_int)"Saving to the memory card (8MB) (for PlayStation(R)2).",
    (u_int)"Loading from the memory card (8MB) (for PlayStation(R)2).", (u_int)"The Format was cancelled.", (u_int)"The Save was cancelled.", (u_int)"The Load was cancelled.",
    (u_int)"The memory card (8MB) (for PlayStation(R)2) in MEMORY CARD slot 1 was changed.", (u_int)"The saved data is damaged.", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)""
#else
    (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\360\203`\203F\203b\203N\222\206\202\305\202\267", (u_int)"\203X\203\215\203b\203g\202P\202\311\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\252\203Z\203b\203g\202\263\202\352\202\304\202\242\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\203Z\203b\203g\202\265\202\304\n\202\255\202\276\202\263\202\242", (u_int)"\203X\203\215\203b\203g\202P\202\311\203v\203\214\203C\203X\203e\201[\203V\203\207\203\223\227p\202\314\n\203\201\203\202\203\212\201[\203J\201[\203h\202\252\203Z\203b\203g\202\263\202\352\202\304\202\242\202\334\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\203Z\203b\203g\202\265\202\304\n\202\255\202\276\202\263\202\242", (u_int)"\203X\203\215\203b\203g\202P\202\311\203|\203P\203b\203g\203X\203e\201[\203V\203\207\203\223\202\252\203Z\203b\203g\n\202\263\202\352\202\304\202\242\202\334\202\267\201B\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\n\203Z\203b\203g\202\265\202\304\202\255\202\276\202\263\202\242",
    (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\252\n\203t\203H\201[\203}\203b\203g\202\263\202\352\202\304\202\242\202\334\202\271\202\361", (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\311\n\203Z\201[\203u\203f\201[\203^\202\252\202\240\202\350\202\334\202\267", (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\311\n\203Z\201[\203u\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361", (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\314\n\213\363\202\253\227e\227\312\202\252\221\253\202\350\202\334\202\271\202\361\201B",
    (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\314\n\203t\203H\201[\203}\203b\203g\202\311\216\270\224s\202\265\202\334\202\265\202\275", (u_int)"\203f\201[\203^\202\314\203Z\201[\203u\202\311\216\270\224s\202\265\202\334\202\265\202\275", (u_int)"\203f\201[\203^\202\314\203\215\201[\203h\202\311\216\270\224s\202\265\202\334\202\265\202\275", (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\311\n\203f\201[\203^\202\360\203Z\201[\203u\202\265\202\334\202\265\202\275",
    (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\251\202\347\n\203f\201[\203^\202\360\223\307\202\335\202\261\202\335\202\334\202\267", (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\251\202\347\n\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\334\202\265\202\275", (u_int)"\203t\203H\201[\203}\203b\203g\202\265\202\334\202\267\202\251\201H", (u_int)"\220V\213K\215\354\220\254\202\265\202\334\202\267\202\251\201H",
    (u_int)"\217\343\217\221\202\253\202\265\202\334\202\267\202\251\201H", (u_int)"\223\307\202\335\202\261\202\335\202\334\202\267\202\251\201H", (u_int)"\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\n\203t\203H\201[\203}\203b\203g\222\206\202\305\202\267", (u_int)"\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\311\203Z\201[\203u\222\206\202\305\202\267",
    (u_int)"\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\203\215\201[\203h\222\206\202\305\202\267", (u_int)"\203t\203H\201[\203}\203b\203g\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275", (u_int)"\203Z\201[\203u\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275", (u_int)"\203\215\201[\203h\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275",
    (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\252\n\215\267\202\265\221\326\202\246\202\347\202\352\202\334\202\265\202\275", (u_int)"\203Z\201[\203u\203f\201[\203^\202\252\211\363\202\352\202\304\202\334\202\267", (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n \202\360\203`\203F\203b\203N\222\206\202\305\202\267", (u_int)"\203X\203\215\203b\203g\202P\202\311\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n \202\252\203Z\203b\203g\202\263\202\352\202\304\202\242\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\203Z\203b\203g\202\265\202\304\n\202\255\202\276\202\263\202\242",
    (u_int)"\203X\203\215\203b\203g\202P\202\311\203v\203\214\203C\203X\203e\201[\203V\203\207\203\223\227p\202\314\n\203\201\203\202\203\212\201[\203J\201[\203h\202\252\203Z\203b\203g\202\263\202\352\202\304\202\242\202\334\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\203Z\203b\203g\202\265\202\304\n\202\255\202\276\202\263\202\242", (u_int)"\203X\203\215\203b\203g\202P\202\311\203|\203P\203b\203g\203X\203e\201[\203V\203\207\203\223\202\252\n\203Z\203b\203g\202\263\202\352\202\304\202\242\202\334\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\203Z\203b\203g\202\265\202\304\n\202\255\202\276\202\263\202\242", (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\252\203t\203H\201[\203}\203b\203g\202\263\202\352\202\304\202\242\202\334\202\271\202\361", (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\311\203Z\201[\203u\203f\201[\203^\202\252\202\240\202\350\202\334\202\267",
    (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\311\203Z\201[\203u\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361", (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\314\213\363\202\253\227e\227\312\202\252\221\253\202\350\202\334\202\271\202\361\201B", (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\314\203t\203H\201[\203}\203b\203g\202\311\216\270\224s\202\265\202\334\202\265\202\275", (u_int)"\203f\201[\203^\202\314\203Z\201[\203u\202\311\216\270\224s\202\265\202\334\202\265\202\275",
    (u_int)"\203f\201[\203^\202\314\203\215\201[\203h\202\311\216\270\224s\202\265\202\334\202\265\202\275", (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\311\203f\201[\203^\202\360\203Z\201[\203u\202\265\202\334\202\265\202\275", (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\251\202\347\203f\201[\203^\202\360\223\307\202\335\202\261\202\335\202\334\202\267", (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\251\202\347\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\334\202\265\202\275",
    (u_int)"\203t\203H\201[\203}\203b\203g\202\265\202\334\202\267\202\251\201H", (u_int)"\220V\213K\215\354\220\254\202\265\202\334\202\267\202\251\201H", (u_int)"\217\343\217\221\202\253\202\265\202\334\202\267\202\251\201H", (u_int)"\223\307\202\335\202\261\202\335\202\334\202\267\202\251\201H",
    (u_int)"\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\202\360\n\203t\203H\201[\203}\203b\203g\222\206\202\305\202\267", (u_int)"\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\311\203Z\201[\203u\222\206\202\305\202\267", (u_int)"\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\360\203\215\201[\203h\222\206\202\305\202\267", (u_int)"\203t\203H\201[\203}\203b\203g\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275",
    (u_int)"\203Z\201[\203u\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275", (u_int)"\203\215\201[\203h\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275", (u_int)"\203X\203\215\203b\203g\202P\202\314\203\201\203\202\203\212\201[\203J\201[\203h\201i\202o\202r\202Q\201j\n\202\252\215\267\202\265\221\326\202\246\202\347\202\352\202\334\202\265\202\275", (u_int)"\203Z\201[\203u\203f\201[\203^\202\252\211\363\202\352\202\304\202\334\202\267"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if DW2_REGION >= DW2_REGION_US
/* .data 140 B */
static void *mmc_func00[35] = {
#else
/* .data 108 B */
static void *mmc_func00[27] = {
#endif
    MMcCardChk, MMcChDir, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, MMcSizeChk,
#if DW2_REGION >= DW2_REGION_US
    [26] = MMcLoadGame0, MMcLoadGame1, MMcLoadGame2, MMcLoadGame3,
    MMcLoad2Game0, MMcLoad2Game1, MMcLoad2Game2, MMcLoad2Game3,
#else
    [22] = MMcLoadGame0, MMcLoadGame1, MMcLoadGame2, MMcLoadGame3,
#endif
    MMcLoadEnd
};
#else
#if DW2_REGION >= DW2_REGION_US
/* .data 140 B */
static u_int mmc_func00[35] = {
#else
/* .data 108 B */
static u_int mmc_func00[27] = {
#endif
    (u_int)MMcCardChk, (u_int)MMcChDir, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, (u_int)MMcSizeChk,
#if DW2_REGION >= DW2_REGION_US
    [26] = (u_int)MMcLoadGame0, (u_int)MMcLoadGame1, (u_int)MMcLoadGame2, (u_int)MMcLoadGame3,
    (u_int)MMcLoad2Game0, (u_int)MMcLoad2Game1, (u_int)MMcLoad2Game2, (u_int)MMcLoad2Game3,
#else
    [22] = (u_int)MMcLoadGame0, (u_int)MMcLoadGame1, (u_int)MMcLoadGame2, (u_int)MMcLoadGame3,
#endif
    (u_int)MMcLoadEnd
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if DW2_REGION >= DW2_REGION_US
/* .data 140 B */
void *mmc_func01[35] = {
#else
/* .data 108 B */
void *mmc_func01[27] = {
#endif
    MMcCardChk, MMcChDir,
#if DW2_REGION >= DW2_REGION_US
    [25] = MMcLoadInp, MMcLoadGame0, MMcLoadGame1, MMcLoadGame2,
    MMcLoadGame3, MMcLoad2Game0, MMcLoad2Game1, MMcLoad2Game2,
    MMcLoad2Game3, MMcLoadEnd
#else
    [21] = MMcLoadInp, MMcLoadGame0, MMcLoadGame1, MMcLoadGame2,
    MMcLoadGame3, MMcLoadEnd
#endif
};
#else
#if DW2_REGION >= DW2_REGION_US
/* .data 140 B */
u_int mmc_func01[35] = {
#else
/* .data 108 B */
u_int mmc_func01[27] = {
#endif
    (u_int)MMcCardChk, (u_int)MMcChDir,
#if DW2_REGION >= DW2_REGION_US
    [25] = (u_int)MMcLoadInp, (u_int)MMcLoadGame0, (u_int)MMcLoadGame1, (u_int)MMcLoadGame2,
    (u_int)MMcLoadGame3, (u_int)MMcLoad2Game0, (u_int)MMcLoad2Game1, (u_int)MMcLoad2Game2,
    (u_int)MMcLoad2Game3, (u_int)MMcLoadEnd
#else
    [21] = (u_int)MMcLoadInp, (u_int)MMcLoadGame0, (u_int)MMcLoadGame1, (u_int)MMcLoadGame2,
    (u_int)MMcLoadGame3, (u_int)MMcLoadEnd
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if DW2_REGION >= DW2_REGION_US
/* .data 140 B */
void *mmc_func02[35] = {
#else
/* .data 108 B */
void *mmc_func02[27] = {
#endif
    MMcCardChk, MMcChDir, MMcFormatInp, MMcFormat,
    MMcCreateInp, MMcSaveInp, MMcSizeChk, MMcMkdir,
    MMcSaveSys0, MMcSaveSys1, MMcSaveSys2, MMcSaveSys3,
    MMcSaveIco0, MMcSaveIco1, MMcSaveIco2, MMcSaveIco3,
    MMcSaveGame0, MMcSaveGame1, MMcSaveGame2, MMcSaveGame3,
#if DW2_REGION >= DW2_REGION_US
    MMcSave2Game0, MMcSave2Game1, MMcSave2Game2, MMcSave2Game3,
#endif
    MMcSaveEnd
};
#else
#if DW2_REGION >= DW2_REGION_US
/* .data 140 B */
u_int mmc_func02[35] = {
#else
/* .data 108 B */
u_int mmc_func02[27] = {
#endif
    (u_int)MMcCardChk, (u_int)MMcChDir, (u_int)MMcFormatInp, (u_int)MMcFormat,
    (u_int)MMcCreateInp, (u_int)MMcSaveInp, (u_int)MMcSizeChk, (u_int)MMcMkdir,
    (u_int)MMcSaveSys0, (u_int)MMcSaveSys1, (u_int)MMcSaveSys2, (u_int)MMcSaveSys3,
    (u_int)MMcSaveIco0, (u_int)MMcSaveIco1, (u_int)MMcSaveIco2, (u_int)MMcSaveIco3,
    (u_int)MMcSaveGame0, (u_int)MMcSaveGame1, (u_int)MMcSaveGame2, (u_int)MMcSaveGame3,
#if DW2_REGION >= DW2_REGION_US
    (u_int)MMcSave2Game0, (u_int)MMcSave2Game1, (u_int)MMcSave2Game2, (u_int)MMcSave2Game3,
#endif
    (u_int)MMcSaveEnd
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit MC2DATA, declared up to 184 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int Mc2Data[92] __attribute__((aligned(16))) = {
    0
};
#else
#if DW2_REGION >= DW2_REGION_US
/* .data 172 B */
u_int Mc2Data[43] = {
#else
/* .data 152 B */
u_int Mc2Data[38] = {
#endif
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int musou_loadp[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int musou_loadp[1] = {
    0
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
char *dirname[1] = {
#if DW2_REGION == DW2_REGION_FR
    "/BESLES-50058XXXXXXXX"
#elif DW2_REGION == DW2_REGION_DE
    "/BESLES-50059XXXXXXXX"
#elif DW2_REGION >= DW2_REGION_EU
    "/BESLES-50057XXXXXXXX"
#elif DW2_REGION >= DW2_REGION_US
    "/BASLUS-20079XXXXXXXX"
#else
    "/BISLPM-62005XXXXXXXX"
#endif
};
#else
/* .sdata 4 B */
u_int dirname[1] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"/BESLES-50058XXXXXXXX"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"/BESLES-50059XXXXXXXX"
#elif DW2_REGION >= DW2_REGION_EU
    (u_int)"/BESLES-50057XXXXXXXX"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"/BASLUS-20079XXXXXXXX"
#else
    (u_int)"/BISLPM-62005XXXXXXXX"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
char *sysname[1] = {
#if DW2_REGION == DW2_REGION_FR
    "/BESLES-50058XXXXXXXX/icon.sys"
#elif DW2_REGION == DW2_REGION_DE
    "/BESLES-50059XXXXXXXX/icon.sys"
#elif DW2_REGION >= DW2_REGION_EU
    "/BESLES-50057XXXXXXXX/icon.sys"
#elif DW2_REGION >= DW2_REGION_US
    "/BASLUS-20079XXXXXXXX/icon.sys"
#else
    "/BISLPM-62005XXXXXXXX/icon.sys"
#endif
};
#else
/* .sdata 4 B */
u_int sysname[1] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"/BESLES-50058XXXXXXXX/icon.sys"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"/BESLES-50059XXXXXXXX/icon.sys"
#elif DW2_REGION >= DW2_REGION_EU
    (u_int)"/BESLES-50057XXXXXXXX/icon.sys"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"/BASLUS-20079XXXXXXXX/icon.sys"
#else
    (u_int)"/BISLPM-62005XXXXXXXX/icon.sys"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
char *iconname[1] = {
#if DW2_REGION == DW2_REGION_FR
    "/BESLES-50058XXXXXXXX/musou.ico"
#elif DW2_REGION == DW2_REGION_DE
    "/BESLES-50059XXXXXXXX/musou.ico"
#elif DW2_REGION >= DW2_REGION_EU
    "/BESLES-50057XXXXXXXX/musou.ico"
#elif DW2_REGION >= DW2_REGION_US
    "/BASLUS-20079XXXXXXXX/musou.ico"
#else
    "/BISLPM-62005XXXXXXXX/musou.ico"
#endif
};
#else
/* .sdata 4 B */
u_int iconname[1] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"/BESLES-50058XXXXXXXX/musou.ico"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"/BESLES-50059XXXXXXXX/musou.ico"
#elif DW2_REGION >= DW2_REGION_EU
    (u_int)"/BESLES-50057XXXXXXXX/musou.ico"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"/BASLUS-20079XXXXXXXX/musou.ico"
#else
    (u_int)"/BISLPM-62005XXXXXXXX/musou.ico"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
char *filename[1] = {
#if DW2_REGION == DW2_REGION_FR
    "/BESLES-50058XXXXXXXX/BESLES-50058XXXXXXXX"
};
/* .sdata 4 B */
char *file2name[1] = {
    "/BESLES-50058XXXXXXXX/BESLES-50058-2XXXXXX"
#elif DW2_REGION == DW2_REGION_DE
    "/BESLES-50059XXXXXXXX/BESLES-50059XXXXXXXX"
};
/* .sdata 4 B */
char *file2name[1] = {
    "/BESLES-50059XXXXXXXX/BESLES-50059-2XXXXXX"
#elif DW2_REGION >= DW2_REGION_EU
    "/BESLES-50057XXXXXXXX/BESLES-50057XXXXXXXX"
};
/* .sdata 4 B */
char *file2name[1] = {
    "/BESLES-50057XXXXXXXX/BESLES-50057-2XXXXXX"
#elif DW2_REGION >= DW2_REGION_US
    "/BASLUS-20079XXXXXXXX/BASLUS-20079XXXXXXXX"
};
/* .sdata 4 B */
char *file2name[1] = {
    "/BASLUS-20079XXXXXXXX/BASLUS-20079-2XXXXXX"
#else
    "/BISLPM-62005XXXXXXXX/BISLPM-62005XXXXXXXX"
#endif
};
#else
/* .sdata 4 B */
u_int filename[1] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"/BESLES-50058XXXXXXXX/BESLES-50058XXXXXXXX"
};
/* .sdata 4 B */
u_int file2name[1] = {
    (u_int)"/BESLES-50058XXXXXXXX/BESLES-50058-2XXXXXX"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"/BESLES-50059XXXXXXXX/BESLES-50059XXXXXXXX"
};
/* .sdata 4 B */
u_int file2name[1] = {
    (u_int)"/BESLES-50059XXXXXXXX/BESLES-50059-2XXXXXX"
#elif DW2_REGION >= DW2_REGION_EU
    (u_int)"/BESLES-50057XXXXXXXX/BESLES-50057XXXXXXXX"
};
/* .sdata 4 B */
u_int file2name[1] = {
    (u_int)"/BESLES-50057XXXXXXXX/BESLES-50057-2XXXXXX"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"/BASLUS-20079XXXXXXXX/BASLUS-20079XXXXXXXX"
};
/* .sdata 4 B */
u_int file2name[1] = {
    (u_int)"/BASLUS-20079XXXXXXXX/BASLUS-20079-2XXXXXX"
#else
    (u_int)"/BISLPM-62005XXXXXXXX/BISLPM-62005XXXXXXXX"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
char *iconname_cr[1] = {
    "musou.ico"
};
#else
/* .sdata 4 B */
u_int iconname_cr[1] = {
    (u_int)"musou.ico"
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
char *dirlistname[1] = {
#if DW2_REGION == DW2_REGION_FR
    "/BESLES-50058XXXXXXXX/*"
};
/* .sdata 4 B */
static u_int continue_process[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_sno[1] = {
    0x00000004
};
/* .sdata 4 B */
static u_int continue_count[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_per[1] = {
    0x00000080
#elif DW2_REGION == DW2_REGION_DE
    "/BESLES-50059XXXXXXXX/*"
};
/* .sdata 4 B */
static u_int continue_process[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_sno[1] = {
    0x00000004
};
/* .sdata 4 B */
static u_int continue_count[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_per[1] = {
    0x00000080
#elif DW2_REGION >= DW2_REGION_EU
    "/BESLES-50057XXXXXXXX/*"
};
/* .sdata 4 B */
static u_int continue_process[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_sno[1] = {
    0x00000004
};
/* .sdata 4 B */
static u_int continue_count[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_per[1] = {
    0x00000080
#elif DW2_REGION >= DW2_REGION_US
    "/BASLUS-20079XXXXXXXX/*"
};
/* .sdata 4 B */
static u_int continue_process[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_sno[1] = {
    0x00000004
};
/* .sdata 4 B */
static u_int continue_count[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_per[1] = {
    0x00000080
#else
    "/BISLPM-62005XXXXXXXX/*"
#endif
};
#else
/* .sdata 4 B */
u_int dirlistname[1] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"/BESLES-50058XXXXXXXX/*"
};
/* .sdata 4 B */
static u_int continue_process[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_sno[1] = {
    0x00000004
};
/* .sdata 4 B */
static u_int continue_count[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_per[1] = {
    0x00000080
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"/BESLES-50059XXXXXXXX/*"
};
/* .sdata 4 B */
static u_int continue_process[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_sno[1] = {
    0x00000004
};
/* .sdata 4 B */
static u_int continue_count[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_per[1] = {
    0x00000080
#elif DW2_REGION >= DW2_REGION_EU
    (u_int)"/BESLES-50057XXXXXXXX/*"
};
/* .sdata 4 B */
static u_int continue_process[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_sno[1] = {
    0x00000004
};
/* .sdata 4 B */
static u_int continue_count[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_per[1] = {
    0x00000080
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"/BASLUS-20079XXXXXXXX/*"
};
/* .sdata 4 B */
static u_int continue_process[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_sno[1] = {
    0x00000004
};
/* .sdata 4 B */
static u_int continue_count[1] = {
    0
};
/* .sdata 4 B */
static u_int continue_per[1] = {
    0x00000080
#else
    (u_int)"/BISLPM-62005XXXXXXXX/*"
#endif
};
#endif
#if DW2_REGION >= DW2_REGION_EU
/* .sdata 4 B */
static u_int MCARD_GameVol[1] = {
    0
};
/* .sdata 4 B */
static u_int MCARD_VolCounter[1] = {
    0
};
#endif
/* .bss 964 B */
u_char icon_sys[964] __attribute__((section(".bss")));
#if DW2_REGION >= DW2_REGION_US
/* .bss 384 B */
u_char mc_file[384] __attribute__((section(".bss")));
#else
/* .bss 320 B */
u_char mc_file[320] __attribute__((section(".bss")));
#endif
