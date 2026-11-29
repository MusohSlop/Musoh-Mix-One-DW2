/* pc_option_rows.h: the PC build's rows on the pages of the option screen (PC build only).

   Included by src/game_c/047_option/OptionInit.c under DW2_PLATFORM_PC, after that file's own declarations
   (OItem, ORow, OStage, OptionMessage, OptionMessageList, ost, omenu, OMsg2Vifgt). The option screen is a table
   (ost: eight pages of up to eight rows, each row a label and up to seven choices) that the game's own code
   draws, moves, fades and reads the pad for. The rows here are ordinary rows of that table, so they look and
   behave like the rows around them: the same fonts, cursor, arrows, shadow, sounds and help line.

     OPTION        GRAPHICS      the page below, where the PS2 game has SCREEN ADJUST (which moves the picture
                                 on a television and does nothing here)
     GRAPHICS      RESOLUTION    640X448 ... 3840X2688            dw2_host.h DW2_OPT_SCALE
                   FRAME RATE    30  60  120                      DW2_OPT_FPS
                   SCREEN MODE   WINDOW  FULL SCREEN  BORDERLESS  DW2_OPT_WINDOW
                   VSYNC         OFF  ON                          DW2_OPT_VSYNC
                   ASPECT RATIO  4:3  16:9  21:9                  DW2_OPT_ASPECT
                   DEFAULT, EXIT (as GAME OPTIONS has them)
     GAME OPTIONS  MOVIES        ORIGINAL  SUBTITLED              DW2_OPT_MOVIES  (only with a mod disc: DW2_OPT_MOD)
     CONTROLLER    CAMERA STICK  OFF  ON                          DW2_OPT_CAMSTICK
                   BUTTON REMAP  (a screen of its own: PcoRemapLoop)
     SOUND         TEXT          the releases that can run        DW2_OPT_TEXT    (the game starts again with it)
                   VOICE         the discs that can lend voices   DW2_OPT_VOICE   (dw2_voice_choices)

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
       PCO_REMAP = 40 /* the `special` of the BUTTON REMAP row (the game's own end at 17) */,
       PCO_GRAPHICS = 6 /* the page of the display rows: SCREEN ADJUST's in the PS2 game */,
       PCO_DYN_TEXT = 1, PCO_DYN_VOICE = 2 /* PcoRow.dyn: the choices are found when the screen opens */ };

typedef struct {
    int page;                       /* the page of ost it is on; a page's rows stand together here, in order */
    const char *label, *advice;
    int which, reset, count;        /* the host's setting, its value after DEFAULT, the number of choices; a row
                                       without choices is one that is confirmed: `which` is its special */
    const char *text[PCO_CHOICES];
    int value[PCO_CHOICES];
    int need;                       /* the row is there only while this setting of the host's is not 0 */
    int dyn;                        /* PCO_DYN_*: count, text and value are filled in by PcoDynamic; the row is
                                       there only with two choices or more */
} PcoRow;

static PcoRow pco_row[] = {
    { 1, "MOVIES", "Select the disc's character movies or the Japanese ones with subtitles using the directional button.",
      DW2_OPT_MOVIES, 0, 2, { "ORIGINAL", "SUBTITLED" }, { 0, 1 }, DW2_OPT_MOD },
    { 2, "CAMERA STICK", "Turn the camera control of the right analog stick On/Off using the directional button.",
      DW2_OPT_CAMSTICK, 1, 2, { "OFF", "ON" }, { 0, 1 } },
    { 2, "BUTTON REMAP", "Change the keys and the controller buttons of the buttons.", PCO_REMAP, 0, 0, { 0 }, { 0 } },
    { 3, "TEXT", "Select the language of the text using the directional button. The game starts again with it when you leave the options.",
      DW2_OPT_TEXT, 0, 0, { 0 }, { 0 }, 0, PCO_DYN_TEXT },
    { 3, "VOICE", "Select the language of the voices using the directional button. It changes with the next scene.",
      DW2_OPT_VOICE, 0, 0, { 0 }, { 0 }, 0, PCO_DYN_VOICE },
    { PCO_GRAPHICS, "RESOLUTION", "Select the resolution the game is drawn at using the directional button.", DW2_OPT_SCALE, 0, 6,
#if DW2_REGION >= DW2_REGION_EU      /* a PAL release's picture has 512 lines */
      { "640X512", "1280X1024", "1920X1536", "2560X2048", "3200X2560", "3840X3072" }, { 1, 2, 3, 4, 5, 6 } },
#else
      { "640X448", "1280X896", "1920X1344", "2560X1792", "3200X2240", "3840X2688" }, { 1, 2, 3, 4, 5, 6 } },
