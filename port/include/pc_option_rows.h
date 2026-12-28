/* pc_option_rows.h: the PC build's rows on the pages of the option screen (PC build only).

   Included by src/game_c/047_option/OptionInit.c under DW2_PLATFORM_PC, after that file's own declarations
   (OItem, ORow, OStage, OptionMessage, OptionMessageList, ost, omenu, OMsg2Vifgt). The option screen is a table
   (ost: eight pages of up to eight rows, each row a label and up to seven choices) that the game's own code
   draws, moves, fades and reads the pad for. The rows here are ordinary rows of that table, so they look and
   behave like the rows around them: the same fonts, cursor, arrows, shadow, sounds and help line.

     OPTION        GRAPHICS      the page below, where the PS2 game has SCREEN ADJUST (which moves the picture
                                 on a television and does nothing here)
     GRAPHICS      RESOLUTION    640X448 ... 3840X2688            dw2_host.h DW2_OPT_SCALE
                   FRAME RATE    30  60  120  240  UNLOCKED            DW2_OPT_FPS (1000: as many as the display shows)
                   SCREEN MODE   WINDOW  FULL SCREEN  BORDERLESS  DW2_OPT_WINDOW
                   VSYNC         OFF  ON                          DW2_OPT_VSYNC
                   ASPECT RATIO  4:3  16:10  16:9  21:9           DW2_OPT_ASPECT (0, 3, 1, 2)
                   ANTI-ALIASING OFF  FXAA  MSAA 2X  MSAA 4X       DW2_OPT_AA
                   DEFAULT, EXIT (as GAME OPTIONS has them)
     GAME OPTIONS  MOVIES        ORIGINAL  SUBTITLED              DW2_OPT_MOVIES  (only with a mod disc: DW2_OPT_MOD)
                   BUTTON PROMPTS  AUTOMATIC  PLAYSTATION  XBOX  SWITCH  STEAM  KEYBOARD  ORIGINAL   DW2_OPT_PROMPTS
     CONTROLLER    CAMERA STICK  OFF  ON                          DW2_OPT_CAMSTICK
                   CAMERA SPEED X, CAMERA SPEED Y   a bar each, as the volumes have   DW2_OPT_CAMSPEED_X, _Y
     SOUND         TEXT          the releases that can run        DW2_OPT_TEXT    (that release's game takes this
                                                                                   one's place: PcoCarryOn)
                   VOICE         the discs that can lend voices   DW2_OPT_VOICE   (dw2_voice_choices)

   A page's own rows from the place of insertion on (its DEFAULT and EXIT) move down below them. The settings
   are the host's (its dw2.ini): a row's choice is in gstatus, where the table keeps every row's (and what the
   memory card saves), only while its page is on the screen, with what gstatus held there put back after; it
   follows the host every frame (the host's function keys change the settings too).

   Texts: a text of the table is omenu[n] with message id 97 + n; the rows here have
   the numbers from 77 on, each its label and then its choices (PcoLabelText; below PCO_MODS_TEXT). The message pool has about a hundred glyphs to spare, so a page's
   labels have glyphs only while the page is on the screen, and of a row's choices only the one it shows. */
#ifndef PC_OPTION_ROWS_H
#define PC_OPTION_ROWS_H
#include "dw2_host.h"
#include "pc_aa.h"
#include "pc_option_text.h"             /* PCT_*: every text below, in the release's language */
#include "pc_mods_text.h"               /* PCM_*: the MODIFICATIONS screen's (pc_mods_menu.h, at the end) */

enum { PCO_TEXT = 77, PCO_END = 76, PCO_CHOICES = 7, PCO_FOUND = 6 /* the most choices of a row whose choices are found (dyn) */,
       PCO_GRAPHICS = 6 /* the page of the display rows: SCREEN ADJUST's in the PS2 game */,
       PCO_DYN_TEXT = 1, PCO_DYN_VOICE = 2, PCO_DYN_AA = 3 /* PcoRow.dyn: the choices are found when the screen opens */ };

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
    int bar;                        /* 1 or 2: no choices but a bar of `count` steps, the setting's value itself;
                                       drawn with the parts of SOUND's BGM VOLUME (1) or SE VOLUME (2) row, which
                                       are free on any other page */
} PcoRow;

