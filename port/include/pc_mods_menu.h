/* pc_mods_menu.h: the MODIFICATIONS screen of the option menu (PC build only).

   Included at the end of pc_option_rows.h, so in src/game_c/047_option/OptionInit.c: it uses that file's views of
   the option table and work area, and the game's own parts of the option screen.

   OPTION        MODIFICATIONS   the ninth row of the main menu (pc_option_rows.h, PcoMainPage; the table has
                                 eight: 047_option.h, OC_PAGE_PTR)

   The screen is built the way the game builds RECORDS (OptionRecordsInit, OptionRecordCommonPut,
   OptionRecordInput, OptionRecordEnd): the row's label flies to the title's place while the other rows fade, a
   band comes up behind a list of text windows, the green arrows stand beside what the directional button
   changes, PUSH O TO EXIT stands below and the help line runs under it. What is its own:

     * the list is longer than the screen (PCM_VISIBLE rows of it are up; it moves a row at a time), in five
       categories (the first line; left and right change it while the cursor is on it, L1 and R1 anywhere);
     * a row is a modification (pc_mods_text.h, written by tools/pc_port/mods_table.py): its name, and OFF/ON or
       the name of a list's choice; left, right and the confirm button change it at once, with no restart: the
       value is a word the game's code reads where the modification applies (pc_mods.h, port/src/mods.c);
     * the cursor is the option screen's, put beside the row (OptionCsr1Put.c, PcOptionCsr1At). */
#ifndef PC_MODS_MENU_H
#define PC_MODS_MENU_H
#include "pc_mods.h"
#include "pc_mods_text.h"

extern char *chara_name[256];
extern volatile u64 pad_tr, pad_rp;
extern void dw2_mods_save(void), dw2_mods_changed(int id);
extern void KPutsStandard(void), KWindowSize(int, int), KWindowPos(int, int), KWindowSetCentering(int);
extern void KWindowMojiSize(OC_MOJI_PARAMS), KWindowBCol(int), KPutsPlconClear(int), KPutsPlMozaikuOnOff(int, int);
extern void KPutsPlAnimeSet(int, int, int), KPutsSeatNoClear(int), KPutsClear(void);
extern int KPuts(const char *), KPutsSeatXYWHT(int, int, int, int, int), KPutsLoop(char *), KPutsLoopChk(void), KPutsLoopClear(void);
extern void OptionAdviceStandard(void), OptionCsr1Put(int, int), OptionCsr23Put(int, int), OptionCsr23FreePut(int, int, int, int, int);
extern void PcOptionCsr1At(int frame, int enabled, int x, int y);
extern void OptionSetAnimeCommandFade(int, int, int, int), OCommandMsgSetAnime(int, int, int, int, int, int, int);
extern void OCommandMsgSetPos(int, int, int, int, int), OptionAnimeBackElastic(int), OptionAnimeCommandMsg(int);
extern void OptionVifTrans(int), KPutsVifTrans(void), kSndWrapFlush(int), OSeMove(void), OSeMaru(void), OSeBatsu(void);
extern int wait_vsync(void);

/* the pad's buttons as the option screen reads them (pad_tr: pressed this frame; pad_rp: with repeat) */
enum { PCM_UP = 0x10, PCM_RIGHT = 0x20, PCM_DOWN = 0x40, PCM_LEFT = 0x80, PCM_L2 = 0x100, PCM_R2 = 0x200, PCM_L1 = 0x400,
       PCM_R1 = 0x800, PCM_CIRCLE = 0x2000, PCM_CROSS = 0x4000 };
#if DW2_REGION >= DW2_REGION_US
#define PCM_CANCEL PCM_CIRCLE          /* (the US release and the ones made from it: cross confirms) */
#define PCM_CONFIRM PCM_CROSS
#else
#define PCM_CANCEL PCM_CROSS
#define PCM_CONFIRM PCM_CIRCLE
#endif

