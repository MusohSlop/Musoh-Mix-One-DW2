/* briefing.c: set_menu_VS (0x2a3870), VS menu labels. Written from the asm (wave6/big2c); font helpers as in
 * the exact set_jr_moji / set_sh_moji. */
typedef struct FontSlots {
    int handles[50];
    int used[50];
} FontSlots;

typedef struct BriefingBuf {
    unsigned char pad0[0x3ec0];
    FontSlots fonts;            /* 0x3ec0 */
    unsigned char pad4050[0x6a18 - 0x4050];
    int text_slots[8];          /* 0x6a18 */
} BriefingBuf;

typedef struct MenuRect {
    short x, y, width, height, main_color, frame_color;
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
    GroupDef *def;              /* 0x4c */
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
extern void KWindowMojiSize(int);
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

static __inline__ int set_font(FontSlots *slots, const char *text, int x, int y, int width, int height, int center)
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
    KWindowMojiSize(height);
    handle = &slots->handles[index];
    *handle = KPuts(text);
    return index;
}

static __inline__ int set_font_col(FontSlots *slots, const char *text, const MenuRect *rect, int center)
{
    g_kWindowCol(rect->main_color, rect->frame_color);
    return set_font(slots, text, rect->x, rect->y, rect->width, rect->height, center);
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
        name = "\x91\xb7\x8c\x98\x1b" "F3\x8c" "R";
    return name;
}

void set_menu_VS(int on)
{
    int i, side, j;

    if (on) {
        KWindowPutType(2);
        for (i = 0; i < 3;) {
            const char *label = bf_menu_VS[i];
            const MenuRect *rect = &bf_menu_VS_xy[i];
            int slot = set_font_col(&brbuf->fonts, label, rect, 0);
            int next = i + 1;

            i = next;
            brbuf->text_slots[next] = slot;
        }
        for (side = 0; side < 2; side++) {
            brbuf->text_slots[side+4]=set_font_col(&brbuf->fonts, army_name(side), &bf_menu_VS_xy[3+side], 0);
            if (side == 0)
                g_kWindowCol(15, 5);
            else
                g_kWindowCol(15, 4);
            for (j = 0; j < 12; j++) {
                if (check_on_game(side, j) > 0) {
                    const char *army_row = (const char *)maindata.army
                                          + side * (int)sizeof(maindata.army[0]);
                    const Army *army = (const Army *)(army_row + j * (int)sizeof(Army));
                    int group_id = army->leader_group;
                    char *group_row = (char *)group_info + side * (int)sizeof(group_info[0]);
                    Group *group = (Group *)(group_row + group_id * (int)sizeof(Group));
                    if (!group->index) {
                        brbuf->text_slots[side + 6] = set_font(&brbuf->fonts, chara_name[group->def->character],
                                                         side * 160 + 44, 120, 72, 24, 1);
                        break;
                    }
                }
            }
        }
        KWindowPutType(0);
        set_seigenjikan(0);
        return;
    }
    for (i = 1; i < 4; i++) {
        clear_font(&brbuf->fonts, brbuf->text_slots[i]);
        brbuf->text_slots[i] = -1;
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