static PcoRow pco_row[] = {
    { 1, PCT_MOVIES, PCT_MOVIES_HELP, DW2_OPT_MOVIES, 0, 2, { PCT_MOVIES_0, PCT_MOVIES_1 }, { 0, 1 }, DW2_OPT_MOD },
    { 1, PCT_PROMPTS, PCT_PROMPTS_HELP, DW2_OPT_PROMPTS, 0, 7,
      { PCT_PROMPTS_0, "PLAYSTATION", "XBOX", "SWITCH", "STEAM", PCT_PROMPTS_5, PCT_PROMPTS_6 }, { 0, 1, 2, 3, 4, 5, 6 } },
    { 2, PCT_CAMSTICK, PCT_CAMSTICK_HELP, DW2_OPT_CAMSTICK, 1, 2, { PCT_OFF, PCT_ON }, { 0, 1 } },
    { 3, PCT_TEXT, PCT_TEXT_HELP,
      DW2_OPT_TEXT, 0, 0, { 0 }, { 0 }, 0, PCO_DYN_TEXT },
    { 3, PCT_VOICE, PCT_VOICE_HELP,
      DW2_OPT_VOICE, 0, 0, { 0 }, { 0 }, 0, PCO_DYN_VOICE },
    { PCO_GRAPHICS, PCT_RES, PCT_RES_HELP, DW2_OPT_SCALE, 0, 6,
#if DW2_REGION >= DW2_REGION_EU      /* a PAL release's picture has 512 lines */
      { "640X512", "1280X1024", "1920X1536", "2560X2048", "3200X2560", "3840X3072" }, { 1, 2, 3, 4, 5, 6 } },
#else
      { "640X448", "1280X896", "1920X1344", "2560X1792", "3200X2240", "3840X2688" }, { 1, 2, 3, 4, 5, 6 } },
#endif
    /* the setting counts in ticks: every second tick, every tick, every tick and one picture between. With PAL
       timing a tick is 1/50 s (dw2_regions.h), so there the same three settings are 25, 50 and 100 pictures */
#if __SIZEOF_POINTER__ == 8
    { PCO_GRAPHICS, PCT_FPS, PCT_FPS_HELP, DW2_OPT_FPS, 60, 5,
#if DW2_PAL
      { "25", "50", "100", "240", PCT_UNLOCKED }, { 30, 60, 120, 240, 1000 } },
#else
      { "30", "60", "120", "240", PCT_UNLOCKED }, { 30, 60, 120, 240, 1000 } },
#endif
#else
    { PCO_GRAPHICS, PCT_FPS, PCT_FPS_HELP, DW2_OPT_FPS, 60, 4,
#if DW2_PAL
      { "25", "50", "100", PCT_UNLOCKED }, { 30, 60, 120, 1000 } },
#else
      { "30", "60", "120", PCT_UNLOCKED }, { 30, 60, 120, 1000 } },
#endif
#endif
    { PCO_GRAPHICS, PCT_MODE, PCT_MODE_HELP, DW2_OPT_WINDOW, 0, 3, { PCT_MODE_0, PCT_MODE_1, PCT_MODE_2 }, { 0, 1, 2 } },
    { PCO_GRAPHICS, PCT_VSYNC, PCT_VSYNC_HELP, DW2_OPT_VSYNC, 0, 2, { PCT_OFF, PCT_ON }, { 0, 1 } },
    { PCO_GRAPHICS, PCT_ASPECT, PCT_ASPECT_HELP, DW2_OPT_ASPECT, 0, 4, { "4:3", "16:10", "16:9", "21:9" }, { 0, 3, 1, 2 } },
    { PCO_GRAPHICS, PCT_AA, PCT_AA_HELP, DW2_OPT_AA, 0, 0, { 0 }, { 0 }, 0, PCO_DYN_AA },
    { 2, PCT_CAMX, PCT_CAMX_HELP,
      DW2_OPT_CAMSPEED_X, 7, 16, { 0 }, { 0 }, 0, 0, 1 },
    { 2, PCT_CAMY, PCT_CAMY_HELP,
      DW2_OPT_CAMSPEED_Y, 7, 16, { 0 }, { 0 }, 0, 0, 2 },
};
#define PCO_ROWS ((int)(sizeof pco_row / sizeof pco_row[0]))
/* where a page's rows go in (before its DEFAULT), by page */
static const signed char pco_at[8] = { -1, 1, 3, 4, -1, -1, 0, -1 };

/* port/src/cdvd.c: the discs whose voices this game can play, the game's own first: each one's value of
   DW2_OPT_VOICE and its language (0 Japanese, 1 English, 3 French, 4 German) */