/* the places (the screen's lines; a PAL release has 512 of them), as RECORDS has its own */
enum { PCM_VISIBLE = 9 };
#if DW2_REGION >= DW2_REGION_EU
enum { PCM_Y0 = 104, PCM_STEP = 31, PCM_SEAT_Y = 104, PCM_SEAT_H = 286, PCM_SEAT_T = 26, PCM_EXIT_Y = 408, PCM_CAT_Y = 66 };
#else
enum { PCM_Y0 = 96, PCM_STEP = 28, PCM_SEAT_Y = 96, PCM_SEAT_H = 264, PCM_SEAT_T = 32, PCM_EXIT_Y = 376, PCM_CAT_Y = 60 };
#endif
#if DW2_REGION == DW2_REGION_FR
enum { PCM_EXIT_X = 104 };
#elif DW2_REGION == DW2_REGION_DE
enum { PCM_EXIT_X = 182 };
#elif DW2_REGION >= DW2_REGION_EU
enum { PCM_EXIT_X = 152 };
#else
enum { PCM_EXIT_X = 206 };
#endif
#if DW2_REGION >= DW2_REGION_US
enum { PCM_LABEL_X = 64, PCM_VALUE_X = 404, PCM_GLYPH = 12, PCM_GLYPH_H = 24 };
#define PCM_MOJI() KWindowMojiSize(PCM_GLYPH, PCM_GLYPH_H)
#define PCM_CAT_MOJI() KWindowMojiSize(14, 24)
#else
enum { PCM_LABEL_X = 56, PCM_VALUE_X = 404, PCM_GLYPH = 16, PCM_GLYPH_H = 16 };
#define PCM_MOJI() KWindowMojiSize(PCM_GLYPH)
#define PCM_CAT_MOJI() KWindowMojiSize(20)
#endif
/* the category's name stands on a line of its own under the title, in the middle (the title is as long as the
   line in some languages), with the arrows beside it */
enum { PCM_CAT_X = 160, PCM_CAT_W = 320, PCM_ARROW_X = 176, PCM_ARROW_Y = PCM_CAT_Y + 8, PCM_ARROW_W = 280 };

static int pcm_cat, pcm_sel = -1, pcm_top;      /* the category; the row of it the cursor is on (-1: the category line) */
static int pcm_rows[PCM_ROWS], pcm_n;           /* the category's rows, as indices of pcm_row */
static int pcm_text[PCM_VISIBLE][2], pcm_cat_text, pcm_seat;
static int pcm_width[PCM_VISIBLE];              /* a row's value as it is written now: how wide */
static int pcm_redraw;                          /* 2: take the texts down; 1: put them up (a frame later, as RECORDS does) */
static int pcm_helped;                          /* the help line that runs: 1 + row index, -1 the category's, 0 none */

static void PcmCollect(void)
{
    int r;
    pcm_n = 0;
    for (r = 0; r < PCM_ROWS; r++)
        if (pcm_row[r].category == pcm_cat)
            pcm_rows[pcm_n++] = r;
}

/* how many values a row has (0 is off), and the stored value of each: a switch 0 or 1; a list's choice k (from
   1) is the number the game takes plus 1, PLAY AS the character's own number (28 on) */
static int PcmCount(const PcmRow *r)
{
    switch (r->list) {
    case PCM_LIST_WEATHER: return 1 + (int)(sizeof pcm_weather / sizeof pcm_weather[0]);
    case PCM_LIST_NPC: return 1 + PCM_NPC_LAST - PCM_NPC_FIRST + 1;
    case PCM_LIST_GUARD_MODEL: return 1 + (int)(sizeof pcm_guard_model / sizeof pcm_guard_model[0]);
    case PCM_LIST_GUARD_MOTION: return 1 + (int)(sizeof pcm_guard_motion / sizeof pcm_guard_motion[0]);
    }
    return 2;
}

static const PcmChoice *PcmList(const PcmRow *r)
{
    return r->list == PCM_LIST_WEATHER ? pcm_weather : r->list == PCM_LIST_GUARD_MODEL ? pcm_guard_model :
           r->list == PCM_LIST_GUARD_MOTION ? pcm_guard_motion : 0;
}

static int PcmStored(const PcmRow *r, int k)
{
    if (!k || r->list == PCM_LIST_NONE)
        return k;
    if (r->list == PCM_LIST_NPC)
        return PCM_NPC_FIRST + k - 1;
    return PcmList(r)[k - 1].value + 1;
}

static int PcmChoiceOf(const PcmRow *r)
{
    int v = dw2_mods[r->id], n = PcmCount(r), k;
    for (k = 0; k < n; k++)
        if (PcmStored(r, k) == v)
            return k;
    return 0;
}

static void PcmAppend(char *out, int *n, int size, const char *s)
{
    while (*s && *n < size - 1)
        out[(*n)++] = *s++;
    out[*n] = 0;
}

