/* Data of 050_memcard.c (Japan and US), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region jp|us. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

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
extern u_int fchkname[6];
#else
extern u_int fchkname[5];
#endif
static u_int lkpos[8];
static u_int mcmsg[52];
#if DW2_REGION >= DW2_REGION_US
static u_int mmc_func00[35];
extern u_int mmc_func01[35];
extern u_int mmc_func02[35];
extern u_int Mc2Data[43];
#else
static u_int mmc_func00[27];
extern u_int mmc_func01[27];
extern u_int mmc_func02[27];
extern u_int Mc2Data[38];
#endif
extern u_int musou_loadp[1];
extern u_int dirname[1];
extern u_int sysname[1];
extern u_int iconname[1];
extern u_int filename[1];
#if DW2_REGION >= DW2_REGION_US
extern u_int file2name[1];
#endif
extern u_int iconname_cr[1];
extern u_int dirlistname[1];
#if DW2_REGION >= DW2_REGION_US
static u_int continue_process[1];
static u_int continue_sno[1];
static u_int continue_count[1];
static u_int continue_per[1];
#endif

#if DW2_REGION >= DW2_REGION_US
/* .data 24 B */
u_int fchkname[6] = {
#else
/* .data 20 B */
u_int fchkname[5] = {
#endif
    (u_int)".", (u_int)"..", (u_int)"icon.sys", (u_int)"musou.ico",
#if DW2_REGION >= DW2_REGION_US
    (u_int)"BASLUS-20079XXXXXXXX", (u_int)"BASLUS-20079-2XXXXXX"
#else
    (u_int)"BISLPM-62005XXXXXXXX"
#endif
};
/* .data 32 B */
static u_int lkpos[8] = {
#if DW2_REGION >= DW2_REGION_US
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
/* .data 208 B */
static u_int mcmsg[52] = {
#if DW2_REGION >= DW2_REGION_US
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
#if DW2_REGION >= DW2_REGION_US
/* .data 172 B */
u_int Mc2Data[43] = {
#else
/* .data 152 B */
u_int Mc2Data[38] = {
#endif
    0
};
/* .sdata 4 B */
u_int musou_loadp[1] = {
    0
};
/* .sdata 4 B */
u_int dirname[1] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"/BASLUS-20079XXXXXXXX"
#else
    (u_int)"/BISLPM-62005XXXXXXXX"
#endif
};
/* .sdata 4 B */
u_int sysname[1] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"/BASLUS-20079XXXXXXXX/icon.sys"
#else
    (u_int)"/BISLPM-62005XXXXXXXX/icon.sys"
#endif
};
/* .sdata 4 B */
u_int iconname[1] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"/BASLUS-20079XXXXXXXX/musou.ico"
#else
    (u_int)"/BISLPM-62005XXXXXXXX/musou.ico"
#endif
};
/* .sdata 4 B */
u_int filename[1] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"/BASLUS-20079XXXXXXXX/BASLUS-20079XXXXXXXX"
};
/* .sdata 4 B */
u_int file2name[1] = {
    (u_int)"/BASLUS-20079XXXXXXXX/BASLUS-20079-2XXXXXX"
#else
    (u_int)"/BISLPM-62005XXXXXXXX/BISLPM-62005XXXXXXXX"
#endif
};
/* .sdata 4 B */
u_int iconname_cr[1] = {
    (u_int)"musou.ico"
};
/* .sdata 4 B */
u_int dirlistname[1] = {
#if DW2_REGION >= DW2_REGION_US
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
/* .bss 964 B */
u_char icon_sys[964] __attribute__((section(".bss")));
#if DW2_REGION >= DW2_REGION_US
/* .bss 384 B */
u_char mc_file[384] __attribute__((section(".bss")));
#else
/* .bss 320 B */
u_char mc_file[320] __attribute__((section(".bss")));
#endif