extern int dw2_voice_choices(int *index, int *lang, int max);


static int pco_hide[sizeof pco_row / sizeof pco_row[0]];    /* a row with nothing to choose is not there */

/* The rows whose choices depend on what is installed. TEXT: the releases that can run (a disc and its image);
   each is its own game, so another one is another start of the program (PcOptionLeave). VOICE: the discs whose
   voices this game can play, its own first. */
static void PcoDynamic(void)
{
    static const char *const name[5] = { PCT_LANG_JP, PCT_LANG_EN, PCT_LANG_EN, PCT_LANG_FR, PCT_LANG_DE };
    int index[PCO_FOUND], lang[PCO_FOUND], r, k, n;
    for (r = 0; r < (int)(sizeof pco_row / sizeof pco_row[0]); r++) {
        PcoRow *d = &pco_row[r];
        pco_hide[r] = 0;
        if (!d->dyn)
            continue;
        n = 0;
        if (d->dyn == PCO_DYN_AA) {
            static const char *const labels[DW2_AA_COUNT] = { PCT_OFF, "FXAA", "MSAA 2X", "MSAA 4X" };
            unsigned int have = (unsigned int)dw2_host->setting(DW2_OPT_AA_HAVE);
            for (k = 0; k < DW2_AA_COUNT; ++k)
                if (have & (1u << k)) {
                    d->text[n] = labels[k];
                    d->value[n++] = k;
                }
        } else if (d->dyn == PCO_DYN_TEXT && dw2_host->version >= 7) {
            unsigned int have = (unsigned int)dw2_host->setting(DW2_OPT_TEXT_HAVE);
            for (k = 0; k < 5; k++)
                if (have >> k & 1) {    /* (both English releases there: say which) */
                    d->text[n] = k == 1 && (have & 4) ? PCT_LANG_EN_US : k == 2 && (have & 2) ? PCT_LANG_EN_EU : name[k];
                    d->value[n++] = k;
                }
            d->reset = DW2_REGION;      /* DEFAULT leaves the text as it is */
        } else if (d->dyn == PCO_DYN_VOICE && dw2_host->version >= 7) {
            n = dw2_voice_choices(index, lang, PCO_FOUND);
            for (k = 0; k < n; k++) {
                d->text[k] = name[lang[k] > 4 ? 1 : lang[k]];
                d->value[k] = index[k];
            }
            d->reset = 0;               /* (DEFAULT: the host's own choice, English) */
        }
        d->count = n;
        pco_hide[r] = n < 2;
    }
}

extern char *advice_msg[9][8];
extern unsigned int OFontSize[3];

/* A help line for the table: the texts are written as each release's text windows show them
   (pc_option_text.h: Japan's in Japanese, whose windows have no half-width letters). */
static char *PcoAdviceText(const char *text) { return (char *)text; }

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
static OStage pco_ps2[8], pco_pc[8];   /* a page with rows of these: as the PS2 game has it, and as the PC build */
static int pco_has[8];              /* pco_ps2 and pco_pc hold the page */
static int pco_plain = -1;          /* the page that is shown as the PS2 has it just now (PcOptionEditOpen) */

static __inline__ int *PcoValue(int r) { return (int *)&gstatus + pco_row[r].page * 8 + pco_slot[r]; }
static __inline__ OptionMessageList *PcoList(int id) { return (OptionMessageList *)(ocp + OC_LIST_AT) + id; }
static __inline__ u8 *PcoPacket(int frame, int index) { return ocp + 0x140 + frame * OC_FRAME_SIZE + index * 0x90; }
static int PcoLabelText(int r)
{
    int n = PCO_TEXT;
    while (--r >= 0)
        n += 1 + (pco_row[r].bar ? 0 : pco_row[r].dyn ? PCO_FOUND : pco_row[r].count);
    return n;
}
static __inline__ int PcoChoiceText(int r, int k) { return PcoLabelText(r) + 1 + k; }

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
        if (d->value[k] == v) return k;
    for (k = 0; k < n; k++)                 /* (no such choice: the nearest below, of values that rise) */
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
static const char pco_graphics[] = PCT_GRAPHICS;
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
    advice_msg[0][PCO_GRAPHICS - 1] = PcoAdviceText(PCT_GRAPHICS_HELP);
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
    advice_msg[PCO_GRAPHICS][0] = PcoAdviceText(PCT_GRAPHICS_DEFAULT_HELP);
    advice_msg[PCO_GRAPHICS][1] = advice_msg[1][last];
}