/* a row's value as text: OFF, ON, or the choice's name (a character's is the game's own) */
static void PcmValueText(const PcmRow *r, int k, char *out, int size)
{
    int n = 0;
    PcmAppend(out, &n, size, k ? "\033FA" : "\033FB");
    if (!k) {
        PcmAppend(out, &n, size, PCM_OFF);
    } else if (r->list == PCM_LIST_NONE) {
        PcmAppend(out, &n, size, PCM_ON);
    } else if (r->list == PCM_LIST_NPC) {
        int id = PcmStored(r, k), d;
        PcmAppend(out, &n, size, chara_name[id]);
        if (id >= 0x80) {               /* the troops share their names: the number tells them apart */
#if DW2_REGION == DW2_REGION_JP
            char num[] = "\201\100\202\117\202\117\202\117";    /* a full-width space and three full-width digits */
            for (d = 0; d < 3; d++)
                num[3 + 2 * d] = (char)(0x4f + (id / (d == 0 ? 100 : d == 1 ? 10 : 1)) % 10);
#else
            char num[] = " 000";
            for (d = 0; d < 3; d++)
                num[1 + d] = (char)('0' + (id / (d == 0 ? 100 : d == 1 ? 10 : 1)) % 10);
#endif
            PcmAppend(out, &n, size, num);
        }
    } else {
        const PcmChoice *c = &PcmList(r)[k - 1];
        PcmAppend(out, &n, size, c->chara >= 0 ? chara_name[c->chara] : c->name);
    }
}

static void PcmWindow(int x, int y, int w)
{
    KPutsStandard();
    KWindowSize(w, PCM_GLYPH_H + 4);
    KWindowPos(x, y);
    KWindowSetCentering(0);
    PCM_MOJI();
}

static void PcmDropTexts(void)
{
    int i, j;
    for (i = 0; i < PCM_VISIBLE; i++)
        for (j = 0; j < 2; j++) {
            KPutsPlconClear(pcm_text[i][j]);
            pcm_text[i][j] = OC_NO_TEXT;
        }
    KPutsPlconClear(pcm_cat_text);
    pcm_cat_text = OC_NO_TEXT;
}

static void PcmPutValue(int i)
{
    char line[96];
    const PcmRow *r = &pcm_row[pcm_rows[pcm_top + i]];
    KPutsPlconClear(pcm_text[i][1]);
    PcmValueText(r, PcmChoiceOf(r), line, sizeof line);
    PcmWindow(PCM_VALUE_X, PCM_Y0 + i * PCM_STEP, 640 - PCM_VALUE_X);
    pcm_text[i][1] = KPuts(line);
    {   /* (after the colour's three bytes; a Japanese sign is two bytes and one place) */
        int len = 0;
        while (line[3 + len])
            len++;
#if DW2_REGION == DW2_REGION_JP
        len /= 2;
#endif
        pcm_width[i] = len * PCM_GLYPH;
    }
}

static void PcmPutTexts(int appear)
{
    int i;
    PcmDropTexts();
    KPutsStandard();
    KWindowSize(PCM_CAT_W, PCM_GLYPH_H + 4);
    KWindowPos(PCM_CAT_X, PCM_CAT_Y);
    KWindowSetCentering(1);
    PCM_CAT_MOJI();
    pcm_cat_text = KPuts(pcm_category[pcm_cat]);
    KPutsPlMozaikuOnOff(pcm_cat_text, 1);
    for (i = 0; i < PCM_VISIBLE && pcm_top + i < pcm_n; i++) {
        char line[96];
        int n = 0;
        PcmAppend(line, &n, sizeof line, "\033FF");
        PcmAppend(line, &n, sizeof line, pcm_row[pcm_rows[pcm_top + i]].label);
        PcmWindow(PCM_LABEL_X, PCM_Y0 + i * PCM_STEP, PCM_VALUE_X - PCM_LABEL_X);
        pcm_text[i][0] = KPuts(line);
        PcmPutValue(i);
        if (appear) {
            KPutsPlAnimeSet(pcm_text[i][0], 1, 2 * i + OC_FR(16));
            KPutsPlAnimeSet(pcm_text[i][1], 1, 2 * i + 1 + OC_FR(16));
        } else {
            KPutsPlMozaikuOnOff(pcm_text[i][0], 1);
            KPutsPlMozaikuOnOff(pcm_text[i][1], 1);
        }
    }
}

static void PcmCategory(int step)
{
    pcm_cat = (pcm_cat + PCM_CATEGORIES + step) % PCM_CATEGORIES;
    PcmCollect();
    pcm_top = 0;
    if (pcm_sel >= pcm_n)
        pcm_sel = pcm_n - 1;
    pcm_redraw = 2;
    OSeMove();
}

