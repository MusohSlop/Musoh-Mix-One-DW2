/* pc_mods_menu.h: the MODIFICATIONS page of OPTION, included by pc_option_rows.h in OptionInit.c.

   The title and the exit prompt use the option table. The changing rows use GAME OPTIONS' label and
   choice fonts, positions, shadows and cursors. Record their glyphs as we build them. The table's
   shared message pool cannot hold nine long labels alongside the other pages and their animations.
   The game still owns the names, help window, sounds, settings and save file. */
#ifndef PC_MODS_MENU_H
#define PC_MODS_MENU_H
#include "pc_mod_settings.h"
#include "pc_mods_text.h"
#include "dw2_setprim_rec.h"
#include "dw2_prompts_draw.h"

extern char *chara_name[256];
extern volatile u64 pad_tr, pad_rp;
extern int gResV_div, gScreenX;
extern void KPutsStandard(void), KPutsClear(void), KPutsVifTrans(void);
extern int KPutsLoop(char *), KPutsLoopChk(void), KPutsLoopClear(void);
#if DW2_REGION == DW2_REGION_JP
extern void KWindowSize(int, int), KWindowPos(int, int), KWindowSetCentering(int);
extern void KWindowMojiSize(OC_MOJI_PARAMS), KPutsPlconClear(int), KPutsPlMozaikuOnOff(int, int);
extern void KPutsFade(unsigned int, int, int);
extern int KPuts(const char *);
#endif
extern void OptionAdviceStandard(void), OptionCsr1Put(int, int), OptionCsr23Put(int, int), OptionCsr23FreePut(int, int, int, int, int);
extern void PcOptionCsr1At(int frame, int enabled, int x, int y);
extern int PcOptionMeterWidth(void);
extern void PcOptionMeter(int frame, int meter, int x, int y, int percent, int alpha);
extern void OptionSetAnimeCommandFade(int, int, int, int), OCommandMsgSetAnime(int, int, int, int, int, int, int);
extern void OCommandMsgSetPos(int, int, int, int, int), OptionAnimeBackElastic(int), OptionAnimeCommandMsg(int);
extern void OptionVifTrans(int), kSndWrapFlush(int), OSeMove(void), OSeBatsu(void);
extern void OptionAnimeCommandMsgFade(int, int *, u64 *);
extern unsigned char ToUpper(unsigned char);
#if DW2_REGION >= DW2_REGION_EU
extern int OMakeMsgVifgt2(int, OptionMessagePacket *, unsigned int, unsigned int, int, int, int);
#else
extern int OMakeMsgVifgt(int, OptionMessagePacket *, unsigned int, int, int, int);
#endif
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

enum { PCM_VISIBLE = 9, PCM_FADE = OC_FR(16) };
#if DW2_REGION >= DW2_REGION_EU
enum { PCM_EXIT_Y = 408 };
#else
enum { PCM_EXIT_Y = 376 };
#endif

typedef struct {
    const char *label;
    char value[96];
    int y, label_width, value_width, meter, percent, locked;
#if DW2_REGION == DW2_REGION_JP
    int name_handle;
#endif
} PcmLine;

static int pcm_cat, pcm_sel = -1, pcm_top;   /* selected row within a category, -1 for the category itself */
static int pcm_rows[PCM_ROWS], pcm_n;
static const char *pcm_helped;
static int pcm_dirty;
static PcmLine pcm_line[1 + PCM_VISIBLE];    /* category, then the visible settings */
static int pcm_count, pcm_right, pcm_meter_x;

static void PcmCollect(void)
{
    int r;
    pcm_n = 0;
    for (r = 0; r < PCM_ROWS; r++)
        if (pcm_row[r].category == pcm_cat)
            pcm_rows[pcm_n++] = r;
}