#endif
    /* the setting counts in ticks: every second tick, every tick, every tick and one picture between. With PAL
       timing a tick is 1/50 s (dw2_regions.h), so there the same three settings are 25, 50 and 100 pictures */
    { PCO_GRAPHICS, "FRAME RATE", "Select the frame rate using the directional button.", DW2_OPT_FPS, 60, 3,
#if DW2_PAL
      { "25", "50", "100" }, { 30, 60, 120 } },
#else
      { "30", "60", "120" }, { 30, 60, 120 } },
#endif
    { PCO_GRAPHICS, "SCREEN MODE", "Select a window, the full screen or a borderless window using the directional button.",
      DW2_OPT_WINDOW, 0, 3, { "WINDOW", "FULL SCREEN", "BORDERLESS" }, { 0, 1, 2 } },
    { PCO_GRAPHICS, "VSYNC", "Turn vertical sync On/Off using the directional button.", DW2_OPT_VSYNC, 0, 2,
      { "OFF", "ON" }, { 0, 1 } },
    { PCO_GRAPHICS, "ASPECT RATIO", "Select the shape of the picture using the directional button. The wide ones show more at the sides.",
      DW2_OPT_ASPECT, 0, 3, { "4:3", "16:9", "21:9" }, { 0, 1, 2 } },
};
#define PCO_ROWS ((int)(sizeof pco_row / sizeof pco_row[0]))
/* where a page's rows go in (before its DEFAULT), by page */
static const signed char pco_at[8] = { -1, 1, 3, 4, -1, -1, 0, -1 };

/* port/src/cdvd.c: the discs whose voices this game can play, the game's own first: each one's value of
   DW2_OPT_VOICE and its language (0 Japanese, 1 English, 3 French, 4 German) */
extern int dw2_voice_choices(int *index, int *lang, int max);

/* The text windows' font (KPuts): the US and European games have the ASCII set at half width; Japan's has
   full-width capitals and digits only. So in Japan the screens of these rows mark the chosen line by its colour
   alone, and their hints are short and in capitals, in smaller letters. */
#if DW2_REGION >= DW2_REGION_US
#define PCO_ASCII 1
#define PCO_HINT(text, capitals) (text)
#else
#define PCO_ASCII 0
#define PCO_HINT(text, capitals) (capitals)
#endif

static int pco_hide[sizeof pco_row / sizeof pco_row[0]];    /* a row with nothing to choose is not there */

/* The rows whose choices depend on what is installed. TEXT: the releases that can run (a disc and its image);
   each is its own game, so another one is another start of the program (PcOptionLeave). VOICE: the discs whose
   voices this game can play, its own first. */