/* The main menu with MODIFICATIONS. The table's page 0 has its eight rows and no room for a ninth (page 1 lies
   right behind it), so the PC build's main menu is a copy with nine: the eight, EXIT one row lower, and
   MODIFICATIONS in between, shaped as OPENING EDIT's row is (a label that is confirmed). The units that walk a
   page's rows take page 0 from here (047_option.h, OC_PAGE_PTR). Its label is a text of the port's (no entry of
   omenu), made when the screen opens; confirming it runs the screen of pc_mods_menu.h. */
enum { PCO_MODS_TEXT = 158, PCO_MODS_ROW = 7, PCO_MODS_SPECIAL = 30 };
typedef struct { OItem head; ORow row[9]; } OStage9;
unsigned char pc_ost0[sizeof(OStage9)] __attribute__((aligned(8)));
#define PCO_MAIN ((OStage9 *)pc_ost0)
static void PcModsLoop(int frame);
extern struct { u8 pad[0x1e1c]; int unlocked, opening; } pco_unlock __asm__("gstatus");

static void PcoMainPage(void)
{
    OStage9 *m = PCO_MAIN;
    int k, pitch = ost[0].row[1].main.y - ost[0].row[0].main.y;
    __builtin_memcpy(m, &ost[0], sizeof(OStage));
    m->row[8] = ost[0].row[7];
    m->row[8].main.y += pitch;
    for (k = 0; k < 7; k++)
        m->row[8].sub[k].y += pitch;
    m->row[PCO_MODS_ROW] = ost[0].row[6];
    m->row[PCO_MODS_ROW].main.msg = PCO_MODS_TEXT;
    m->row[PCO_MODS_ROW].main.special = PCO_MODS_SPECIAL;
    m->row[PCO_MODS_ROW].main.y = ost[0].row[7].main.y;
    for (k = 0; k < 7; k++)
        m->row[PCO_MODS_ROW].sub[k].y = ost[0].row[7].main.y;
    m->head.count = 9;
}

/* the row's place in the main menu as it is shown now: one row higher while OPENING EDIT is not there */
int *PcOptionModsItem(void)
{
    static int at[2];
    int pitch = ost[0].row[1].main.y - ost[0].row[0].main.y;
    at[0] = PCO_MAIN->row[PCO_MODS_ROW].main.x;
    at[1] = PCO_MAIN->row[PCO_MODS_ROW].main.y - (pco_unlock.opening ? 0 : pitch);
    return at;
}

/* OptionAdviceOnOff: the help line of a row of the main menu from MODIFICATIONS on (the table of help lines has
   eight places for a page); 0: the table's own */
char *PcOptionAdvice(int page, int tip)
{
    if (page != 0 || tip < PCO_MODS_ROW)
        return 0;
    return tip == PCO_MODS_ROW ? PcoAdviceText(PCM_TITLE_HELP) : advice_msg[0][7];
}

/* OptionInit, before it makes the table's texts: put the rows into the table (once: it is the image's data) */
extern int dw2_voice_src;
static int pco_voice_was;

void PcOptionSetup(void)
{
    int r, k, page;
    pco_on = 0;
    pco_default = -1;
    pco_voice_was = dw2_voice_src;
    for (r = 0; r < PCO_ROWS; r++) {
        pco_shown[r] = pco_built[r] = pco_copy[r][0] = pco_copy[r][1] = pco_slot[r] = -1;
        pco_label[r] = 0;
    }
    for (page = 0; page < 8; page++)
        pco_active[page] = 0;
    PcoMainPage();
    if (!PcoHost())
        return;
    PcoDynamic();
    PcoGraphicsPage();
    PcoMainPage();                                  /* (with GRAPHICS in SCREEN ADJUST's row) */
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
        pco_ps2[page] = *st;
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
            if (d->bar) {                           /* SOUND's volume row, with this label and no sound of it */
                *row = ost[3].row[d->bar];
                row->main.msg = PcoLabelText(r);
                row->main.count = d->count;
                row->main.special = 0;
                row->main.y = y0 + pitch * pco_slot[r];
                for (k = 0; k < 7; k++)
                    if (row->sub[k].type)
                        row->sub[k].y = row->main.y;
                advice_msg[page][pco_slot[r]] = PcoAdviceText(d->advice);
                continue;
            }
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
        pco_pc[page] = *st;
        pco_has[page] = 1;
    }
    pco_plain = -1;
    pco_on = 1;
}

