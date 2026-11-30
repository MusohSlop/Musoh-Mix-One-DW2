#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
typedef struct {
    unsigned short x, y;        /* 0x00 */
    char pad04[4];
    unsigned short power;       /* 0x08 */
    char pad0a[2];
    unsigned char kind;         /* 0x0c */
    unsigned char type;         /* 0x0d */
    char pad0e[2];
    unsigned char state;        /* 0x10 */
    char pad11;
    unsigned char flag;         /* 0x12 */
    char pad13[13];
} GroupDef;
typedef struct {
    char pad0[15828];
    unsigned char kind;         /* 0x3dd4 */
    char pad1[3];
    unsigned char type;         /* 0x3dd8 */
    char pad2[3];
    unsigned short power;       /* 0x3ddc */
    char pad3[90];
    unsigned char player;       /* 0x3e38 */
} MainData;
extern MainData maindata;
extern GroupDef group_def_data[];
void init_player_for_algo(unsigned char *out)
{
    float pos[2];
    pos[0] = (group_def_data + maindata.player)->x * 100.0f;
    pos[1] = (group_def_data + maindata.player)->y * 100.0f;
    /* (CPU STATS: 0x21d114, 0x21d130, 0x21d140, the player's own values are not stored over the officer's;
       CPU GUARDS: 0x21d14c) */
    if (!MOD_ON(CPU_STATS)) (group_def_data + maindata.player)->kind = maindata.kind;
    if (!MOD_ON(CPU_STATS)) (group_def_data + maindata.player)->type = maindata.type;
    if (!MOD_ON(CPU_STATS)) (group_def_data + maindata.player)->power = maindata.power;
    if (!MOD_ON(CPU_GUARDS)) (group_def_data + maindata.player)->flag = 0;
    (group_def_data + maindata.player)->state = 0;
    out[0] = (int)pos[0] / 5000;
    out[1] = (int)pos[1] / 5000;
}