/* Modes store their zero-based index. Game lists keep the original values. */
static int PcmCount(const PcmRow *r)
{
    if (r->list >= PCM_LIST_MODE) return pcm_modes[r->list - PCM_LIST_MODE].count;
    switch (r->list) {
    case PCM_LIST_PERCENT: return 101;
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
    if (!k || r->list == PCM_LIST_NONE || r->list == PCM_LIST_PERCENT || r->list >= PCM_LIST_MODE)
        return k;
    if (r->list == PCM_LIST_NPC)
        return PCM_NPC_FIRST + k - 1;
    return PcmList(r)[k - 1].value + 1;
}

static int PcmChoiceOf(const PcmRow *r)
{
    int v = dw2_mods[r->id], n = PcmCount(r), k;
    if (r->list == PCM_LIST_PERCENT)
        return v < 0 ? 0 : v > 100 ? 100 : v;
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
    if (r->list == PCM_LIST_PERCENT) {
        if (k == 100) out[n++] = '1';
        if (k >= 10) out[n++] = '0' + k / 10 % 10;
        out[n++] = '0' + k % 10;
        out[n++] = '%';
        out[n] = 0;
    } else if (r->list >= PCM_LIST_MODE) {
        PcmAppend(out, &n, size, pcm_modes[r->list - PCM_LIST_MODE].text[k]);
    } else if (r->id == MOD_HIGHER_AI && !k && MOD(VERY_HARD)) {
        PcmAppend(out, &n, size, PCM_PARTIAL);
    } else if (!k) {
        PcmAppend(out, &n, size, PCT_OFF);
    } else if (r->list == PCM_LIST_NONE) {
        PcmAppend(out, &n, size, PCT_ON);
    } else if (r->list == PCM_LIST_NPC) {
        int id = PcmStored(r, k), d;
        if (chara_name[id]) PcmAppend(out, &n, size, chara_name[id]);
        if (id >= 0x80 || !n) {        /* shared or empty names, including the two unnamed officer slots */
#if DW2_REGION == DW2_REGION_JP
            char num[] = "\201\100\202\117\202\117\202\117";    /* a full-width space and three full-width digits */
            for (d = 0; d < 3; d++)
                num[3 + 2 * d] = (char)(0x4f + (id / (d == 0 ? 100 : d == 1 ? 10 : 1)) % 10);
#else
            char num[] = " 000";
            for (d = 0; d < 3; d++)
                num[1 + d] = (char)('0' + (id / (d == 0 ? 100 : d == 1 ? 10 : 1)) % 10);
#endif
            PcmAppend(out, &n, size, n ? num : num + (DW2_REGION == DW2_REGION_JP ? 2 : 1));
        }
    } else {
        const PcmChoice *c = &PcmList(r)[k - 1];
        PcmAppend(out, &n, size, c->chara >= 0 ? chara_name[c->chara] : c->name);
    }
}

static int PcmLength(const char *s)
{
    int n = 0;
    while (s[n]) n++;
    return n;
}

#if DW2_REGION == DW2_REGION_JP
/* Japanese names in chara_name use the game's full-width character set.
   Keep them in the native text window, in the same column as other choices. */
static void PcmDropNames(void)
{
    int i;
    for (i = 0; i < pcm_count; ++i) {
        if (pcm_line[i].name_handle != OC_NO_TEXT)
            KPutsPlconClear(pcm_line[i].name_handle);
        pcm_line[i].name_handle = OC_NO_TEXT;
    }
}

static void PcmName(PcmLine *line)
{
    char name[100];
    int n = 0;
    PcmAppend(name, &n, sizeof name, "\033FB");
    PcmAppend(name, &n, sizeof name, line->value);
    KPutsStandard();
    KWindowSize(line->value_width + 4, 24);
    KWindowPos(pcm_right - line->value_width, line->y);
    KWindowSetCentering(0);
    KWindowMojiSize(16);
    line->name_handle = KPuts(name);
    KPutsPlMozaikuOnOff(line->name_handle, 1);
}
#endif

/* Use DIFFICULTY as the template, as PcOptionSetup does for GRAPHICS.
   The longest toggle text determines the name's limit even when the short
   choice is showing. A change of value must never move the label. */
static void PcmLayout(void)
{
    const ORow *model = &ost[1].row[0];
    const OItem *key = &model->main, *value = &model->sub[0];
    int pitch = ost[1].row[1].main.y - key->y;
    int step = OC_GW(OFontSize[value->font_size]);
    int i, room;
#if DW2_REGION == DW2_REGION_JP
    PcmDropNames();
#endif
    pcm_right = value->x + step * PcmLength(omenu[value->msg]);
    pcm_meter_x = pcm_right - 4 * step - 8 - PcOptionMeterWidth();
    room = pcm_right - key->x - 44;    /* the left arrow needs 28 pixels and a gap */
    pcm_count = 1 + (pcm_n - pcm_top < PCM_VISIBLE ? pcm_n - pcm_top : PCM_VISIBLE);
    for (i = 0; i < pcm_count; ++i) {
        PcmLine *line = &pcm_line[i];
        int n = 0, reserve;
        line->meter = line->locked = 0;
        if (!i) {
            line->label = PCM_CATEGORY;
            PcmAppend(line->value, &n, sizeof line->value, pcm_category[pcm_cat]);
            reserve = 15;
        } else {
            const PcmRow *r = &pcm_row[pcm_rows[pcm_top + i - 1]];
            int choice = PcmChoiceOf(r);
            line->label = r->label;
            PcmValueText(r, choice, line->value, sizeof line->value);
            line->locked = dw2_mods_lock(r->id);
            reserve = r->list == PCM_LIST_NONE ? 3 : 13;
            if (r->id == MOD_HIGHER_AI) reserve = PcmLength(PCM_PARTIAL);
            if (r->list >= PCM_LIST_MODE) {
                const PcmMode *mode = &pcm_modes[r->list - PCM_LIST_MODE];
                int k;
                reserve = 0;
                for (k = 0; k < mode->count; ++k) {
                    int len = PcmLength(mode->text[k]);
                    if (len > reserve) reserve = len;
                }
            }
            if (r->list == PCM_LIST_PERCENT) {
                line->meter = r->id == MOD_UNIT_PERCENT ? 1 : 2;
                line->percent = choice;
                reserve = (pcm_right - pcm_meter_x + step - 1) / step;
            }
        }
        line->y = key->y + pitch * i;
        line->label_width = PcmLength(line->label) * OC_GW(OFontSize[key->font_size]);
        if (line->label_width > room - reserve * step)
            line->label_width = room - reserve * step;
        n = PcmLength(line->value);
#if DW2_REGION == DW2_REGION_JP
        line->name_handle = OC_NO_TEXT;
        if ((u8)line->value[0] >= 0x80) {
            line->value_width = n / 2 * 16;
            PcmName(line);
            continue;
        }
#endif
        line->value_width = n * step;
        if (line->value_width > room - line->label_width)
            line->value_width = room - line->label_width;
    }
    pcm_dirty = 0;
}

/* a line's letters kept for the button prompts (dw2_prompts_draw.h) instead of drawn, while pcm_keep is not -1 */
enum { PCM_KEEP = 96 };
static u64 pcm_kept[PCM_KEEP][14];
static u16 pcm_code[PCM_KEEP];
static int pcm_keep = -1;

static void PcmGlyph(int frame, u64 *w, int shadow, int fade, int code)
{
    if (shadow)     /* OCommandKageMake */
        w[2] = w[5] = w[8] = w[11] = 0x180101010ULL;
    if (fade < PCM_FADE) {
        int anim[10] = {1, 2, 0, 128, (int)w[1], 0, 0, 0, PCM_FADE, fade};
        OptionAnimeCommandMsgFade(frame, anim, w);
    }
    if (pcm_keep >= 0) {
        if (pcm_keep < PCM_KEEP) {
            pcm_code[pcm_keep] = (u16)code;
            memcpy(pcm_kept[pcm_keep++], w, sizeof pcm_kept[0]);
        }
        return;
    }
    d2_tag(0, 0);
    d2s_gourtex_words(w);
    d2_tag_end();
}

/* Same character conversion and glyph builders as OMsg2Vifgt. Keep the
   normal height and fit just the horizontal advance for long captions.
   The scratch packet is consumed by the recorder before the next glyph. */
static void PcmLetters(int frame, const OItem *item, const char *s, int x, int y, int width, int shadow, int fade)
{
    int height = OFontSize[item->font_size], count = PcmLength(s), i;
    for (i = 0; i < count; ++i) {
        OptionMessagePacket p;
        u64 *w = p.words + 4;
        int c = ToUpper((u8)s[i]);
        int at = i * width / count, advance = (i + 1) * width / count - at;
#if DW2_REGION >= DW2_REGION_EU
        /* PAL replaced the % cell with accented letters. Use two small
           zeroes and a slanted I from that same gold number font. */
        if (c == '%') {
            int half = advance / 2;
            if (OMakeMsgVifgt2('0', &p, half, 8, item->font, x + at, y))
                PcmGlyph(frame, w, shadow, fade, c);
            if (OMakeMsgVifgt2('0', &p, half, 8, item->font, x + at + half, y + 8))
                PcmGlyph(frame, w, shadow, fade, c);
            if (OMakeMsgVifgt2('I', &p, half, height, item->font, x + at, y)) {
                w[4] += half * 16;
                w[7] += half * 16;
                PcmGlyph(frame, w, shadow, fade, c);
            }
            continue;
        }
        if (!OMakeMsgVifgt2(c, &p, advance, height, item->font, x + at, y)) continue;
#else
        if (!OMakeMsgVifgt(c, &p, height, item->font, x + at, y)) continue;
        /* On these releases the builder makes square quads. Adjust the
           two right vertices only, keeping the whole texture cell. */
        w[7] -= (height - advance) * 16;
        w[13] -= (height - advance) * 16;
#endif
        PcmGlyph(frame, w, shadow, fade, c);
    }
}

static void PcmText(int frame, const OItem *item, const char *s, int x, int y, int width, int shadow, int fade)
{
    if (dw2_prompts_on()) {
        dw2_prompt_line line = { 0, (u64 *)(ocp + 0xa0) + 4, 8, gResV_div, 1, 0, gScreenX, 0, 0, 0 };
        dw2_prompt_glyph g[PCM_KEEP];
        int i, n;
        pcm_keep = 0;
        PcmLetters(frame, item, s, x, y, width, shadow, fade);
        n = pcm_keep;
        pcm_keep = -1;
        for (i = 0; i < n; ++i) {
            g[i].name = 0;
            g[i].w = pcm_kept[i];
            g[i].code = &pcm_code[i];
            g[i].n = 1;
            g[i].x = 0;
        }
        if (dw2_prompts_text(&line, g, n)) return;
    }
    PcmLetters(frame, item, s, x, y, width, shadow, fade);
}

static int PcmSelectedLine(void)
{
    return pcm_sel < 0 ? 0 : pcm_sel - pcm_top + 1;
}

static void PcmDrawRows(int frame, int fade)
{
    const ORow *model = &ost[1].row[0];
    int i, x = model->main.x;
    d2_open_inline();
    d2s_env_words(ocp + 0xa0, 8);   /* OptionVifTrans's second environment, for the option letters */
    for (i = 0; i < pcm_count; ++i) {
        const PcmLine *line = &pcm_line[i];
        int opacity = line->locked ? (fade * 9 + 8) / 16 : fade;
        int raised = !line->locked && i == PcmSelectedLine() && fade == PCM_FADE;
        if (raised)
            PcmText(frame, &model->main, line->label, x + 2, line->y + 2, line->label_width, 1, fade);
        PcmText(frame, &model->main, line->label, x - raised, line->y - raised, line->label_width, 0, opacity);
#if DW2_REGION == DW2_REGION_JP
        if (line->name_handle != OC_NO_TEXT) continue;
#endif
        PcmText(frame, &model->sub[0], line->value, pcm_right - line->value_width, line->y, line->value_width, 0, opacity);
    }
    d2_close(gVif1Packet[frame]);
}

static void PcmCategory(int step)
{
    pcm_cat = (pcm_cat + PCM_CATEGORIES + step) % PCM_CATEGORIES;
    PcmCollect();
    pcm_top = 0;
    if (pcm_sel >= pcm_n)
        pcm_sel = pcm_n - 1;
    pcm_dirty = 1;
    OSeMove();
}

static void PcmChange(int step)
{
    const PcmRow *r = &pcm_row[pcm_rows[pcm_sel]];
    int n = PcmCount(r), k = PcmChoiceOf(r);
    if (r->list == PCM_LIST_PERCENT) {
        int next = k + step;
        if (next < 0) next = 0;
        if (next >= n) next = n - 1;
        if (next == k) return;
        k = next;
    } else {
        k = ((k + step) % n + n) % n;
    }
    if (!dw2_mods_set(r->id, PcmStored(r, k))) return;
    pcm_dirty = 1;
    OSeMove();
}

/* Let the player highlight a dimmed setting to see what controls it. */
static const char *PcmAdvice(void)
{
    const PcmRow *row;
    if (pcm_sel < 0) return PCM_CATEGORY_HELP;
    row = &pcm_row[pcm_rows[pcm_sel]];
    switch (dw2_mods_lock(row->id)) {
    case DW2_MOD_ALL_UNITS: return PCM_COUNT_HELP;
    case DW2_MOD_HIDDEN_MAP: return PCM_HUD_HELP;
    case DW2_MOD_AGGRESSIVE: return PCM_AI_HELP;
    case DW2_MOD_VERY_HARD: return PCM_HARD_HELP;
    case DW2_MOD_BOTH_PRESETS: return PCM_BOTH_HELP;
    }
    if (row->id == MOD_HIGHER_AI && MOD(VERY_HARD)) return PCM_PARTIAL_HELP;
    return row->help;
}

static void PcmHelp(void)
{
    const char *want = PcmAdvice();
    if (want == pcm_helped && KPutsLoopChk()) return;
    OptionAdviceStandard();
    KPutsLoop((char *)want);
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

static void PcmDraw(int frame, int fade)
{
    const PcmLine *sel;
    int cursor = fade == PCM_FADE, width;
    if (pcm_dirty) PcmLayout();
    sel = &pcm_line[PcmSelectedLine()];
    OCommandMsgOnOff(frame, 0, OC(int, OC_TIP), 0, 1);
    PcmMessage(frame, PCO_MODS_TEXT + 97, 16, 20, 2);
    PcmMessage(frame, 61 + 97, (640 - PcmLength(omenu[61]) * (int)OC_GW(OFontSize[0])) / 2, PCM_EXIT_Y, 0);
    PcOptionCsr1At(frame, cursor, ost[1].row[0].main.x - 1, sel->y - 1);
    width = sel->meter ? pcm_right - pcm_meter_x : sel->value_width;
    OptionCsr23FreePut(frame, cursor && !sel->locked, pcm_right - width - 28, sel->y - 2 * gResV_div, width + 36);
}

static void PcmSpin(int frame, int fade)
{
    int i;
    OptionAnimeBackElastic(frame);
    OptionAnimeCommandMsg(frame);
    OC(int, OC_TICKS)++;
    for (i = 0; i < pcm_count && fade > 0; ++i) {
        const PcmLine *line = &pcm_line[i];
        if (line->meter)
            PcOptionMeter(frame, line->meter, pcm_meter_x, line->y, line->percent, fade * 128 / PCM_FADE);
    }
    OptionVifTrans(frame);
    for (i = 6; i <= 13; ++i) PcoList(i)->flags = 0;
    if (fade > 0) PcmDrawRows(frame, fade);
    KPutsVifTrans();
    kSndWrapFlush(1);
}

/* A shoulder button can move from the end of a long list into
   another category whose selected row is also below the first page. */
static void PcmScroll(void)
{
    int old = pcm_top;
    if (pcm_sel < 0) pcm_top = 0;
    else if (pcm_sel < pcm_top) pcm_top = pcm_sel;
    else if (pcm_sel >= pcm_top + PCM_VISIBLE) pcm_top = pcm_sel - PCM_VISIBLE + 1;
    if (pcm_top != old) pcm_dirty = 1;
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
        pcm_sel = pcm_sel < 0 ? pcm_n - 1 : pcm_sel - 1;
        OSeMove();
        return 0;
    }
    if (rp & PCM_DOWN) {
        pcm_sel = pcm_sel + 1 < pcm_n ? pcm_sel + 1 : -1;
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
    const int *place = PcOptionModsItem();
    int id = PCO_MODS_TEXT + 97, first, x = place[0], y = place[1];
    int fade = 0, done = 0;
    pcm_count = 0;
    pcm_helped = 0;
    pcm_dirty = 1;
    PcmCollect();
    if (pcm_sel >= pcm_n)
        pcm_sel = pcm_n - 1;
    PcmScroll();
    OptionCsr1Put(frame, 0);
    OptionCsr23Put(frame, 0);
    OptionAdviceOnOff(frame, 0, 65535);
    OptionSetAnimeCommandFade(frame, 1, 0, id);
    OCommandMsgSetAnime(frame, id, 4, x, y, 16, 20);
    for (first = 1; PcoList(id)->head && PcoList(id)->head->animation[1].active; first = 0) {
        if (!first) {
            frame = wait_vsync();
            if (OptionAbort())
                break;
        }
        PcmSpin(frame, 0);
    }
    while (!done) {
        frame = wait_vsync();
        if (OptionAbort())
            break;
        done = PcmInput();
        PcmScroll();
        if (fade < PCM_FADE) ++fade;
        PcmDraw(frame, fade);
        PcmHelp();
        PcmSpin(frame, fade);
    }
    dw2_mods_save();
    frame = wait_vsync();
    OptionCsr23FreePut(frame, 0, 0, 0, 0);
    PcOptionCsr1At(frame, 0, 0, 0);
    if (KPutsLoopChk())
        KPutsLoopClear();
    PcoList(61 + 97)->flags = 0;
#if DW2_REGION == DW2_REGION_JP
    {
        int i;
        for (i = 0; i < pcm_count; ++i)
            if (pcm_line[i].name_handle != OC_NO_TEXT)
                KPutsFade(pcm_line[i].name_handle, 1, PCM_FADE);
    }
#endif
    OptionSetAnimeCommandFade(frame, 2, 0, id);
    OCommandMsgSetAnime(frame, id, 3, 16, 20, x - 1, y - 1);
    for (first = 1; PcoList(id)->head && PcoList(id)->head->animation[1].active; first = 0) {
        if (!first) {
            frame = wait_vsync();
            if (OptionAbort())
                break;
        }
        if (fade > 0) --fade;
        PcmSpin(frame, fade);
    }
    KPutsClear();
    KPutsStandard();
    OC(int, OC_PREV_PAGE) = 8;                  /* (the main menu's help line starts again) */
    OC(int, 0x38d78) = 0;                       /* previous page, page, next page: the main menu, and nothing pending */
    OC(int, OC_PAGE) = 0;
    OC(int, 0x38d80) = 0;
}
#endif