static void PcoDynamic(void)
{
    static const char *const name[5] = { "JAPANESE", "ENGLISH", "ENGLISH", "FRENCH", "GERMAN" };
    int index[PCO_CHOICES], lang[PCO_CHOICES], r, k, n;
    for (r = 0; r < (int)(sizeof pco_row / sizeof pco_row[0]); r++) {
        PcoRow *d = &pco_row[r];
        pco_hide[r] = 0;
        if (!d->dyn)
            continue;
        n = 0;
        if (d->dyn == PCO_DYN_TEXT && dw2_host->version >= 7) {
            unsigned int have = (unsigned int)dw2_host->setting(DW2_OPT_TEXT_HAVE);
            for (k = 0; k < 5; k++)
                if (have >> k & 1) {    /* (both English releases there: say which) */
                    d->text[n] = k == 1 && (have & 4) ? "ENGLISH US" : k == 2 && (have & 2) ? "ENGLISH EU" : name[k];
                    d->value[n++] = k;
                }
            d->reset = DW2_REGION;      /* DEFAULT leaves the text as it is */
        } else if (d->dyn == PCO_DYN_VOICE && dw2_host->version >= 7) {
            n = dw2_voice_choices(index, lang, PCO_CHOICES);
            for (k = 0; k < n; k++) {
                d->text[k] = name[lang[k] > 4 ? 1 : lang[k]];
                d->value[k] = index[k];
            }
        }
        d->count = n;
        pco_hide[r] = n < 2;
    }
}

extern char *advice_msg[9][8];
extern unsigned int OFontSize[3];

/* An advice text as the release's text windows can show it: Japan's have capitals and digits only (PCO_ASCII), so
   there it is put in capitals without its punctuation. (Used where a text goes into the table, once.) */
