#include "047_option.h"
#if DW2_REGION == DW2_REGION_FR
#define OC_INIT_X(us, fr, de) (fr)   /* FR/DE: other message x positions */
#elif DW2_REGION == DW2_REGION_DE
#define OC_INIT_X(us, fr, de) (de)
#else
#define OC_INIT_X(us, fr, de) (us)
#endif
#if DW2_REGION >= DW2_REGION_EU
#define OC_INIT_Y(us, eu) (eu)   /* option screen message positions (PAL screen) */
#else
#define OC_INIT_Y(us, eu) (us)
#endif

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

enum {
    OPTION_INIT_MAIN = 0,
    OPTION_INIT_OPENING_RETURN = 1,
    OPTION_INIT_EDITED_OPENING_RETURN = 2,
    OPENING_MENU = 7,
    OPTION_MENU_COUNT = 8,
    OPTION_MENU_END = 76,
    OPTION_LINE_SHAPES = 16,
    OPTION_LINE_COUNT = 24,
    OPTION_MESSAGE_COUNT = OC_PACKETS
};

typedef struct {
    int x0, y0, x1, y1, x2, y2, x3, y3;
    int color;
} OptionLineShape;

typedef struct {
    int x, y;
} OptionLinePosition;

typedef struct {
    u64 words[18];
} OptionMessagePacket;

typedef struct {
    OptionMessagePacket message[OPTION_MESSAGE_COUNT];
} OptionMessageBank;

typedef struct {
    u8 environment[2][0xa0];
    OptionMessageBank bank[2];
} OptionPacketWork;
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
    return ((OptionMessageList *)(ocp+OC_OFS(0x38eec + OC_GROW)))[index].head;
}

extern OStage ost[OPTION_MENU_COUNT];
extern char *omenu[];
extern OptionLineShape opedl_xy[OPTION_LINE_SHAPES];
extern OptionLinePosition cote_msg_xy[OPTION_LINE_COUNT - OPTION_LINE_SHAPES];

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
extern void Ls5Make(int, unsigned int, int, int, int, int, int, int, int, int, int, int, int);

#if DW2_PLATFORM == DW2_PLATFORM_PC
#include "pc_option_rows.h"     /* the PC build's rows on the GAME OPTIONS page: resolution, frame rate, screen, vsync */
#define OMSG_TEXT(m) PcOptionText(m)
#else
#define OMSG_TEXT(m) omenu[m]
#endif
#define OMSG(item) OMsg2Vifgt(0, OMSG_TEXT((item)->msg), (item)->font_size, (item)->font, (item)->x, (item)->y, 0, 1, (item)->msg + 97, OC_POOL_SPLIT)