static void PcmChange(int step)
{
    const PcmRow *r = &pcm_row[pcm_rows[pcm_sel]];
    int n = PcmCount(r), k = PcmChoiceOf(r);
    k = ((k + step) % n + n) % n;
    dw2_mods[r->id] = PcmStored(r, k);
    if (r->id == MOD_WIDESCREEN && PcoHost()) {
        /* WIDESCREEN is the host's own wide picture (GRAPHICS, ASPECT RATIO): on is 16:9, off 4:3. A host that
           cannot draw wide keeps 4:3, and the row says so. */
        dw2_host->set_setting(DW2_OPT_ASPECT, dw2_mods[r->id] ? 1 : 0);
        dw2_mods[r->id] = dw2_host->setting(DW2_OPT_ASPECT) != 0;
    }
    dw2_mods_changed(r->id);
    PcmPutValue(pcm_sel - pcm_top);
    KPutsPlMozaikuOnOff(pcm_text[pcm_sel - pcm_top][1], 1);
    OSeMove();
}

/* the help line: the row's, or the category line's */
static void PcmHelp(void)
{
    int want = pcm_sel < 0 ? -1 : 1 + pcm_rows[pcm_sel];
    if (want == pcm_helped && KPutsLoopChk())
        return;
    OptionAdviceStandard();
    KPutsLoop((char *)(pcm_sel < 0 ? PCM_CATEGORY_HELP : pcm_row[pcm_rows[pcm_sel]].help));
    pcm_helped = want;
}

/* a message of the option screen's (the title, PUSH O TO EXIT): drawn opaque, as RECORDS draws its own */
static void PcmMessage(int frame, int id, int x, int y, int kind)
{
    OptionMessage *m;
    PcoList(id)->flags = 1;
    OCommandMsgSetPos(frame, id, x, y, kind);
    for (m = PcoList(id)->head; m; m = m->next) {
        u8 *p = PcoPacket(frame, m->packet);
        int k;
        *(u64 *)(p + 40) = 796;
        for (k = 0; k < 4; k++) {
            u64 *rgba = (u64 *)(p + 48 + 24 * k);
            *rgba = (*rgba & 0xffffffff00ffffffULL) | (128ULL << 24);
        }
    }
}

static int PcmRowY(void)
{
    extern int *PcOptionModsItem(void);      /* pc_option_rows.h: the row's x and y in the main menu, as shown */
    return PcOptionModsItem()[1];
}

static void PcmDraw(int frame)
{
    int id = PCO_MODS_TEXT + 97;
    OCommandMsgOnOff(frame, 0, OC(int, OC_TIP), 0, 1);      /* the main menu's rows stay away */
    PcmMessage(frame, id, 16, 20, 2);
    PcmMessage(frame, 61 + 97, PCM_EXIT_X, PCM_EXIT_Y, 0);  /* PUSH O TO EXIT (the table's own text) */
    if (pcm_sel < 0) {
        PcOptionCsr1At(frame, 0, 0, 0);
        OptionCsr23FreePut(frame, 1, PCM_ARROW_X, PCM_ARROW_Y, PCM_ARROW_W);
    } else {
        int y = PCM_Y0 + (pcm_sel - pcm_top) * PCM_STEP;
        PcOptionCsr1At(frame, 1, PCM_LABEL_X, y + 2);
        OptionCsr23FreePut(frame, 1, PCM_VALUE_X - 26, y + 8, pcm_width[pcm_sel - pcm_top] + 34);
    }
}

static void PcmSpin(int frame)
{
    OptionAnimeBackElastic(frame);
    OptionAnimeCommandMsg(frame);
    OC(int, OC_TICKS)++;
    OptionVifTrans(frame);
    KPutsVifTrans();
    kSndWrapFlush(1);
}

static int PcmInput(void)
{
    u64 tr = pad_tr, rp = pad_rp;
    if (tr & PCM_CANCEL) {
        OSeBatsu();
        return 1;
    }
    if (tr & PCM_L1) { PcmCategory(-1); return 0; }
    if (tr & PCM_R1) { PcmCategory(1); return 0; }
    if (rp & PCM_UP) {
        if (pcm_sel >= 0) {
            pcm_sel--;
            if (pcm_sel >= 0 && pcm_sel < pcm_top) { pcm_top = pcm_sel; pcm_redraw = 2; }
        } else {                                /* from the category line round to the last row */
            pcm_sel = pcm_n - 1;
            if (pcm_sel >= pcm_top + PCM_VISIBLE) { pcm_top = pcm_sel - PCM_VISIBLE + 1; pcm_redraw = 2; }
        }
        OSeMove();
        return 0;
    }
    if (rp & PCM_DOWN) {
        if (pcm_sel + 1 < pcm_n) {
            pcm_sel++;
            if (pcm_sel >= pcm_top + PCM_VISIBLE) { pcm_top = pcm_sel - PCM_VISIBLE + 1; pcm_redraw = 2; }
        } else {
            pcm_sel = -1;
            if (pcm_top) { pcm_top = 0; pcm_redraw = 2; }
        }
        OSeMove();
        return 0;
    }
    if (pcm_sel < 0) {
        if (rp & PCM_LEFT) PcmCategory(-1);
        else if (rp & PCM_RIGHT) PcmCategory(1);
        return 0;
    }
    if (rp & PCM_LEFT) PcmChange(-1);
    else if ((rp & PCM_RIGHT) || (tr & PCM_CONFIRM)) PcmChange(1);
    else if (tr & PCM_L2) PcmChange(-10);
    else if (tr & PCM_R2) PcmChange(10);
    return 0;
}

