#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
/* briefing.c: set_menu_VS (0x2a3870), VS menu labels. Written from the asm (wave6/big2c); font helpers as in
 * the exact set_jr_moji / set_sh_moji. The row counter i is shared by the label, general and clear loops (as in the
 * original: one pseudo, so PRE moves i + 1 up and no loop is strength reduced). */
#define BRI_LAYOUT_ONLY
#include "060_briefing.h"

typedef struct FontSlots {
    int handles[50];
    int used[50];
} FontSlots;

typedef struct BriefingBuf {
    unsigned char pad0[0x3ec0 - BRI_SHIFT + BRI_BASE];
    FontSlots fonts;            /* 0x3ec0 (US 0x3e20) */
    unsigned char pad4050[0x6a18 + BRI_TAIL - (0x4050 - BRI_SHIFT)];
    int text_slots[8];          /* 0x6a18 */
} BriefingBuf;

typedef struct MenuRect {
    short x, y, width, height, main_color, frame_color;
#if DW2_REGION >= DW2_REGION_US
    short size, pitch;          /* US: KWindowMojiSize arguments */
#endif
} MenuRect;

typedef struct Army {
    char pad0[0x258];
    int leader_group;           /* 0x258 */
    char pad25c[0x290 - 0x25c];
} Army;

typedef struct MainVS {
    Army army[2][12];           /* 0x0000 */
    char pad3d80[0x3e90 - 0x3d80];
    unsigned char character;    /* 0x3e90 */
    unsigned char stage;        /* 0x3e91 */
    char pad3e92[6];
    int versus;                 /* 0x3e98 */
} MainVS;

typedef struct GroupDef {
    char pad0[10];
    unsigned char character;    /* 0x0a */
} GroupDef;

typedef struct Group {
    char pad0[0x34];
    unsigned char index;        /* 0x34 */
    char pad35[0x4c - 0x35];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(GroupDef) def;              /* 0x4c */
#else
    GroupDef *def;              /* 0x4c */
#endif
} Group;

extern BriefingBuf *brbuf;
extern MainVS maindata;
extern Group group_info[2][255];
extern const char *chara_name[256];
extern MenuRect bf_menu_VS_xy[6];
extern const char *bf_menu_VS[3];
extern const char *bf_guntaiC[8][2];
extern void KWindowPutType(int);
extern void KWindowSetCentering(int);
extern void KWindowPos(int, int);
extern void KWindowSize(int, int);
#if DW2_REGION >= DW2_REGION_US
extern void KWindowMojiSize(int size, int pitch);
#define VS_LABEL_CENTER 1
/* US: general name 160x28 at 160 right of label rect side+1 */
#define VS_GEN_PUT set_font_moji
#define VS_GEN_RECT(side) bf_menu_VS_xy[side + 1].x + 160, bf_menu_VS_xy[side + 1].y, 160, 28
#if DW2_REGION == DW2_REGION_FR
#define VS_SONKEN "Troupes de Sun Jian\x1b" "F3"
#elif DW2_REGION == DW2_REGION_DE
#define VS_SONKEN "Armee von Sun Jian\x1b" "F3"
#else
#define VS_SONKEN "Sun Jian's \x1b" "F3Forces"
#endif
#else
extern void KWindowMojiSize(int);
#define VS_LABEL_CENTER 0
#define VS_GEN_PUT set_font
#define VS_GEN_RECT(side) side * 160 + 44, 120, 72, 24
#define VS_SONKEN "\x91\xb7\x8c\x98\x1b" "F3\x8c" "R"
#endif
extern int KPuts(const char *);
extern void KPutsPlconClear(int);
extern void g_kWindowCol(int, int);
extern int check_on_game(int, int);
extern void set_seigenjikan(int);

static __inline__ int reserve_font(FontSlots *slots)
{
    int i, result = -1;

    for (i = 0; i < 50; ++i)
        if (!slots->used[i]) {
            result = i;
            slots->used[i] = 1;
            break;
        }
    return result;
}

