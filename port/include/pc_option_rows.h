/* pc_option_rows.h: the PC build's rows on the option screen's GAME OPTIONS page (PC build only).

   Included by src/game_c/047_option/OptionInit.c under DW2_PLATFORM_PC, after that file's own declarations
   (OItem, ORow, OStage, OptionMessage, OptionMessageList, ost, omenu, OMsg2Vifgt). The option screen is a table
   (ost: eight pages of up to eight rows, each row a label and up to seven choices) that the game's own code
   draws, moves, fades and reads the pad for. The rows here are ordinary rows of that table, so they look and
   behave like DIFFICULTY above them: the same font, cursor, arrows, shadow, sounds and help line.

       RESOLUTION    640X448 ... 3840X2688      the internal resolution (dw2_host.h DW2_OPT_SCALE)
       FRAME RATE    30  60  120                DW2_OPT_FPS
       SCREEN MODE   WINDOW  FULL SCREEN  BORDERLESS      DW2_OPT_WINDOW
       VSYNC         OFF  ON                    DW2_OPT_VSYNC

   The table's own DEFAULT and EXIT rows move down below them. The settings are the host's (its dw2.ini); the
   table keeps a row's choice in gstatus, which is what the memory card saves, so the choices are written there
   only while the page is on the screen and follow the host every frame (its function keys change them too).

   Texts: a text of the table is omenu[n] with message id 97 + n; these rows use n = 77 to 94 (047_option.h
   OC_LISTS). The message pool has about a hundred glyphs to spare, which all the choices together would
   overrun, so only the choice a row shows has glyphs: they are made when the choice changes. */
#ifndef PC_OPTION_ROWS_H
#define PC_OPTION_ROWS_H
#include "dw2_host.h"

enum { PCO_PAGE = 1, PCO_FIRST = 1, PCO_ROWS = 4, PCO_LABEL = 77, PCO_CHOICE = 81, PCO_END = 76 };

typedef struct {
    const char *label, *advice;
    int which, count, text0;        /* the host's setting, the choices, and the first choice's text number */
    const char *text[6];
    int value[6];
} PcoRow;

static const PcoRow pco_row[PCO_ROWS] = {
    { "RESOLUTION", "Select the resolution the game is drawn at using the directional button.", DW2_OPT_SCALE, 6, 81,
      { "640X448", "1280X896", "1920X1344", "2560X1792", "3200X2240", "3840X2688" }, { 1, 2, 3, 4, 5, 6 } },
    { "FRAME RATE", "Select the frame rate using the directional button.", DW2_OPT_FPS, 3, 87,
      { "30", "60", "120" }, { 30, 60, 120 } },
    { "SCREEN MODE", "Select a window, the full screen or a borderless window using the directional button.",
      DW2_OPT_WINDOW, 3, 90, { "WINDOW", "FULL SCREEN", "BORDERLESS" }, { 0, 1, 2 } },
    { "VSYNC", "Turn vertical sync On/Off using the directional button.", DW2_OPT_VSYNC, 2, 93,
      { "OFF", "ON" }, { 0, 1 } },
};

extern char *advice_msg[9][8];
extern unsigned int OFontSize[3];

static int pco_on;                  /* the rows are in the table */
static int pco_shown[PCO_ROWS];     /* the choice last written to gstatus, -1: none */
static int pco_built[PCO_ROWS];     /* the choice whose text has glyphs, -1: none */
static int pco_copy[PCO_ROWS];      /* the packet frame those glyphs were made in, until the other one has them */
static int pco_default;             /* DEFAULT was chosen on the page */

static __inline__ int *PcoValue(void *status) { return (int *)status + PCO_PAGE * 8 + PCO_FIRST; }
static __inline__ OptionMessageList *PcoList(int id) { return (OptionMessageList *)(ocp + OC_OFS(0x38eec + OC_GROW)) + id; }
static __inline__ u8 *PcoPacket(int frame, int index) { return ocp + 0x140 + frame * OC_FRAME_SIZE + index * 0x90; }

static int PcoHost(void)
{
    return dw2_host && dw2_host->version >= 4 && dw2_host->setting && dw2_host->set_setting;
}

