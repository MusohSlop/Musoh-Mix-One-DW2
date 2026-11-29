/* pc_option_rows.h: the PC build's rows on the pages of the option screen (PC build only).

   Included by src/game_c/047_option/OptionInit.c under DW2_PLATFORM_PC, after that file's own declarations
   (OItem, ORow, OStage, OptionMessage, OptionMessageList, ost, omenu, OMsg2Vifgt). The option screen is a table
   (ost: eight pages of up to eight rows, each row a label and up to seven choices) that the game's own code
   draws, moves, fades and reads the pad for. The rows here are ordinary rows of that table, so they look and
   behave like the rows around them: the same fonts, cursor, arrows, shadow, sounds and help line.

     GAME OPTIONS  RESOLUTION    640X448 ... 3840X2688            dw2_host.h DW2_OPT_SCALE
                   FRAME RATE    30  60  120                      DW2_OPT_FPS
                   SCREEN MODE   WINDOW  FULL SCREEN  BORDERLESS  DW2_OPT_WINDOW
                   VSYNC         OFF  ON                          DW2_OPT_VSYNC
                   ASPECT RATIO  4:3  16:9  21:9                  DW2_OPT_ASPECT
     CONTROLLER    CAMERA STICK  OFF  ON                          DW2_OPT_CAMSTICK
                   BUTTON REMAP  (a screen of its own: PcoRemapLoop)
     SOUND         VOICE         ENGLISH  JAPANESE                DW2_OPT_VOICE   (only with a mod disc: DW2_OPT_MOD)
                   MOVIES        ORIGINAL  SUBTITLED              DW2_OPT_MOVIES  (the same)

   A page's own rows from the place of insertion on (its DEFAULT and EXIT) move down below them. The settings
   are the host's (its dw2.ini): a row's choice is in gstatus, where the table keeps every row's (and what the
   memory card saves), only while its page is on the screen, with what gstatus held there put back after; it
   follows the host every frame (the host's function keys change the settings too).

   Texts: a text of the table is omenu[n] with message id 97 + n; row i here has the label 77 + 8 i and the
   choices after it (047_option.h OC_LISTS). The message pool has about a hundred glyphs to spare, so a page's
   labels have glyphs only while the page is on the screen, and of a row's choices only the one it shows. */
#ifndef PC_OPTION_ROWS_H
#define PC_OPTION_ROWS_H
#include "dw2_host.h"

enum { PCO_TEXT = 77, PCO_END = 76, PCO_CHOICES = 7,
       PCO_REMAP = 40 /* the `special` of the BUTTON REMAP row (the game's own end at 17) */ };

typedef struct {
    int page;                       /* the page of ost it is on; a page's rows stand together here, in order */
    const char *label, *advice;
    int which, reset, count;        /* the host's setting, its value after DEFAULT, the number of choices; a row
                                       without choices is one that is confirmed: `which` is its special */
    const char *text[PCO_CHOICES];
    int value[PCO_CHOICES];
    int need;                       /* the row is there only while this setting of the host's is not 0 */
} PcoRow;

static const PcoRow pco_row[] = {
    { 1, "RESOLUTION", "Select the resolution the game is drawn at using the directional button.", DW2_OPT_SCALE, 0, 6,
#if DW2_REGION >= DW2_REGION_EU      /* a PAL release's picture has 512 lines */
      { "640X512", "1280X1024", "1920X1536", "2560X2048", "3200X2560", "3840X3072" }, { 1, 2, 3, 4, 5, 6 } },
#else
      { "640X448", "1280X896", "1920X1344", "2560X1792", "3200X2240", "3840X2688" }, { 1, 2, 3, 4, 5, 6 } },
#endif
    /* the setting counts in ticks: every second tick, every tick, every tick and one picture between. With PAL
       timing a tick is 1/50 s (dw2_regions.h), so there the same three settings are 25, 50 and 100 pictures */
    { 1, "FRAME RATE", "Select the frame rate using the directional button.", DW2_OPT_FPS, 60, 3,
#if DW2_PAL
      { "25", "50", "100" }, { 30, 60, 120 } },