#if DW2_REGION >= DW2_REGION_US
static __inline__ int set_font(FontSlots *slots, const char *text, int x, int y, int width, int height, int size, int pitch, int center)
#else
static __inline__ int set_font(FontSlots *slots, const char *text, int x, int y, int width, int height, int center)
#endif
{
    int index;
    int *handle;

    if (!*text)
        return -1;
    index = reserve_font(slots);
    if (index < 0)
        return -1;
    KWindowSetCentering(center);
    KWindowPos(x, y);
    KWindowSize(width, height);
#if DW2_REGION >= DW2_REGION_US
    KWindowMojiSize(size, pitch);
#else
    KWindowMojiSize(height);
#endif
    handle = &slots->handles[index];
    *handle = KPuts(text);
    return index;
}

#if DW2_REGION >= DW2_REGION_US
/* US: the general name goes through the g_set_font_moji body (16x28 glyph scaled from the height) */
static __inline__ int set_font_moji(FontSlots *slots, const char *text, int x, int y, int width, int height, int center)
{
    int index;
    int *handle;
    int size = 16 * height / 28;

    if (!*text)
        return -1;
    index = reserve_font(slots);
    if (index < 0)
        return -1;
    KWindowSetCentering(center);
    KWindowPos(x, y);
    KWindowSize(width, height);
    KWindowMojiSize(size, height);
    handle = &slots->handles[index];
    *handle = KPuts(text);
    return index;
}
#endif

static __inline__ int set_font_col(FontSlots *slots, const char *text, const MenuRect *rect, int center)
{
    g_kWindowCol(rect->main_color, rect->frame_color);
#if DW2_REGION >= DW2_REGION_US
    return set_font(slots, text, rect->x, rect->y, rect->width, rect->height, rect->size, rect->pitch, center);
#else
    return set_font(slots, text, rect->x, rect->y, rect->width, rect->height, center);
#endif
}

static __inline__ void clear_font(FontSlots *s, int n)
{
    if ((unsigned)n < 50 && s->used[n] > 0) {
        KPutsPlconClear(s->handles[n]);
        s->used[n] = 0;
    }
}

static __inline__ const char *army_name(int side) {
    int army, stage, chara;
    const char *name;
    stage = maindata.stage;
    chara = maindata.character;
    if (maindata.versus != 1)
        army = side;
    else
        army = side ^ 1;
    name = bf_guntaiC[stage][army];
    if (maindata.versus == 0 && stage < 7 && stage >= 4 && army == 0 && chara == 15)
#if DW2_REGION >= DW2_REGION_US
        return VS_SONKEN;
#else
        name = VS_SONKEN;
#endif
    return name;
}

void set_menu_VS(int on)
{
    int i, side;

    if (on) {
        BRI_PUT_TYPE(2);
        for (i = 0; i < 3; i++)
            brbuf->text_slots[i + 1] = set_font_col(&brbuf->fonts, bf_menu_VS[i], &bf_menu_VS_xy[i], VS_LABEL_CENTER);
        for (side = 0; side < 2; side++) {
            brbuf->text_slots[side+4]=set_font_col(&brbuf->fonts, army_name(side), &bf_menu_VS_xy[3+side], 0);
            if (side == 0)
                g_kWindowCol(15, 5);
            else
                g_kWindowCol(15, 4);
            for (i = 0; i < 12; i++) {
                if (check_on_game(side, i) > 0) {
                    const Army *army = &maindata.army[side][i];
                    int group_id = army->leader_group;

                    if (!(group_info[side] + group_id)->index) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        brbuf->text_slots[side + 6] = VS_GEN_PUT(&brbuf->fonts, chara_name[DW2_REL((group_info[side] + group_id)->def)->character],
#else
                        brbuf->text_slots[side + 6] = VS_GEN_PUT(&brbuf->fonts, chara_name[(group_info[side] + group_id)->def->character],
#endif
                                                         VS_GEN_RECT(side), 1);
                        break;
                    }
                }
            }
        }
        BRI_PUT_TYPE(0);
        set_seigenjikan(0);
        return;
    }
    for (i = 0; i < 3; i++) {
        clear_font(&brbuf->fonts, brbuf->text_slots[i + 1]);
        brbuf->text_slots[i + 1] = -1;
    }
    for (side = 0; side < 2; side++) {
        clear_font(&brbuf->fonts, brbuf->text_slots[side + 4]);
        brbuf->text_slots[side + 4] = -1;
        clear_font(&brbuf->fonts, brbuf->text_slots[side + 6]);
        brbuf->text_slots[side + 6] = -1;
    }
    clear_font(&brbuf->fonts, brbuf->text_slots[0]);
    brbuf->text_slots[0] = -1;
}