static char *PcoAdviceText(const char *text)
{
#if PCO_ASCII
    return (char *)text;
#else
    static char pool[2400];
    static int used;
    char *out = pool + used;
    int n = 0;
    for (; text[n] && used + n < (int)sizeof pool - 1; n++) {
        char c = text[n];
        out[n] = c >= 'a' && c <= 'z' ? (char)(c - 32) : (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ? c : ' ';
    }
    out[n] = 0;
    used += n + 1;
    return out;
#endif
}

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

/* The GRAPHICS page. The option screen is a main menu of eight rows, each row a page of the table's eight, and
   both are full; the PS2 game's sixth is SCREEN ADJUST, which moves the picture on a television (the GS's display
   position) and moves nothing in a window. So the PC build's main menu has GRAPHICS there, and the sixth page is
   an ordinary one: its title, then DEFAULT and EXIT as GAME OPTIONS has them; PcOptionSetup puts the display rows
   before those. The game's SCREEN ADJUST screen is never entered (the row's `special` was its start). */
static const char pco_graphics[] = "GRAPHICS";
static void PcoGraphicsPage(void)
{
    OStage *g = &ost[PCO_GRAPHICS], *model = &ost[1];
    int k, y0 = model->row[0].main.y, pitch = model->row[1].main.y - y0, def = -1, last = (int)model->head.count - 1;
    if (ost[0].row[PCO_GRAPHICS - 1].main.special != 1)
        return;                                     /* done at an earlier OptionInit */
    for (k = 0; k < 8; k++)
        if (model->row[k].main.special == 2)
            def = k;                                /* GAME OPTIONS' DEFAULT (and its EXIT, the last row) */
    if (def < 0 || last < 0)
        return;
    omenu[ost[0].row[PCO_GRAPHICS - 1].main.msg] = (char *)pco_graphics;    /* the row's label and the page's title */
    ost[0].row[PCO_GRAPHICS - 1].main.special = 0;
    advice_msg[0][PCO_GRAPHICS - 1] = PcoAdviceText("Review and adjust the display settings.");
    g->head = model->head;
    g->head.msg = ost[0].row[PCO_GRAPHICS - 1].main.msg;
    g->head.count = 2;
    g->row[0] = model->row[def];
    g->row[1] = model->row[last];
    for (k = 0; k < 2; k++) {
        int i;
        g->row[k].main.y = y0 + pitch * k;
        for (i = 0; i < 7; i++)
            g->row[k].sub[i].y = y0 + pitch * k;
    }
    for (k = 2; k < 8; k++)
        g->row[k] = model->row[7];                  /* (GAME OPTIONS has no eighth row: an empty one) */
    advice_msg[PCO_GRAPHICS][0] = PcoAdviceText("Return Graphics settings to default using the | button.");
    advice_msg[PCO_GRAPHICS][1] = advice_msg[1][last];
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
    PcoDynamic();
    PcoGraphicsPage();
    for (page = 0; page < 8; page++) {
        OStage *st = &ost[page];
        int at = pco_at[page], first = -1, n = 0, y0, pitch, right, len, old;
        unsigned int advance;
        ORow label_row = ost[1].row[0];             /* DIFFICULTY: a label with choices */
        OItem unused = label_row.sub[6];
        for (r = 0; r < PCO_ROWS; r++)
            if (pco_row[r].page == page && at >= 0 && (!pco_row[r].need || dw2_host->setting(pco_row[r].need)) &&
                !pco_hide[r]) {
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
            advice_msg[page][pco_slot[r]] = PcoAdviceText(d->advice);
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

   A screen of the CONTROLLER page, opened, shown and closed the way the game does its own (RECORDS > POINT:
   OptionRecordsInit, OptionRecordsLoop, OptionRecordEnd). The row's label moves up and grows into the page's
   title while the other rows fade; the lines (text windows on the dark band) slide in one after the other; the
   advice bar says what to do and the game's own PUSH () TO EXIT stands below. Leaving, the lines slide out, the
   label goes back to its row and the rows fade in.

   The lines: the pad's sixteen buttons in two columns, each with the key and the controller button the host has
   bound to it. The directional buttons choose one (the chosen one is green, as on the game's EDIT screen), the
   confirm button takes the next key or controller button pressed as its new binding (Escape keeps the old), the
   button RECORDS leaves with goes back. */
extern volatile u64 pad_tr, pad_rp;
extern void OSeMove(void), OSeMaru(void), OSeBatsu(void);
extern void KPutsStandard(void), KWindowSize(unsigned int, unsigned int), KWindowPos(int, int), KWindowSetCentering(int);
extern void KWindowBCol(unsigned int), KWindowMojiSize(OC_MOJI_PARAMS), KPutsSeatNoClear(unsigned int);
extern int KPutsSeatXYWHT(int, int, int, int, int);
extern void OptionCsr1Put(int, int), OptionCsr23Put(int, int);
extern void OptionSetAnimeCommandFade(int, int, int, int), OCommandMsgSetAnime(int, int, int, int, int, int, int);
extern void KPutsPlAnimeSet(int, int, int), OptionAdviceStandard(void);
extern int KPutsLoop(char *), KPutsLoopChk(void), KPutsLoopClear(void);

enum { PCO_PAD_UP = 0x10, PCO_PAD_RIGHT = 0x20, PCO_PAD_DOWN = 0x40, PCO_PAD_LEFT = 0x80,
#if DW2_REGION >= DW2_REGION_US
       PCO_PAD_YES = 0x4000, PCO_PAD_NO = 0x2000        /* cross confirms, circle cancels */
#else
       PCO_PAD_YES = 0x2000, PCO_PAD_NO = 0x4000
#endif
};
/* the band and the lines on it: where RECORDS has its table (OptionRecordsInit's OC_SEAT_*) */
#if DW2_REGION >= DW2_REGION_EU
enum { PCO_SEAT_Y = 104, PCO_SEAT_H = 286, PCO_SEAT_T = 26, PCO_LINE_Y = 130, PCO_LINE_PITCH = 30 };
#else
enum { PCO_SEAT_Y = 96, PCO_SEAT_H = 264, PCO_SEAT_T = 32, PCO_LINE_Y = 118, PCO_LINE_PITCH = 28 };
#endif
enum { PCO_EXIT_TEXT = 61 /* omenu: PUSH () TO EXIT, the RECORDS screens' */ };

/* the screen's sixteen places, column by column: the pad's bit and its name */
static const struct { int bit; const char *name; } pco_button[16] = {
    { 15, "SQUARE" }, { 12, "TRIANGLE" }, { 14, "CROSS" }, { 13, "CIRCLE" }, { 10, "L1" }, { 11, "R1" }, { 8, "L2" }, { 9, "R2" },
    { 4, "UP" }, { 6, "DOWN" }, { 7, "LEFT" }, { 5, "RIGHT" }, { 3, "START" }, { 0, "SELECT" }, { 1, "L3" }, { 2, "R3" },
};
static int pco_line[32];             /* the text windows: 0-15 the names, 16-31 the bindings */

static void PcoRemapLine(int slot, int x, int y, int w, const char *text)
{
    if (pco_line[slot] != OC_NO_TEXT)
        KPutsPlconClear(pco_line[slot]);
    KPutsStandard();
    KWindowSize(w, 26);
    KWindowPos(x, y);
    KWindowSetCentering(0);
    OC_MOJI_SIZE(11, 22);
    pco_line[slot] = KPuts((char *)text);
}

/* a button's two texts: its name and what is bound to it */
static void PcoRemapPut(int i, int selected, int waiting)
{
    char text[64];
    const char *name = pco_button[i].name;
    int n = 0, x = i < 8 ? 40 : 340, y = PCO_LINE_Y + (i & 7) * PCO_LINE_PITCH;
    text[n++] = 033; text[n++] = 'F'; text[n++] = selected ? 'A' : 'F';     /* the text windows' colour codes */
    while (*name) text[n++] = *name++;
    text[n] = 0;
    PcoRemapLine(i, x, y, 112, text);
    n = 3;
    if (waiting) {
        const char *w = "PRESS NEW INPUT";
        while (*w) text[n++] = *w++;
        text[n] = 0;
    } else {
        text[n] = 0;
        dw2_host->bind(0, pco_button[i].bit, text + n, (int)sizeof text - n);
    }
    PcoRemapLine(16 + i, x + 112, y, 184, text);
}

#ifndef OC_PREV_PAGE
#define OC_PREV_PAGE  0x38da8   /* the page and tip whose advice the bar shows (OptionAdviceOnOff.c) */
#define OC_PREV_TIP   0x38dac
#endif
/* the advice bar's text while the screen is up (as OptionAdviceOnOff puts the game's own) */
static void PcoRemapAdvice(int waiting)
{
    static int shown = -1;
    if (KPutsLoopChk() && shown == waiting && OC(int, OC_PREV_PAGE) == 8 && OC(int, OC_PREV_TIP) == 9)
        return;
    OptionAdviceStandard();
    KPutsLoop((char *)(waiting
        ? PCO_HINT("Press the key or the controller button to use for this button. The Escape key keeps the one it has.",
                   "PRESS THE NEW KEY OR CONTROLLER BUTTON.")
        : PCO_HINT("Select a button using the directional button and confirm it, then press the key or the controller button to use for it.",
                   "SELECT A BUTTON AND CONFIRM IT, THEN PRESS THE NEW KEY OR CONTROLLER BUTTON.")));
    shown = waiting;
    OC(int, OC_PREV_PAGE) = 8;
    OC(int, OC_PREV_TIP) = 9;       /* (no tip of the game's: the page's own advice comes back after) */
}

/* one frame of the option screen under a screen of its own */
static void PcoSubFrame(int frame)
{
    OptionAnimeBackElastic(frame);
    OptionAnimeCommandMsg(frame);
    OC(int, OC_TICKS)++;
    OptionVifTrans(frame);
    KPutsVifTrans();
    kSndWrapFlush(1);
}

static void PcoRemapLoop(int frame)
{
    int r, id, sel = 0, waiting = -1, cool = 12, seat, i, first;
    const OItem *row, *title = &ost[OC(int, OC_PAGE)].head;
    for (r = 0; r < PCO_ROWS && pco_row[r].which != PCO_REMAP; r++)
        ;
    if (r == PCO_ROWS || pco_slot[r] < 0 || pco_row[r].count)
        return;
    row = &ost[pco_row[r].page].row[pco_slot[r]].main;
    id = PcoLabelText(r) + 97;
    /* open: the label to the title's place, the other rows out, the lines in */
    OptionCsr1Put(frame, 0);
    OptionCsr23Put(frame, 0);
    OptionAdviceOnOff(frame, 0, 65535);
    OptionSetAnimeCommandFade(frame, 1, pco_row[r].page, id);
    OCommandMsgSetAnime(frame, id, 4, row->x, row->y, title->x, title->y);
    for (i = 0; i < 32; i++)
        pco_line[i] = OC_NO_TEXT;
    for (i = 0; i < 16; i++)
        PcoRemapPut(i, i == sel, 0);
    for (i = 0; i < 16; i++) {
        KPutsPlAnimeSet(pco_line[i], 1, (i & 7) + OC_FR(16));
        KPutsPlAnimeSet(pco_line[16 + i], 1, (i & 7) + OC_FR(16));
    }
    KWindowBCol(4);
    seat = KPutsSeatXYWHT(0, PCO_SEAT_Y, 640, PCO_SEAT_H, PCO_SEAT_T);
    KWindowBCol(0);
    for (first = 1; PcoList(id)->head && PcoList(id)->head->animation[1].active; first = 0) {
        if (!first) {
            frame = wait_vsync();
            if (OptionAbort())
                break;
        }
        PcoSubFrame(frame);
    }
    PcoList(PCO_EXIT_TEXT + 97)->flags = 1;
    for (;;) {
        frame = wait_vsync();
        if (OptionAbort())
            break;
        PcoRemapAdvice(waiting >= 0);
        if (waiting >= 0) {
            int b = dw2_host->bind(2, pco_button[waiting].bit, 0, 0);
            if (b) {
                if (b > 0) OSeMaru(); else OSeBatsu();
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
        PcoSubFrame(frame);
    }
    /* close: the lines out, the label back to its row, the rows in */
    PcoList(PCO_EXIT_TEXT + 97)->flags = 0;
    OptionAdviceOnOff(frame, 0, 65535);
    for (i = 0; i < 32; i++) {
        if (pco_line[i] != OC_NO_TEXT) {
            KPutsPlAnimeSet(pco_line[i], 2, (i & 7) + OC_FR(16));
            KPutsPlAnimeSet(pco_line[i], 3, (i & 7) + OC_FR(16));
        }
        pco_line[i] = OC_NO_TEXT;
    }
    KPutsSeatNoClear((unsigned int)seat);
    OptionSetAnimeCommandFade(frame, 2, pco_row[r].page, id);
    OCommandMsgSetAnime(frame, id, 3, title->x, title->y, row->x - 1, row->y - 1);
    for (first = 1; PcoList(id)->head && PcoList(id)->head->animation[1].active; first = 0) {
        if (!first) {
            frame = wait_vsync();
            if (OptionAbort())
                break;
        }
        PcoSubFrame(frame);
    }
    KPutsClear();
    KPutsStandard();
}

/* OptionEnd: the option screen is left. Another text language was chosen: the host starts that release's game. */
void PcOptionLeave(void)
{
    if (PcoHost() && dw2_host->version >= 7)
        dw2_host->set_setting(DW2_OPT_RESTART, 1);
}

/* OptionEditSubWindow: how far down these rows push what stands below a page's rows, in the screen's lines */
int PcOptionPageShift(int page)
{
    int r, n = 0;
    if (!pco_on || page < 0 || page >= 8)
        return 0;
    for (r = 0; r < PCO_ROWS; r++)
        if (pco_row[r].page == page && pco_slot[r] >= 0)
            n++;
    return n * (ost[page].row[1].main.y - ost[page].row[0].main.y);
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