#else
      { "30", "60", "120" }, { 30, 60, 120 } },
#endif
    { 1, "SCREEN MODE", "Select a window, the full screen or a borderless window using the directional button.",
      DW2_OPT_WINDOW, 0, 3, { "WINDOW", "FULL SCREEN", "BORDERLESS" }, { 0, 1, 2 } },
    { 1, "VSYNC", "Turn vertical sync On/Off using the directional button.", DW2_OPT_VSYNC, 0, 2,
      { "OFF", "ON" }, { 0, 1 } },
    { 1, "ASPECT RATIO", "Select the shape of the picture using the directional button. The wide ones show more at the sides.",
      DW2_OPT_ASPECT, 0, 3, { "4:3", "16:9", "21:9" }, { 0, 1, 2 } },
    { 2, "CAMERA STICK", "Turn the camera control of the right analog stick On/Off using the directional button.",
      DW2_OPT_CAMSTICK, 1, 2, { "OFF", "ON" }, { 0, 1 } },
    { 2, "BUTTON REMAP", "Change the keys and the controller buttons of the buttons.", PCO_REMAP, 0, 0, { 0 }, { 0 } },
    { 3, "VOICE", "Select the language of the voices using the directional button. It changes with the next scene.",
      DW2_OPT_VOICE, 0, 2, { "ENGLISH", "JAPANESE" }, { 0, 1 }, DW2_OPT_MOD },
    { 3, "MOVIES", "Select the original character movies or the Japanese ones with subtitles using the directional button.",
      DW2_OPT_MOVIES, 0, 2, { "ORIGINAL", "SUBTITLED" }, { 0, 1 }, DW2_OPT_MOD },
};
#define PCO_ROWS ((int)(sizeof pco_row / sizeof pco_row[0]))
/* where a page's rows go in (before its DEFAULT), by page */
static const signed char pco_at[8] = { -1, 1, 3, 4, -1, -1, -1, -1 };

extern int dw2_voice_available(void);    /* port/src/cdvd.c: the mod disc's voice banks fit this game */
extern char *advice_msg[9][8];
extern unsigned int OFontSize[3];

static int pco_on;                  /* the rows are in the table */
static int pco_slot[PCO_ROWS];      /* a row's place on its page, -1: the row is not there (PcoRow.need) */
static int pco_active[8];           /* the page is on the screen (or on its way there) */
static int pco_kept[PCO_ROWS];      /* what gstatus held in the row's place before the page came up */
static int pco_shown[PCO_ROWS];     /* the choice last written to gstatus, -1: none */
static int pco_built[PCO_ROWS];     /* the choice whose text has glyphs, -1: none */
static int pco_label[PCO_ROWS];     /* the label has glyphs */
static int pco_copy[PCO_ROWS][2];   /* the packet frame the choice's and the label's glyphs were made in, until
                                       the other frame has them (-1: both have) */
static int pco_default = -1;        /* the page whose DEFAULT was chosen */

static __inline__ int *PcoValue(int r) { return (int *)&gstatus + pco_row[r].page * 8 + pco_slot[r]; }
static __inline__ OptionMessageList *PcoList(int id) { return (OptionMessageList *)(ocp + OC_OFS(0x38eec + OC_GROW)) + id; }
static __inline__ u8 *PcoPacket(int frame, int index) { return ocp + 0x140 + frame * OC_FRAME_SIZE + index * 0x90; }
static __inline__ int PcoLabelText(int r) { return PCO_TEXT + 8 * r; }
static __inline__ int PcoChoiceText(int r, int k) { return PCO_TEXT + 8 * r + 1 + k; }

static int PcoHost(void)
{
    return dw2_host && dw2_host->version >= 5 && dw2_host->setting && dw2_host->set_setting;
}

/* how many of a row's choices the host can do now */
static int PcoCount(int r)
{
    const PcoRow *d = &pco_row[r];
    int n = d->count, max = -1;
    if (d->which == DW2_OPT_SCALE) max = dw2_host->setting(DW2_OPT_SCALE_MAX);
    else if (d->which == DW2_OPT_FPS) max = dw2_host->setting(DW2_OPT_FPS_MAX);
    else if (d->which == DW2_OPT_ASPECT) max = dw2_host->setting(DW2_OPT_ASPECT_MAX);
    if (max >= 0)
        while (n > 1 && d->value[n - 1] > max) n--;
    return n;
}