void OptionInit(u32 mode)
{
    u32 i, j, k;
    OStage *st;

    OptionOcInit();
    OC(int, OC_ABORT) = 0;
    OptionGrpRead();
    KPutsInitSub(ocp, 3);
    KPutsInitSub(ocp + 160, 5);
    for (i = 0; i < 96; i++)
        OBackMake(i);
#if DW2_PLATFORM == DW2_PLATFORM_PC
    PcOptionSetup();
#endif

    st = ost;
    for (i = 0; i < OPTION_MENU_COUNT; i++, st++) {
        OMSG(&st->head);
        for (j = 0; j < 8; j++) {
            OItem *item = &st->row[j].main;

            if (item->msg == OPTION_MENU_END)
                break;
            if (i != 0 || item->msg == 8)
                OMSG(item);
            for (k = 0; k < 7; k++) {
                OItem *current = &st->row[j].sub[k];
                if (current->msg == OPTION_MENU_END)
                    break;
                OMSG(current);
            }
        }
    }

#if DW2_PLATFORM == DW2_PLATFORM_PC
    PcOptionBuilt();
#endif
    OMsg2Vifgt(0, omenu[55], 0, 0, 48, OC_INIT_Y(368, 400), 0, 1, 152, OC_POOL_SPLIT);
    OMsg2Vifgt(0, omenu[56], 2, 0, 216, 368, 0, 1, 153, OC_POOL_SPLIT);
    OMsg2Vifgt(0, omenu[57], 2, 0, 216, 368, 0, 1, 154, OC_POOL_SPLIT);
    OMsg2Vifgt(0, omenu[58], 2, 0, 216, 368, 0, 1, 155, OC_POOL_SPLIT);
    OMsg2Vifgt(0, omenu[59], 2, 0, 216, 368, 0, 1, 156, OC_POOL_SPLIT);
    OMsg2Vifgt(0, omenu[60], 2, 0, 216, 368, 0, 1, 157, OC_POOL_SPLIT);
    OMsg2Vifgt(0, omenu[61], 0, 0, 216, 368, 0, 1, 158, OC_POOL_SPLIT);
    for (i = 62; i < 73; i++)
        OMsg2Vifgt(0, omenu[i], 1, 2, 112, OC_INIT_Y(86, 106), 0, 1, i + 97, OC_POOL_SPLIT);
    OMsg2Vifgt(0, omenu[73], 1, 2, OC_INIT_X(496, 510, 482), OC_INIT_Y(308, 328), 0, 1, 170, OC_POOL_SPLIT);
    OMsg2Vifgt(0, omenu[74], 0, 2, OC_INIT_X(48, 38, 98), OC_INIT_Y(142, 162), 0, 1, 171, OC_POOL_SPLIT);
    OMsg2Vifgt(0, omenu[75], 0, 0, OC_INIT_X(OC_INIT_Y(176, 120), 80, 146), OC_INIT_Y(366, 386), 0, 1, 172, OC_POOL_SPLIT);

    InpYnReset();
    KPutsSeatClearFast();
    KPutsClear();
    KPutsStandard();
    OBGMTestKPutsEria(1);
    switch (mode) {
    case OPTION_INIT_MAIN:
        break;
    case OPTION_INIT_OPENING_RETURN:
        OC(int, 0x38d80) = OPENING_MENU;
        OC(int, OC_PAGE) = OPENING_MENU;
        OC(int, 0x38d78) = OPENING_MENU;
        OC(int, OC_TIP) = mode;
        break;
    case OPTION_INIT_EDITED_OPENING_RETURN:
        OC(int, 0x38d80) = OPENING_MENU;
        OC(int, OC_PAGE) = OPENING_MENU;
        OC(int, 0x38d78) = OPENING_MENU;
        OC(int, OC_TIP) = 0;
        break;
    }
#if DW2_PLATFORM == DW2_PLATFORM_PC
    PcOptionResume();
#endif
    OCommandMsgOnOff(0, OC(int, OC_PAGE), OC(int, OC_TIP), 1, 1);
    {
        OptionPacketWork *packets = (OptionPacketWork *)ocp;

        packets->bank[1] = packets->bank[0];
    }

    for (i = 0; i < OPTION_LINE_SHAPES; i++) {
        Ls5Make(0, i, 0, opedl_xy[i].x0, opedl_xy[i].y0, opedl_xy[i].x1, opedl_xy[i].y1,
                opedl_xy[i].x2, opedl_xy[i].y2, opedl_xy[i].x3, opedl_xy[i].y3,
                opedl_xy[i].color, 128);
        Ls5Make(1, i, 0, opedl_xy[i].x0, opedl_xy[i].y0, opedl_xy[i].x1, opedl_xy[i].y1,
                opedl_xy[i].x2, opedl_xy[i].y2, opedl_xy[i].x3, opedl_xy[i].y3,
                opedl_xy[i].color, 128);
    }
    for (; i < OPTION_LINE_COUNT; i++) {
        int x = cote_msg_xy[i - OPTION_LINE_SHAPES].x;
        int y = cote_msg_xy[i - OPTION_LINE_SHAPES].y;
        Ls5Make(0, i, 0, x - 1, y - 2, x + OC_INIT_X(85, 97, 133), y - 2, x + OC_INIT_X(85, 97, 133), y + 14, x - 1, y + 14, 14, 128);
        Ls5Make(1, i, 0, x - 1, y - 2, x + OC_INIT_X(85, 97, 133), y - 2, x + OC_INIT_X(85, 97, 133), y + 14, x - 1, y + 14, 14, 128);
    }

    switch (mode) {
    case OPTION_INIT_MAIN:
    case OPTION_INIT_OPENING_RETURN:
        break;
    case OPTION_INIT_EDITED_OPENING_RETURN:
        return;
    }
    {
        OptionAnimation *fade;

        fade_start(OC_FR(16), 0, 0);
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