/* how many of a row's choices the host can do now */
static int PcoCount(int r)
{
    const PcoRow *d = &pco_row[r];
    int n = d->count, max;
    if (d->which == DW2_OPT_SCALE) {
        max = dw2_host->setting(DW2_OPT_SCALE_MAX);
        while (n > 1 && d->value[n - 1] > max) n--;
    } else if (d->which == DW2_OPT_FPS) {
        max = dw2_host->setting(DW2_OPT_FPS_MAX);
        while (n > 1 && d->value[n - 1] > max) n--;
    }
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

static void PcoDrop(int r)
{
    OptionMessageList *list;
    OptionMessage *m, *next;
    if (pco_built[r] < 0)
        return;
    list = PcoList(pco_row[r].text0 + pco_built[r] + 97);
    for (m = list->head; m; m = next) {
        int packet = m->packet;     /* a pool entry keeps its packet */
        next = m->next;
        memset(m, 0, sizeof *m);
        m->packet = packet;
    }
    list->head = 0;
    list->flags = 0;
    pco_built[r] = -1;
    pco_copy[r] = -1;
}

static void PcoText(int frame, int r, int k)
{
    OItem *c = &ost[PCO_PAGE].row[PCO_FIRST + r].sub[k];
    PcoDrop(r);
    OMsg2Vifgt(frame, (char *)pco_row[r].text[k], c->font_size, c->font, c->x, c->y, 0, 1, c->msg + 97, OC_POOL_SPLIT);
    pco_built[r] = k;
    pco_copy[r] = frame;
}

/* OptionInit's text of a table entry */
static char *PcOptionText(int n)
{
    if (n >= PCO_LABEL && n < PCO_LABEL + PCO_ROWS)
        return (char *)pco_row[n - PCO_LABEL].label;
    return n < PCO_END ? omenu[n] : 0;     /* a choice: PcoText makes it when it is the one shown */
}

/* OptionInit, before it makes the table's texts: put the rows into the table (once: it is the image's data) */
void PcOptionSetup(void)
{
    OStage *st = &ost[PCO_PAGE];
    int r, k;
    pco_on = 0;
    pco_default = 0;
    for (r = 0; r < PCO_ROWS; r++)
        pco_shown[r] = pco_built[r] = pco_copy[r] = -1;
    if (!PcoHost())
        return;
    if (st->row[PCO_FIRST].main.msg != PCO_LABEL) {
        ORow first = st->row[0], reset = st->row[1], leave = st->row[2], end = st->row[3];
        OItem unused = first.sub[6];
        int y0 = first.main.y, pitch = reset.main.y - y0, right, len;
        unsigned int advance = OC_GW(OFontSize[first.sub[0].font_size]);
        for (len = 0; omenu[first.sub[0].msg][len]; len++)
            ;
        right = first.sub[0].x + (int)advance * len;    /* the choices end in one column */
        for (r = 0; r < PCO_ROWS; r++) {
            const PcoRow *d = &pco_row[r];
            ORow *row = &st->row[PCO_FIRST + r];
            row->main = first.main;
            row->main.count = d->count;
            row->main.msg = PCO_LABEL + r;
            row->main.y = y0 + pitch * (PCO_FIRST + r);
            for (k = 0; k < 7; k++) {
                OItem *c = &row->sub[k];
                if (k >= d->count) {
                    *c = unused;
                    continue;
                }
                *c = first.sub[0];
                for (len = 0; d->text[k][len]; len++)
                    ;
                c->msg = d->text0 + k;
                c->x = right - (int)advance * len;
                c->y = row->main.y;
            }
            advice_msg[PCO_PAGE][PCO_FIRST + r] = (char *)d->advice;
        }
        st->row[PCO_FIRST + PCO_ROWS] = reset;
        st->row[PCO_FIRST + PCO_ROWS].main.y = y0 + pitch * (PCO_FIRST + PCO_ROWS);
        st->row[PCO_FIRST + PCO_ROWS + 1] = leave;
        st->row[PCO_FIRST + PCO_ROWS + 1].main.y = y0 + pitch * (PCO_FIRST + PCO_ROWS + 1);
        st->row[PCO_FIRST + PCO_ROWS + 2] = end;
        st->head.count += PCO_ROWS;
        advice_msg[PCO_PAGE][PCO_FIRST + PCO_ROWS + 1] = advice_msg[PCO_PAGE][2];
        advice_msg[PCO_PAGE][PCO_FIRST + PCO_ROWS] = advice_msg[PCO_PAGE][1];
        for (r = 0; r < PCO_ROWS; r++)
            advice_msg[PCO_PAGE][PCO_FIRST + r] = (char *)pco_row[r].advice;
    }
    pco_on = 1;
}

/* OptionInit, after the table's texts (packet frame 0, which it then copies to frame 1): the choices shown */
void PcOptionBuilt(void)
{
    int r;
    if (!pco_on)
        return;
    for (r = 0; r < PCO_ROWS; r++) {
        PcoText(0, r, PcoChoice(r));
        pco_copy[r] = -1;
    }
}

/* OptionLoop, every frame before the page is drawn */
void PcOptionFrame(int frame)
{
    int *value = PcoValue(&gstatus), *init = PcoValue(&gstatus_init);
    int r;
    if (!pco_on)
        return;
    for (r = 0; r < PCO_ROWS; r++)
        if (pco_copy[r] >= 0 && pco_copy[r] != frame && pco_built[r] >= 0) {
            OptionMessage *m = PcoList(pco_row[r].text0 + pco_built[r] + 97)->head;
            for (; m; m = m->next)
                __builtin_memcpy(PcoPacket(frame, m->packet), PcoPacket(pco_copy[r], m->packet), 0x90);
            pco_copy[r] = -1;
        }
    if (pco_default) {                      /* the table's DEFAULT put its own values into the rows */
        pco_default = 0;
        dw2_host->set_setting(DW2_OPT_SCALE, 0);
        dw2_host->set_setting(DW2_OPT_FPS, 60);
        dw2_host->set_setting(DW2_OPT_WINDOW, 0);
        dw2_host->set_setting(DW2_OPT_VSYNC, 0);
        for (r = 0; r < PCO_ROWS; r++)
            pco_shown[r] = -1;
    }
    if (OC(int, OC_PAGE) != PCO_PAGE && OC(int, 0x38d80) != PCO_PAGE) {
        for (r = 0; r < PCO_ROWS; r++) {    /* not on the screen: gstatus as the PS2 game has it */
            value[r] = init[r];
            pco_shown[r] = -1;
        }
        return;
    }
    for (r = 0; r < PCO_ROWS; r++) {
        const PcoRow *d = &pco_row[r];
        int n = PcoCount(r), k;
        ost[PCO_PAGE].row[PCO_FIRST + r].main.count = n;
        if (pco_shown[r] >= 0 && value[r] != pco_shown[r] && (unsigned int)value[r] < (unsigned int)n)
            dw2_host->set_setting(d->which, d->value[value[r]]);    /* the pad changed it */
        k = PcoChoice(r);
        value[r] = pco_shown[r] = k;
        if (pco_built[r] != k)
            PcoText(frame, r, k);
    }
}

/* OptionMainInput: a row was confirmed */
void PcOptionConfirm(int menu, int special)
{
    if (pco_on && menu == PCO_PAGE && special == 2)
        pco_default = 1;
}

#endif