/* the choice that is the host's setting */
static int PcoChoice(int r)
{
    const PcoRow *d = &pco_row[r];
    int v = dw2_host->setting(d->which), n = PcoCount(r), k, pick = 0;
    for (k = 0; k < n; k++)
        if (d->value[k] <= v) pick = k;
    return pick;
}

static void PcoDropText(int n)
{
    OptionMessageList *list = PcoList(n + 97);
    OptionMessage *m, *next;
    for (m = list->head; m; m = next) {
        int packet = m->packet;     /* a pool entry keeps its packet */
        next = m->next;
        memset(m, 0, sizeof *m);
        m->packet = packet;
    }
    list->head = 0;
    list->flags = 0;
}

static void PcoMakeText(int frame, const char *text, const OItem *c)
{
    OMsg2Vifgt(frame, (char *)text, c->font_size, c->font, c->x, c->y, 0, 1, c->msg + 97, OC_POOL_SPLIT);
}

static void PcoDrop(int r)
{
    if (pco_built[r] >= 0)
        PcoDropText(PcoChoiceText(r, pco_built[r]));
    pco_built[r] = -1;
    pco_copy[r][0] = -1;
}

static void PcoText(int frame, int r, int k)
{
    PcoDrop(r);
    PcoMakeText(frame, pco_row[r].text[k], &ost[pco_row[r].page].row[pco_slot[r]].sub[k]);
    pco_built[r] = k;
    pco_copy[r][0] = frame;
}

/* the glyphs made in one packet frame, into the other */
static void PcoCopy(int n, int from, int to)
{
    OptionMessage *m = PcoList(n + 97)->head;
    for (; m; m = m->next)
        __builtin_memcpy(PcoPacket(to, m->packet), PcoPacket(from, m->packet), 0x90);
}

/* OptionInit's text of a table entry (the rows' own texts are made when their page comes up) */
static char *PcOptionText(int n)
{
    return n < PCO_END ? omenu[n] : 0;
}

/* OptionInit, before it makes the table's texts: put the rows into the table (once: it is the image's data) */
void PcOptionSetup(void)
{
    int r, k, page;
    pco_on = 0;
    pco_default = -1;
    for (r = 0; r < PCO_ROWS; r++) {
        pco_shown[r] = pco_built[r] = pco_copy[r][0] = pco_copy[r][1] = pco_slot[r] = -1;
        pco_label[r] = 0;
    }
    for (page = 0; page < 8; page++)
        pco_active[page] = 0;
    if (!PcoHost())
        return;
    for (page = 0; page < 8; page++) {
        OStage *st = &ost[page];
        int at = pco_at[page], first = -1, n = 0, y0, pitch, right, len, old;
        unsigned int advance;
        ORow label_row = ost[1].row[0];             /* DIFFICULTY: a label with choices */
        OItem unused = label_row.sub[6];
        for (r = 0; r < PCO_ROWS; r++)
            if (pco_row[r].page == page && at >= 0 && (!pco_row[r].need || dw2_host->setting(pco_row[r].need)) &&
                (pco_row[r].which != DW2_OPT_VOICE || dw2_voice_available())) {
                if (first < 0) first = r;
                pco_slot[r] = at + n++;
            }
        if (at < 0 || !n)
            continue;
        if (st->row[at].main.msg == PcoLabelText(first))
            continue;                               /* done at an earlier OptionInit */
        if (page == 1)
            label_row = st->row[0];
        y0 = st->row[0].main.y;
        pitch = st->row[1].main.y - y0;
        old = (int)st->head.count;
        for (k = 7; k >= at + n; k--) {             /* the page's own rows from there on, below */
            st->row[k] = st->row[k - n];
            st->row[k].main.y += pitch * n;
            for (len = 0; len < 7; len++)
                st->row[k].sub[len].y += pitch * n;
            advice_msg[page][k] = advice_msg[page][k - n];
        }
        advance = OC_GW(OFontSize[label_row.sub[0].font_size]);
        for (len = 0; omenu[label_row.sub[0].msg][len]; len++)
            ;
        right = label_row.sub[0].x + (int)advance * len;    /* the choices end in one column */
        for (r = first; r < PCO_ROWS; r++) {
            const PcoRow *d = &pco_row[r];
            ORow *row;
            if (d->page != page || pco_slot[r] < 0)
                continue;
            row = &st->row[pco_slot[r]];
            row->main = label_row.main;
            row->main.count = d->count;
            row->main.msg = PcoLabelText(r);
            row->main.y = y0 + pitch * pco_slot[r];
            if (!d->count) {                        /* a row to confirm */
                row->main.type = 0;
                row->main.special = (u16)d->which;
            }
            for (k = 0; k < 7; k++) {
                OItem *c = &row->sub[k];
                if (k >= d->count) {
                    *c = unused;
                    continue;
                }
                *c = label_row.sub[0];
                for (len = 0; d->text[k][len]; len++)
                    ;
                c->msg = PcoChoiceText(r, k);
                c->x = right - (int)advance * len;
                c->y = row->main.y;
            }
            advice_msg[page][pco_slot[r]] = (char *)d->advice;
        }
        st->head.count = (u32)(old + n);
    }
    pco_on = 1;
}