/* the row was confirmed: the screen, until it is left */
static void PcModsLoop(int frame)
{
    int id = PCO_MODS_TEXT + 97, i, first, x = PcOptionModsItem()[0], y = PcmRowY(), done = 0;
    for (i = 0; i < PCM_VISIBLE; i++)
        pcm_text[i][0] = pcm_text[i][1] = OC_NO_TEXT;
    pcm_cat_text = OC_NO_TEXT;
    pcm_helped = 0;
    pcm_redraw = 0;
    dw2_mods[MOD_WIDESCREEN] = PcoHost() && dw2_host->setting(DW2_OPT_ASPECT) != 0;
    PcmCollect();
    if (pcm_sel >= pcm_n)
        pcm_sel = pcm_n - 1;
    OptionCsr1Put(frame, 0);
    OptionCsr23Put(frame, 0);
    OptionAdviceOnOff(frame, 0, 65535);
    OptionSetAnimeCommandFade(frame, 1, 0, id);
    OCommandMsgSetAnime(frame, id, 4, x, y, 16, 20);
    PcmPutTexts(1);
    KWindowBCol(4);
    pcm_seat = KPutsSeatXYWHT(0, PCM_SEAT_Y, 640, PCM_SEAT_H, PCM_SEAT_T);
    KWindowBCol(0);
    for (first = 1; PcoList(id)->head && PcoList(id)->head->animation[1].active; first = 0) {
        if (!first) {
            frame = wait_vsync();
            if (OptionAbort())
                break;
        }
        PcmSpin(frame);
    }
    while (!done) {
        frame = wait_vsync();
        if (OptionAbort())
            break;
        PcmDraw(frame);
        PcmHelp();
        if (pcm_redraw == 2) {
            PcmDropTexts();
            pcm_redraw = 1;
        } else if (pcm_redraw == 1) {
            PcmPutTexts(0);
            pcm_redraw = 0;
        } else {
            done = PcmInput();
        }
        PcmSpin(frame);
    }
    dw2_mods_save();
    /* down again, as RECORDS goes */
    frame = wait_vsync();
    OptionCsr23FreePut(frame, 0, PCM_ARROW_X, PCM_ARROW_Y, PCM_ARROW_W);
    PcOptionCsr1At(frame, 0, 0, 0);
    if (KPutsLoopChk())
        KPutsLoopClear();
    PcoList(61 + 97)->flags = 0;
    for (i = 0; i < PCM_VISIBLE; i++) {
        int j;
        for (j = 0; j < 2; j++) {
            KPutsPlAnimeSet(pcm_text[i][j], 2, 2 * i + j + OC_FR(16));
            KPutsPlAnimeSet(pcm_text[i][j], 3, 2 * i + j + OC_FR(16));
            pcm_text[i][j] = OC_NO_TEXT;
        }
    }
    KPutsPlconClear(pcm_cat_text);
    pcm_cat_text = OC_NO_TEXT;
    KPutsSeatNoClear(pcm_seat);
    OptionSetAnimeCommandFade(frame, 2, 0, id);
    OCommandMsgSetAnime(frame, id, 3, 16, 20, x - 1, y - 1);
    for (first = 1; PcoList(id)->head && PcoList(id)->head->animation[1].active; first = 0) {
        if (!first) {
            frame = wait_vsync();
            if (OptionAbort())
                break;
        }
        PcmSpin(frame);
    }
    KPutsClear();
    KPutsStandard();
    OC(int, OC_PREV_PAGE) = 8;                  /* (the main menu's help line starts again) */
    OC(int, 0x38d78) = 0;                       /* previous page, page, next page: the main menu, and nothing pending */
    OC(int, OC_PAGE) = 0;
    OC(int, 0x38d80) = 0;
}
#endif