/* OptionInit, after the table's texts: the label of MODIFICATIONS (the labels of the rows on the pages are made
   when their page comes up) */
void PcOptionBuilt(void)
{
    PcoDropText(PCO_MODS_TEXT);
    PcoMakeText(0, PCM_TITLE, &PCO_MAIN->row[PCO_MODS_ROW].main);
}

/* Save real profile values before the host restarts on the same row.
   The temporary PC option rows borrow slots from the profile. */
#include "dw2_game_status.h"
extern unsigned char pco_gstatus2[] __asm__("gstatus2") __attribute__((weak));
extern int dw2_pc_resume(void), dw2_pc_carry(int op, int slot, void *data, int size);
static int pco_resume;              /* frames until the run before is told that this screen is up */

static void PcoCarryOn(void)
{
    int r;
    for (r = 0; r < PCO_ROWS; r++)
        if (pco_slot[r] >= 0 && pco_active[pco_row[r].page] && pco_row[r].count) {
            *PcoValue(r) = pco_kept[r];
            pco_shown[r] = -1;
        }
    dw2_pc_carry(DW2_STORE_STATUS, DW2_PROFILE_SLOT, &gstatus, DW2_PROFILE_BYTES);
#if DW2_REGION >= DW2_REGION_US
    if (pco_gstatus2)
        dw2_pc_carry(DW2_STORE_STATUS, DW2_BATTLE_SLOT, pco_gstatus2, DW2_BATTLE_BYTES);
#endif
    dw2_host->set_setting(DW2_OPT_RESTART, 1);      /* (comes back only if the host could not start it) */
}

/* OptionInit: a run that carries on opens on the TEXT row of its page, as the game itself comes back to a page
   from OPENING EDIT */
void PcOptionResume(void)
{
    int r;
    if (!pco_on || !dw2_pc_resume())
        return;
    pco_resume = 8;
    for (r = 0; r < PCO_ROWS; r++)
        if (pco_row[r].dyn == PCO_DYN_TEXT && pco_slot[r] >= 0) {
            OC(int, 0x38d80) = pco_row[r].page;
            OC(int, OC_PAGE) = pco_row[r].page;
            OC(int, 0x38d78) = pco_row[r].page;
            OC(int, OC_TIP) = pco_slot[r];
        }
}

/* OptionVifTrans, whenever the option screen is drawn (its main loop, its fade in and out, and the loops of EDIT,
   RECORDS, MEMORY CARD and the rest, which all draw with it). A wide picture: the page's background picture
   (image 0: 640 wide, fading out to the left over the colour that fills the whole width) stands at the picture's
   right edge, not in the middle with its right edge cut off short of it. */
extern void dw2_gpu_wide_mark(const void *at, unsigned int size, int side);
void PcOptionDraw(void)
{
    if (!ocp || !PcoList(0)->head)
        return;
    dw2_gpu_wide_mark(PcoPacket(0, PcoList(0)->head->packet), 0x90, 1);
    dw2_gpu_wide_mark(PcoPacket(1, PcoList(0)->head->packet), 0x90, 1);
}