/* OptionInit, after the table's texts: nothing yet (no page with rows of these is up when the screen opens) */
void PcOptionBuilt(void)
{
}

/* OptionLoop, every frame before the page is drawn */
void PcOptionFrame(int frame)
{
    int r, page;
    if (!pco_on)
        return;
    for (r = 0; r < PCO_ROWS; r++) {
        if (pco_copy[r][0] >= 0 && pco_copy[r][0] != frame && pco_built[r] >= 0) {
            PcoCopy(PcoChoiceText(r, pco_built[r]), pco_copy[r][0], frame);
            pco_copy[r][0] = -1;
        }
        if (pco_copy[r][1] >= 0 && pco_copy[r][1] != frame && pco_label[r]) {
            PcoCopy(PcoLabelText(r), pco_copy[r][1], frame);
            pco_copy[r][1] = -1;
        }
    }
    if (pco_default >= 0) {                 /* the page's DEFAULT put its own values into the rows */
        for (r = 0; r < PCO_ROWS; r++)
            if (pco_row[r].page == pco_default && pco_slot[r] >= 0) {
                if (pco_row[r].count)
                    dw2_host->set_setting(pco_row[r].which, pco_row[r].reset);
                else if (pco_row[r].which == PCO_REMAP && dw2_host->version >= 6 && dw2_host->bind)
                    dw2_host->bind(3, 0, 0, 0);
                pco_shown[r] = -1;
            }
        pco_default = -1;
    }
    for (page = 0; page < 8; page++) {
        int up = pco_at[page] >= 0 && (OC(int, OC_PAGE) == page || OC(int, 0x38d80) == page);
        if (up == pco_active[page])
            continue;
        pco_active[page] = up;
        for (r = 0; r < PCO_ROWS; r++) {
            if (pco_row[r].page != page || pco_slot[r] < 0)
                continue;
            if (up) {
                pco_kept[r] = *PcoValue(r);
                pco_shown[r] = -1;
                PcoMakeText(frame, pco_row[r].label, &ost[page].row[pco_slot[r]].main);
                pco_label[r] = 1;
                pco_copy[r][1] = frame;
            } else {                        /* gstatus as the PS2 game has it; the glyphs back to the pool */
                *PcoValue(r) = pco_kept[r];
                PcoDrop(r);
                PcoDropText(PcoLabelText(r));
                pco_label[r] = 0;
                pco_copy[r][1] = -1;
            }
        }
    }
    for (r = 0; r < PCO_ROWS; r++) {
        const PcoRow *d = &pco_row[r];
        int *value = PcoValue(r), n, k;
        if (!pco_active[d->page] || !d->count || pco_slot[r] < 0)
            continue;
        n = PcoCount(r);
        ost[d->page].row[pco_slot[r]].main.count = n;
        if (pco_shown[r] >= 0 && *value != pco_shown[r] && (unsigned int)*value < (unsigned int)n)
            dw2_host->set_setting(d->which, d->value[*value]);      /* the pad changed it */
        k = PcoChoice(r);
        *value = pco_shown[r] = k;
        if (pco_built[r] != k)
            PcoText(frame, r, k);
    }
}

