/* US-only (SLUS_200.79 0x21cf70): the Japanese build has no load_player_for_algo. */
#include "region.h"

#if DW2_REGION >= DW2_REGION_US
typedef struct {
    short power;                /* 0x00 */
    unsigned char kind;         /* 0x02 */
    unsigned char type;         /* 0x03 */
    unsigned char pad[44];
} PlayerStat;
typedef struct {
    unsigned char pad0[0x11e10];
    PlayerStat player;          /* 0x11e10 */
    unsigned char pad1[0x12c10 - 0x11e40];
} SaveBlock;
typedef struct {
    SaveBlock musou;            /* 0x00000 */
    SaveBlock free;             /* 0x12c10 */
} GameFlowStatus2;
typedef struct {
    unsigned char pad0[0x17b0];
    PlayerStat player[2];       /* 0x17b0 */
} GameStatus;
typedef struct {
    unsigned short x, y;        /* 0x00 */
    char pad04[4];
    unsigned short power;       /* 0x08 */
    char pad0a[2];
    unsigned char kind;         /* 0x0c */
    unsigned char type;         /* 0x0d */
    char pad0e[18];
} GroupDef;
typedef struct {
    char pad0[0x3dd4];
    int kind;                   /* 0x3dd4 */
    int type;                   /* 0x3dd8 */
    int power;                  /* 0x3ddc */
    char pad1[0x3e38 - 0x3de0];
    unsigned char player;       /* 0x3e38 */
    char pad2[0x3e90 - 0x3e39];
    unsigned char player_no;    /* 0x3e90 */
    char pad3[3];
    int mode;                   /* 0x3e94 */
    char pad4[4];
    unsigned short suspend;     /* 0x3e9c */
} MainData;
extern MainData maindata;
extern GameStatus gstatus;
extern GameFlowStatus2 gstatus2;
extern GroupDef group_def_data[];

void load_player_for_algo(void)
{
    SaveBlock *save;

    if (maindata.suspend == 0)
        return;
    if (maindata.mode == 7)
        save = &gstatus2.free;
    else
        save = &gstatus2.musou;
    maindata.kind = (group_def_data + maindata.player)->kind - save->player.kind + gstatus.player[maindata.player_no].kind;
    maindata.type = (group_def_data + maindata.player)->type - save->player.type + gstatus.player[maindata.player_no].type;
    maindata.power = (group_def_data + maindata.player)->power - save->player.power + gstatus.player[maindata.player_no].power;
#if DW2_REGION >= DW2_REGION_EU
    /* EU clamps the restored values */
    maindata.kind = maindata.kind > 255 ? 255 : maindata.kind;
    maindata.type = maindata.type > 255 ? 255 : maindata.type;
    maindata.power = maindata.power > 400 ? 400 : maindata.power;
#endif
    (group_def_data + maindata.player)->kind = maindata.kind;
    (group_def_data + maindata.player)->type = maindata.type;
    (group_def_data + maindata.player)->power = maindata.power;
}
#endif