/* OptionLoop, every frame before the page is drawn */
extern int dw2_pc_wide(void);
#ifndef OC_PREV_PAGE
#define OC_PREV_PAGE 0x38da8
#endif
#ifndef OC_PREV_TIP
#define OC_PREV_TIP 0x38dac            /* (as OptionAdviceOnOff.c has it) the help line that is running */
#endif
void PcOptionFrame(int frame)
{
    int r, page;
    static int wide_was;
    if (!pco_on)
        return;
    /* (the help line starts again when the picture's width changes, to run across the new one) */
    if (pco_resume && !--pco_resume)
        dw2_host->set_setting(DW2_OPT_RESUME, 0);
    if (PcoHost() && dw2_host->version >= 9) {
        /* another text language, and the choice has rested on it a moment (going through the list starts
           nothing): that release's game in this one's place */
        static int waited, failed = -1;
        int want = dw2_host->setting(DW2_OPT_TEXT);
        if (want == DW2_REGION || want == failed) {
            waited = 0;
            if (want == DW2_REGION)
                failed = -1;
        } else if (++waited >= 45 && !pco_resume) {
            waited = 0;
            failed = want;
            PcoCarryOn();
        }
    }
    if (dw2_pc_wide() != wide_was) {
        wide_was = dw2_pc_wide();
        OC(int, OC_PREV_PAGE) = 8;
        OC(int, OC_PREV_TIP) = -1;
    }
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
        if (d->bar) {
            if (pco_shown[r] >= 0 && *value != pco_shown[r] && (unsigned int)*value < (unsigned int)d->count)
                dw2_host->set_setting(d->which, *value);            /* the pad changed it */
            *value = pco_shown[r] = dw2_host->setting(d->which);
            continue;
        }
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

/* OptionEnd: the option screen is left. Another text language was chosen: the host starts that release's game. */
extern int dw2_voice_src;           /* port/src/cdvd.c: the disc the voices come from now */
extern int InitSound(int stage, int player, int mode);
static int pco_voice_was;           /* ... and when the option screen opened (PcOptionSetup) */

void PcOptionLeave(void)
{
    if (PcoHost() && dw2_host->version >= 7)
        dw2_host->set_setting(DW2_OPT_RESTART, 1);
    /* Other voices were chosen: the sound tables are that disc's by now (cdvd.c dw2_voice_poll), but the menus'
       banks in sound memory are still the ones loaded with the title. Load them again, as the game does when it
       comes back to the title from a battle, so the next voice heard is already the chosen one. */
    if (dw2_voice_src != pco_voice_was) {
        pco_voice_was = dw2_voice_src;
        InitSound(0, 0, 0);
    }
}

/* OptionEditLoop, around the game's EDIT screen (CONTROLLER > EDIT). That screen leaves the page's rows
   where they are and puts the pad, its commands and its list beside and below them: there is no room for more
   rows than the PS2 page has. So while it is up the page is shown as the PS2 has it (the rows of the port off,
   DEFAULT and EXIT in their PS2 places), and as the PC build has it again after. */
extern void OCommandMsgOnOff(int, int, int, int, int);
static void PcoPageSwap(int page, const OStage *to)
{
    int f;
    for (f = 0; f < 2; f++)
        OCommandMsgOnOff(f, page, OC(int, OC_TIP), 0, 1);
    ost[page] = *to;
    for (f = 0; f < 2; f++)
        OCommandMsgOnOff(f, page, OC(int, OC_TIP), 1, 1);
}

void PcOptionEditOpen(void)
{
    int page = OC(int, OC_PAGE);
    if (!pco_on || page < 0 || page >= 8 || !pco_has[page] || pco_plain >= 0)
        return;
    PcoPageSwap(page, &pco_ps2[page]);
    pco_plain = page;
}

void PcOptionEditClose(void)
{
    if (pco_plain < 0)
        return;
    PcoPageSwap(pco_plain, &pco_pc[pco_plain]);
    pco_plain = -1;
}

/* OptionEditSubWindow: how far down these rows push what stands below a page's rows, in the screen's lines */
int PcOptionPageShift(int page)
{
    int r, n = 0;
    if (!pco_on || page < 0 || page >= 8 || pco_plain == page)
        return 0;
    for (r = 0; r < PCO_ROWS; r++)
        if (pco_row[r].page == page && pco_slot[r] >= 0)
            n++;
    return n * (ost[page].row[1].main.y - ost[page].row[0].main.y);
}

/* OCommandKageMake: the page a text number is a label of these rows on, or -1 */
int PcOptionRowPage(int n)
{
    int r = 0;
    while (r < PCO_ROWS && PcoLabelText(r) != n) r++;
    if (n == PCO_MODS_TEXT)
        return 0;                           /* MODIFICATIONS, on the main menu */
    if (!pco_on || r == PCO_ROWS || pco_slot[r] < 0)
        return -1;
    return pco_row[r].page;
}

/* OptionMainInput: a row was confirmed. DEFAULT is special 2 (GAME OPTIONS), 17 (CONTROLLER) and 9 (SOUND).
   Returns 1 when the row was one of these and ran a screen of its own (the frame is over then). */
int PcOptionConfirm(int frame, int menu, int special)
{
    if (menu == 0 && special == PCO_MODS_SPECIAL) {
        PcModsLoop(frame);
        return 1;
    }
    if (!pco_on || menu < 0 || menu >= 8 || pco_at[menu] < 0)
        return 0;
    if (special == 2 || special == 17 || special == 9)
        pco_default = menu;
    return 0;
}

#include "pc_mods_menu.h"            /* the MODIFICATIONS screen */

#endif