/* ---------------------------------------------------------------- BUTTON REMAP

   A screen of its own over the CONTROLLER page, made like the records tables: lines of the text windows (KPuts)
   on a dark sheet. The pad's sixteen buttons in two columns, each with the key and the controller button the
   host has bound to it; the directional buttons choose one, the confirm button takes the next key or controller
   button pressed as its new binding (Escape keeps the old), the cancel button goes back. */
extern volatile u64 pad_tr, pad_rp;
extern void OSeMove(void), OSeMaru(void), OSeBatsu(void);
extern void KPutsStandard(void), KWindowSize(unsigned int, unsigned int), KWindowPos(int, int), KWindowSetCentering(int);
extern void KWindowBCol(unsigned int), KWindowMojiSize(OC_MOJI_PARAMS), KPutsSeatNoClear(unsigned int);
extern int KPutsSeatXYWHT(int, int, int, int, int);
extern void OptionCsr1Put(int, int), OptionCsr23Put(int, int);

enum { PCO_PAD_UP = 0x10, PCO_PAD_RIGHT = 0x20, PCO_PAD_DOWN = 0x40, PCO_PAD_LEFT = 0x80,
#if DW2_REGION >= DW2_REGION_US
       PCO_PAD_YES = 0x4000, PCO_PAD_NO = 0x2000        /* cross confirms, circle cancels */
#else
       PCO_PAD_YES = 0x2000, PCO_PAD_NO = 0x4000
#endif
};

/* the screen's sixteen places, column by column: the pad's bit and its name */
static const struct { int bit; const char *name; } pco_button[16] = {
    { 15, "SQUARE" }, { 12, "TRIANGLE" }, { 14, "CROSS" }, { 13, "CIRCLE" }, { 10, "L1" }, { 11, "R1" }, { 8, "L2" }, { 9, "R2" },
    { 4, "UP" }, { 6, "DOWN" }, { 7, "LEFT" }, { 5, "RIGHT" }, { 3, "START" }, { 0, "SELECT" }, { 1, "L3" }, { 2, "R3" },
};
static int pco_line[34];             /* 0-15 the names, 16-31 the bindings, 32 the title, 33 the hint */

static void PcoRemapLine(int slot, int x, int y, int w, int centre, const char *text)
{
    if (pco_line[slot] != OC_NO_TEXT)
        KPutsPlconClear(pco_line[slot]);
    KPutsStandard();
    KWindowSize(w, 26);
    KWindowPos(x, y);
    KWindowSetCentering(centre);
    OC_MOJI_SIZE(11, 22);
    pco_line[slot] = KPuts((char *)text);
}

/* a button's two texts: its name (with the mark of the chosen one) and what is bound to it */
static void PcoRemapPut(int i, int selected, int waiting)
{
    char text[64];
    const char *name = pco_button[i].name;
    int n = 0, x = i < 8 ? 28 : 336, y = 124 + (i & 7) * 28;
    text[n++] = 033; text[n++] = 'F'; text[n++] = selected ? 'A' : 'F';     /* the text windows' colour codes */
    text[n++] = selected ? '>' : ' ';
    text[n++] = ' ';
    while (*name) text[n++] = *name++;
    text[n] = 0;
    PcoRemapLine(i, x, y, 124, 0, text);
    n = 3;
    if (waiting) {
        const char *w = "PRESS NEW INPUT";
        while (*w) text[n++] = *w++;
        text[n] = 0;
    } else {
        text[n] = 0;
        dw2_host->bind(0, pco_button[i].bit, text + n, (int)sizeof text - n);
    }
    PcoRemapLine(16 + i, x + 124, y, 180, 0, text);
}

