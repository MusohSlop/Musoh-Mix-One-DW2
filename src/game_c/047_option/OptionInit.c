#include "047_option.h"

typedef struct {
    u32 count;
    int msg;                    /* 0x04 index into omenu, 76 ends a list */
    int font_size, font, x, y;  /* 0x08 */
    u16 type, special;
} OItem;                        /* 0x1c */

typedef struct {
    OItem main;
    OItem sub[7];
} ORow;

typedef struct {
    OItem head;
    ORow row[8];
} OStage;                       /* 0x71c */

typedef struct { int v[9]; } OLs5;      /* 0x24 */
typedef struct { u64 d[0x1a820 / 8]; } OcSave;
typedef struct {
    int active, mode;
    int data[7];
    int counter;
} OptionAnimation;

typedef struct OptionMessage {
    int active, style, packet;
    OptionAnimation animation[2];
    struct OptionMessage *next;
} OptionMessage;

typedef struct {
    int flags;
    OptionMessage *head;
} OptionMessageList;

static __inline__ OptionMessage *OMsgNode(int index)
{
    return ((OptionMessageList *)(ocp + 0x38eec))[index].head;
}

extern OStage ost[8];
extern char *omenu[];
extern OLs5 opedl_xy[16];
extern int cote_msg_xy[8][2];

extern void OptionOcInit(void);
extern void OptionGrpRead(void);
extern void KPutsInitSub(void *, int);
extern void OBackMake(int);
extern void OMsg2Vifgt(int, char *, int, int, int, int, int, int, int, unsigned int);
extern void InpYnReset(void);
extern void KPutsSeatClearFast(void);
extern void KPutsClear(void);
extern void KPutsStandard(void);
extern void OBGMTestKPutsEria(int);
extern void Ls5Make(int, int, int, int, int, int, int, int, int, int, int, int, int);

#define OMSG(item) OMsg2Vifgt(0, omenu[(item)->msg], (item)->font_size, (item)->font, (item)->x, (item)->y, 0, 1, (item)->msg + 97, 114)

void OptionInit(u32 mode)
{
    u32 i, j, k;
    OStage *st;
    OItem *it;
    int fadein;

    OptionOcInit();
    OC(int, OC_ABORT) = 0;
    OptionGrpRead();
    KPutsInitSub(ocp, 3);
    KPutsInitSub(ocp + 160, 5);
    for (i = 0; i < 96; i++)
        OBackMake(i);

    fadein = mode < 2;
    st = ost;
    for (i = 0; i < 8; i++, st++) {
        OMSG(&st->head);
        for (j = 0; j < 8 && (it = &st->row[j].main)->msg != 76; j++) {
            if (i != 0 || it->msg == 8)
                OMSG(it);
            for (k = 0; k < 7; k++) {
                OItem *current = &st->row[j].sub[k];
                if (current->msg == 76)
                    break;
                OMSG(current);
            }
        }
    }

    OMsg2Vifgt(0, omenu[55], 0, 0, 48, 368, 0, 1, 152, 114);
    OMsg2Vifgt(0, omenu[56], 2, 0, 216, 368, 0, 1, 153, 114);
    OMsg2Vifgt(0, omenu[57], 2, 0, 216, 368, 0, 1, 154, 114);
    OMsg2Vifgt(0, omenu[58], 2, 0, 216, 368, 0, 1, 155, 114);
    OMsg2Vifgt(0, omenu[59], 2, 0, 216, 368, 0, 1, 156, 114);
    OMsg2Vifgt(0, omenu[60], 2, 0, 216, 368, 0, 1, 157, 114);
    OMsg2Vifgt(0, omenu[61], 0, 0, 216, 368, 0, 1, 158, 114);
    for (i = 62; i < 73; i++)
        OMsg2Vifgt(0, omenu[i], 1, 2, 112, 86, 0, 1, i + 97, 114);
    OMsg2Vifgt(0, omenu[73], 1, 2, 496, 308, 0, 1, 170, 114);
    OMsg2Vifgt(0, omenu[74], 0, 2, 48, 142, 0, 1, 171, 114);
    OMsg2Vifgt(0, omenu[75], 0, 0, 176, 366, 0, 1, 172, 114);

    InpYnReset();
    KPutsSeatClearFast();
    KPutsClear();
    KPutsStandard();
    OBGMTestKPutsEria(1);
    switch (mode) {
    case 0:
        break;
    case 1:
        OC(int, 0x38d80) = 7;
        OC(int, OC_PAGE) = 7;
        OC(int, 0x38d78) = 7;
        OC(int, OC_TIP) = mode;
        break;
    case 2:
        OC(int, 0x38d80) = 7;
        OC(int, OC_PAGE) = 7;
        OC(int, 0x38d78) = 7;
        OC(int, OC_TIP) = 0;
        break;
    }
    OCommandMsgOnOff(0, OC(int, OC_PAGE), OC(int, OC_TIP), 1, 1);
    OC(OcSave, 0x1a960) = OC(OcSave, 0x140);

    for (i = 0; i < 16; i++) {
        Ls5Make(0, i, 0, opedl_xy[i].v[0], opedl_xy[i].v[1], opedl_xy[i].v[2], opedl_xy[i].v[3],
                opedl_xy[i].v[4], opedl_xy[i].v[5], opedl_xy[i].v[6], opedl_xy[i].v[7], opedl_xy[i].v[8], 128);
        Ls5Make(1, i, 0, opedl_xy[i].v[0], opedl_xy[i].v[1], opedl_xy[i].v[2], opedl_xy[i].v[3],
                opedl_xy[i].v[4], opedl_xy[i].v[5], opedl_xy[i].v[6], opedl_xy[i].v[7], opedl_xy[i].v[8], 128);
    }
    for (; i < 24; i++) {
        int x = cote_msg_xy[i - 16][0];
        int y = cote_msg_xy[i - 16][1];
        Ls5Make(0, i, 0, x - 1, y - 2, x + 85, y - 2, x + 85, y + 14, x - 1, y + 14, 14, 128);
        Ls5Make(1, i, 0, x - 1, y - 2, x + 85, y - 2, x + 85, y + 14, x - 1, y + 14, 14, 128);
    }

    if (fadein || mode != 2) {
        OptionAnimation *fade;

        fade_start(16, 0, 0);
        fade = &OMsgNode(1)->animation[0];
        fade->active = 1;
        fade->mode = 0;
        fade->counter = 0;
        for (;;) {
            int frame = wait_vsync();
            if (OptionAbort())
                break;
            OptionAnimeBackElastic(frame);
            OptionAnimeCommandMsg(frame);
            OC(int, OC_TICKS)++;
            OptionVifTrans(frame);
            if (fade_proc(gVif1Packet[frame], frame))
                break;
        }
    }
}