static void PcoRemapLoop(int frame)
{
    int sel = 0, waiting = -1, cool = 12, seat, i;
    OptionCsr1Put(frame, 0);
    OptionCsr23Put(frame, 0);
    OptionAdviceOnOff(frame, 0, 65535);
    OCommandMsgOnOff(frame, OC(int, OC_PAGE), OC(int, OC_TIP), 0, 1);
    for (i = 0; i < 34; i++)
        pco_line[i] = OC_NO_TEXT;
    KWindowBCol(4);
    seat = KPutsSeatXYWHT(0, 76, 640, 304, 32);
    KWindowBCol(0);
    PcoRemapLine(32, 0, 86, 640, 1, "\033FBBUTTON REMAP");
    PcoRemapLine(33, 0, 352, 640, 1, "\033FBConfirm, then press the new key or controller button");
    for (i = 0; i < 16; i++)
        PcoRemapPut(i, i == sel, 0);
    for (;;) {
        frame = wait_vsync();
        if (OptionAbort())
            break;
        if (waiting >= 0) {
            int r = dw2_host->bind(2, pco_button[waiting].bit, 0, 0);
            if (r) {
                if (r > 0) OSeMaru(); else OSeBatsu();
                waiting = -1;
                cool = 30;                  /* the key just pressed is some button's now: let it go first */
                for (i = 0; i < 16; i++)
                    PcoRemapPut(i, i == sel, 0);
            }
        } else if (cool) {
            cool--;
        } else {
            u64 tr = pad_tr, rp = pad_rp;
            int to = sel;
            if (tr & PCO_PAD_NO) {
                OSeBatsu();
                break;
            }
            if (tr & PCO_PAD_YES) {
                OSeMaru();
                waiting = sel;
                dw2_host->bind(1, pco_button[sel].bit, 0, 0);
                PcoRemapPut(sel, 1, 1);
            } else if (rp & PCO_PAD_UP) to = (sel & 8) | ((sel + 7) & 7);
            else if (rp & PCO_PAD_DOWN) to = (sel & 8) | ((sel + 1) & 7);
            else if (rp & (PCO_PAD_LEFT | PCO_PAD_RIGHT)) to = sel ^ 8;
            if (to != sel) {
                OSeMove();
                PcoRemapPut(sel, 0, 0);
                PcoRemapPut(to, 1, 0);
                sel = to;
            }
        }
        OptionAnimeBackElastic(frame);
        OptionAnimeCommandMsg(frame);
        OC(int, OC_TICKS)++;
        OptionVifTrans(frame);
        KPutsVifTrans();
        kSndWrapFlush(1);
    }
    for (i = 0; i < 34; i++)
        if (pco_line[i] != OC_NO_TEXT)
            KPutsPlconClear(pco_line[i]);
    KPutsSeatNoClear((unsigned int)seat);
    KPutsStandard();
    frame = wait_vsync();
    OCommandMsgOnOff(frame, OC(int, OC_PAGE), OC(int, OC_TIP), 1, 1);
    OptionVifTrans(frame);
    KPutsVifTrans();
    kSndWrapFlush(1);
}

/* OCommandKageMake: the page a text number is a label of these rows on, or -1 */
int PcOptionRowPage(int n)
{
    int r = (n - PCO_TEXT) / 8;
    if (!pco_on || n < PCO_TEXT || (n - PCO_TEXT) % 8 || r >= PCO_ROWS || pco_slot[r] < 0)
        return -1;
    return pco_row[r].page;
}

/* OptionMainInput: a row was confirmed. DEFAULT is special 2 (GAME OPTIONS), 17 (CONTROLLER) and 9 (SOUND).
   Returns 1 when the row was one of these and ran a screen of its own (the frame is over then). */
int PcOptionConfirm(int frame, int menu, int special)
{
    if (!pco_on || menu < 0 || menu >= 8 || pco_at[menu] < 0)
        return 0;
    if (special == 2 || special == 17 || special == 9)
        pco_default = menu;
    if (special == PCO_REMAP && dw2_host->version >= 6 && dw2_host->bind) {
        PcoRemapLoop(frame);
        return 1;
    }
    return 0;
}

#endif
