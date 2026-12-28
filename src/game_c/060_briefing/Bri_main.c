#include "frame_parity.h"
/* briefing.c: menu state machine and loading camera transitions.
 * Camera interpolation expands the exact g_cosPos/g_sinPos siblings. The packet
 * portions still use byte views. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
typedef float f32; typedef double f64;
typedef int s128 __attribute__((mode(TI))); typedef unsigned int u128 __attribute__((mode(TI)));
#define NULL ((void *)0)
#include "ee_macros.h"
#include "060_briefing.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#include "pc_battle_menu.h"
struct PcPauseMenu dw2_pause_menu;

/* Start still targets Fight. Only up/down can reach the extra pause row. */
#define BRI_NAV_COUNT (brbuf->menu_count + (brbuf->mode6618 == 1))
#else
#define BRI_NAV_COUNT brbuf->menu_count
#endif
#define BRI_FIELD(p,t,o) (*(t)((char *)(p)+(o)))
void Bri_draw();                          /* extern */
s32 Bri_fade_loop();                         /* extern */
void Bri_set();                                  /* extern */
s32 CheckSectorReadList(); /* extern */
void FlushCache();                        /* extern */
void KPutsFade();           /* extern */
void KPutsPlAlphaSet(unsigned int, unsigned int, int);
void KPutsSeatFlagChg();             /* extern */
void KPutsVifTrans();                            /* extern */
s32 NowBgmVolumGet();                        /* extern */
int OMakeMsgVifgt(int, void *, unsigned, int, int, int);
void briefing_se(); /* extern */
s32 check_on_game();                        /* extern */
s32 fade_proc();                         /* extern */
void fade_start();      /* extern */
void g_all_clear_font_moji();              /* extern */
s32 g_get_blink();                      /* extern */
void g_kPutsLoopClear();             /* extern */
void g_set_briefing_stagename();           /* extern */
s32 g_strlen2();                   /* extern */
void get_jh_id();           /* extern */
void kSndWrapBGMvolume(); /* extern */
void kSndWrapFlush();                     /* extern */
void msVoiceOff();                   /* extern */
void msVoiceOn(); /* extern */
void sceVif1PkRef(); /* extern */
s32 set_BriLoopMoji();         /* extern */
void set_briefing_model();                /* extern */
void set_butaijyoho();                        /* extern */
void set_etc_moji();                             /* extern */
s32 set_j_bu();                                  /* extern */
void set_j_gun();                             /* extern */
void set_j_moji();                            /* extern */
void set_j_syo();                             /* extern */
void set_jr_moji();                        /* extern */
void set_menu_VS();                       /* extern */
void set_menu_item_moji();                       /* extern */
void set_menu_moji();                            /* extern */
void set_objalpha();             /* extern */
void set_seigenjikan();                   /* extern */
void set_sh_moji();                              /* extern */
int wait_vsync(void);                               /* extern */
extern int OFontSize[3];
extern struct { float x, y, z, h; } bf_sh_cam[];

extern s32 counter_345;
extern unsigned char gVif1Packet[2][32];
extern u64 (*gulClutData)[4];
extern unsigned char maindata[];
#if DW2_REGION == DW2_REGION_FR
static const char loading_text[] __attribute__((section(".rodata.loading"))) = "CHARGEMENT EN COURS";
#elif DW2_REGION == DW2_REGION_DE
static const char loading_text[] __attribute__((section(".rodata.loading"))) = "LADEVORGANG L[UFT"; /* [ is the font's A umlaut */
#else
static const char loading_text[] __attribute__((section(".rodata.loading"))) = "NOW LOADING";
#endif

static __inline__ float cos_position(float start, float end, float rate)
{
    if (rate > 1.0f) rate = 1.0f;
    if (rate < 0.0f) rate = 0.0f;
    return start + (end - start) * (1.0f - ee_vu0_cos(rate * 3.1415927f)) * 0.5f;
}
static __inline__ float sin_position(float start, float end, float rate)
{
    if (rate > 1.0f) rate = 1.0f;
    if (rate < 0.0f) rate = 0.0f;
    return start + (end - start) * ee_vu0_sin(rate * 1.5707964f);
}
static __inline__ float line_position(float start, float end, float rate)
{
    if (rate > 1.0f) rate = 1.0f;
    if (rate < 0.0f) rate = 0.0f;
    return start + (end - start) * rate;
}

static __inline__ int general_marker(int side, int general)
{
    int index, count = side == 0 ? 0 : 12;
    for (index = 0; index < 12; index++) {
        if (check_on_game(side, index) >= 5) {
            if (index == general) break;
            count++;
        }
    }
    return count;
}

static __inline__ void make_loading_glyphs(u64 *packet, int font, int x, int y,
                                           const char *text, int count, u64 palette)
{
    int i, length;
    char ch;
    length = g_strlen2(text);
    for (i = 0; i < count; i++) {
        if (i < length) ch = *text++;
        else ch = 32;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        FlushCache(0);
#endif
        OMakeMsgVifgt((unsigned char)ch, packet, OFontSize[font], font, x, y);
        packet[5] = 860;
        packet[4] = (packet[4] & 0xfff8001fffffffffULL) |
                    ((gulClutData[(int)palette][0] >> 6) << 37);
        x += OFontSize[font];
        packet += 18;
    }
}

typedef struct BriGVtx { u64 rgba; u64 xyz; } BriGVtx;
typedef struct BriGour { u64 tag; BriGVtx v[4]; u64 pad48; } BriGour;
typedef struct BriSprt { u64 tag[2]; u64 rgba; u64 pad[5]; } BriSprt;
typedef struct BriPacket {          /* 0xd10 bytes per frame at brbuf+0x21c0 */
    unsigned int vif[4]; u64 gif[2];
    BriSprt spr[14];                /* 0x020 */
    u64 tag3a0[2];
    u64 bar[144];                   /* 0x3b0 */
    u64 tag830[2];
    BriGour gour[9];                /* 0x840 */
} BriPacket;

typedef struct BriGlyph { u64 reg[18]; } BriGlyph;
static __inline__ void clip_ptr(int *value, int low, int high)
{
    if (*value > high) *value = high;
    if (*value < low) *value = low;
}

#if DW2_REGION >= DW2_REGION_US
/* US: pad 0x400 (no stage text, no menu fade) blanks menu sprites 0-2 and the gour[3]/[4] frame for one
   frame; the next two frames rebuild them as Bri_init does. Packet views and helpers as in Bri_init. */
typedef struct BriInitSprt { u64 tag[2]; u64 rgba; u16 u0, v0; int pad1c; u16 x0, y0; int z0;
    u16 u1, v1; int pad2c; u16 x1, y1; int z1; u64 pad38; } __attribute__((aligned(16))) BriInitSprt;
typedef struct BriInitVtx { u64 rgba; u16 x, y; int z; } BriInitVtx;
typedef struct BriInitGour { u64 tag; BriInitVtx v[4]; u64 pad48; } BriInitGour;
typedef struct BriInitPacket { unsigned int vif[4]; u64 gif[2]; BriInitSprt spr[14]; u64 tag3a0[2];
    BriInitSprt bar[18]; u64 tag830[2]; BriInitGour gour[9]; } BriInitPacket;
extern short bf_sp_data[][9];
extern volatile int gScreenX, gScreenY, gResV_div;
extern void g_init_SpriTex(BriInitSprt *, int), init_gour(BriInitGour *, int);
extern void moving_cut_disposal(void);
extern int bri_voice_wait;   /* US voice_wait 0x3e22e0 (static there): frames until the page voice starts, -1 none */
static __inline__ void us_set_init_data(int *out, short *in, int type)
{ out[0] = in[0]; out[2] = in[2]; if (type < 1) type = 1;
  if (type == 1) { out[1] = in[1]; out[3] = in[3]; } else { out[1] = in[1] >> 1; out[3] = in[3] >> 1; } }
static __inline__ void us_add_gscreen(int *v) { v[0] += gScreenX; v[1] += gScreenY; v[2] += gScreenX; v[3] += gScreenY; }
static __inline__ void us_sll_4(int *v) { v[0] <<= 4; v[1] <<= 4; v[2] <<= 4; v[3] <<= 4; }
static __inline__ void us_set_sprt_xyz(BriInitSprt *p, int *v, int z)
{ p->x0 = v[0]; p->y0 = v[1]; p->z0 = z; p->x1 = v[2]; p->y1 = v[3]; p->z1 = z; }
static __inline__ void us_set_gour_xyz(BriInitGour *p, int *v, int z)
{ p->v[0].x = v[0]; p->v[0].y = v[1]; p->v[0].z = z; p->v[1].x = v[2]; p->v[1].y = v[1]; p->v[1].z = z;
  p->v[2].x = v[0]; p->v[2].y = v[3]; p->v[2].z = z; p->v[3].x = v[2]; p->v[3].y = v[3]; p->v[3].z = z; }
static __inline__ void us_set_sprt_uv(BriInitSprt *p, int *v) { p->u0 = v[0]; p->v0 = v[1]; p->u1 = v[2]; p->v1 = v[3]; }
#define BRI_US_PACKET ((BriInitPacket *)((char *)brbuf + ((DW2_FRAME_PARITY * (0xD10 - (4 - BRI_EVENTS) * 0x50)) + 0x21C0 + BRI_BASE)))
#define BRI_US_SPRITES(colour) \
    for (us_i = 0; us_i < 3; us_i++) { \
        BriInitSprt *s = &p->spr[us_i]; \
        g_init_SpriTex(s, bf_sp_data[us_i][8] + 80); \
        {short (*sp)[9] = bf_sp_data; sp += us_i; us_set_init_data(rect, *sp, gResV_div);} \
        us_add_gscreen(rect); us_sll_4(rect); us_set_sprt_xyz(s, rect, 0xfff8); \
        us_set_init_data(rect, bf_sp_data[us_i] + 4, 1); us_sll_4(rect); us_set_sprt_uv(s, rect); \
        colour; \
    }
#endif
#if DW2_REGION >= DW2_REGION_EU
#define BRI_LOADING_Y 0x1c8 /* SLES_500.57: PAL screen */
#else
#define BRI_LOADING_Y 0x190
#endif
#if DW2_REGION >= DW2_REGION_US
#define BRI_TEXT_LIMIT 8      /* text_limit start / page-done test */
#define BRI_PAD_DECIDE 0x4000 /* cross decides, circle cancels */
#define BRI_PAD_CANCEL 0x2000
#else
#define BRI_TEXT_LIMIT 10
#define BRI_PAD_DECIDE 0x2000
#define BRI_PAD_CANCEL 0x4000
#endif
s32 Bri_main(void) {
    s32 result;
    s32 ret;
    s32 loop_text;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f3_4;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_hi;
    s32 temp_hi_2;
    s32 temp_s1;
    s32 temp_s2_3;
    s32 temp_v0_2;
    s32 temp_v0_8;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_8;
    s32 var_a0;
    s32 text_length;
    s32 i;
    s32 general_count;
    s32 repeat_wait;
    s32 menu_changed;
    s32 side;
    s32 update_text;
#if DW2_REGION >= DW2_REGION_US
    int redraw = 0;
    int rect[4];
    BriInitPacket *p;
    BriInitGour *g;
    int us_i;
#endif
    s32 var_v0;
    s32 var_v0_2;
    s64 temp_a0_5;
    s64 temp_a0_8;
    s64 temp_a1_3;
    s64 temp_a1_4;
    s64 temp_a3_2;
    s64 temp_s2_4;
    s64 temp_v0_7;
    s64 temp_v1_10;
    const char *var_v1_4;
    u32 temp_v1_2;
    u32 temp_v1_4;
    void *temp_a1_5;
    void *temp_a6;
    void *temp_s0;
    void *font;

    menu_changed = 0;
    update_text = 0;
    repeat_wait = 0;
    brbuf->send_mode = 0;
    brbuf->previous_stage = brbuf->stage6628;
    brbuf->item_old = -1;
    brbuf->item_id = -1;
    brbuf->general_old = -1;
    brbuf->text_limit = BRI_TEXT_LIMIT;
    brbuf->item_selection = 4;
    brbuf->menu_old = -1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    dw2_pause_menu.prompt = PC_PAUSE_NORMAL;
    dw2_pause_menu.exit_ids[0] = dw2_pause_menu.exit_ids[1] = -1;
#endif
    brbuf->next_stage = brbuf->stage6628;
    loop_text = set_BriLoopMoji();
    result = Bri_fade_loop(0);
    {
        while (result == 0) {
#if DW2_REGION >= DW2_REGION_US
            if ((pad_data & 0x400) && brbuf->stage6628 == 0 && brbuf->menu_fade == 0) {
                Bri_draw(1);
                p = BRI_US_PACKET;
                BRI_US_SPRITES(s->rgba = 0x100000000ULL)
                g = &p->gour[3];
                rect[0] = rect[1] = rect[2] = rect[3] = 0; init_gour(g, 1); us_set_gour_xyz(g, rect, 0xfff8);
                g = &p->gour[4];
                init_gour(g, 1); us_set_gour_xyz(g, rect, 0xfff8);
                redraw = 2;
                kSndWrapFlush(1);
                wait_vsync();
                continue;
            }
            if (redraw != 0) {
                Bri_draw(1);
                p = BRI_US_PACKET;
                BRI_US_SPRITES(if ((unsigned)us_i < 3) s->rgba = 0x180606060ULL)
                g = &p->gour[3];
                init_gour(g, 1); rect[0] = rect[1] = rect[2] = rect[3] = 0; us_set_gour_xyz(g, rect, 0xfff8);
                g->v[1].rgba = g->v[0].rgba = 0x180606060ULL;
                g->v[3].rgba = g->v[2].rgba = 0x180200000ULL;
                g = &p->gour[4];
                init_gour(g, 1); us_set_gour_xyz(g, rect, 0xfff8);
                g->v[1].rgba = g->v[0].rgba = (g - 1)->v[2].rgba;
                g->v[3].rgba = g->v[2].rgba = (g - 1)->v[0].rgba;
                redraw--;
            }
#endif
            if (update_text == 1) {
                update_text = 0;
                loop_text = set_BriLoopMoji();
            }
            if (menu_changed == 1) {
                set_menu_moji();
                brbuf->text_limit = BRI_TEXT_LIMIT;
                brbuf->item_selection = 4;
                set_objalpha(0);
                var_v0 = 0;
                temp_v1 = brbuf->stage6628;
                if (temp_v1 > 0) {
                    var_v0 = ((brbuf->mode6618 ^ 1) != 0) ? 0 : menu_changed;
                }
                temp_v1_2 = temp_v1 + var_v0;
                if (temp_v1_2 < 7U) {
                    switch (temp_v1_2) {            /* switch 1 */
                    case 0:                         /* switch 1 */
                        set_menu_VS(0);
                        set_menu_VS(1);
                        break;
                    case 1:                         /* switch 1 */
                        brbuf->text_state = 0;
                        brbuf->send_mode = 0;
                        brbuf->text_start = 0;
                        brbuf->text_limit = 0;
                        brbuf->text_wait = 0;
                        brbuf->text_progress = 0;
                        brbuf->text_id = -1;
#if DW2_REGION >= DW2_REGION_US
                        bri_voice_wait = 30;
#else
                        msVoiceOn(1, 0, 0, 0x7F, 0x40);
#endif
                        break;
                    case 2:                         /* switch 1 */
                        brbuf->item_wait = 0;
                        brbuf->item_selection = 0;
                        brbuf->item_progress = 0;
                        brbuf->item_state = 0;
                        brbuf->camera_state = 0U;
                        set_objalpha(2);
                        set_seigenjikan(1);
                        break;
                    case 3:                         /* switch 1 */
                        set_j_moji();
                        set_j_gun(0);
                        set_j_syo(0);
                        var_a0 = 0;
                        goto block_16;
                    case 4:                         /* switch 1 */
                        set_j_moji();
                        set_j_gun(1);
                        set_j_syo(1);
                        var_a0 = 1;
block_16:
                        brbuf->strength = set_j_bu(var_a0);
                        brbuf->camera_state = 0U;
                        break;
                    case 5:                         /* switch 1 */
                        set_butaijyoho();
                        brbuf->camera_state = 0U;
                        break;
                    case 6:                         /* switch 1 */
                        brbuf->general_state = 0;
                        break;
                    }
                }
                menu_changed = 0;
            } else if (brbuf->menu_fade != 0) {
                set_menu_moji();
            }
            Bri_set();
            set_briefing_model(1);
            set_etc_moji();
            set_sh_moji();
#if DW2_REGION >= DW2_REGION_US
            if (repeat_wait == 0 && brbuf->menu_fade == 0) {
#endif
            temp_v1_3 = brbuf->stage6628;
            var_v0_2 = 0;
            if (temp_v1_3 > 0) {
                var_v0_2 = brbuf->mode6618 == 1;
            }
            temp_v1_4 = temp_v1_3 + var_v0_2;
            switch (temp_v1_4) {                    /* switch 2 */
            case 0:                                 /* switch 2 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (dw2_pause_menu.prompt != PC_PAUSE_NORMAL) {
                    /* Only new presses count here. Back or Start dismisses the prompt. */
                    if (pad_tr & (BRI_PAD_CANCEL | 8)) {
                        dw2_pause_menu.prompt = PC_PAUSE_NORMAL;
                        briefing_se(4, 0x70);
                    } else if (pad_tr & BRI_PAD_DECIDE) {
                        if (dw2_pause_menu.prompt == PC_PAUSE_CONFIRM) {
                            result = 3; /* existing abort path, including the fade and stage cleanup */
                            briefing_se(3, 0x70);
                        } else {
                            dw2_pause_menu.prompt = PC_PAUSE_NORMAL;
                            briefing_se(4, 0x70);
                        }
                    } else if (pad_tr & 0x50) {
                        dw2_pause_menu.prompt = dw2_pause_menu.prompt == PC_PAUSE_CANCEL
                            ? PC_PAUSE_CONFIRM : PC_PAUSE_CANCEL;
                        briefing_se(1, 0x70);
                    } else {
                        break;
                    }
                    menu_changed = 1;
                    break;
                }
#endif
                if (repeat_wait == 0) {
                    if (pad_data & 0x10) {
                        repeat_wait = 0xA;
                        brbuf->menu[0] = (brbuf->menu[0] + BRI_NAV_COUNT - 1) % BRI_NAV_COUNT;
                        briefing_se(1, 0x70);
                    } else if (pad_data & 0x40) {
                        temp_hi = (s32) (brbuf->menu[0] + 1) % (s32) BRI_NAV_COUNT;
                        brbuf->menu[0] = temp_hi;
                        repeat_wait = 0xA;
                        briefing_se(1, 0x70);
                    } else if (pad_tr & 8) {
                        temp_v0_2 = brbuf->menu_count - 1;
                        if (brbuf->menu[0] == temp_v0_2) {
                            repeat_wait = 0xA;
                            result = 1;
                            brbuf->menu_fade = 0xA;
                            briefing_se(3, 0x70);
                        } else {
                            brbuf->menu[0] = temp_v0_2;
                            repeat_wait = 0xA;
                            briefing_se(1, 0x70);
                        }
                    } else if ((pad_tr & BRI_PAD_CANCEL) && (brbuf->mode6618 == 1)) {
                        repeat_wait = 0xA;
                        result = 1;
                        brbuf->menu_fade = 0xA;
                        briefing_se(4, 0x70);
                    }
                }
                if (pad_tr & BRI_PAD_DECIDE) {
                    if (result == 0) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        if (brbuf->mode6618 == 1 && brbuf->menu[0] == PC_PAUSE_EXIT_ROW) {
                            dw2_pause_menu.prompt = PC_PAUSE_CANCEL;
                            menu_changed = update_text = 1;
                            repeat_wait = 0;
                            briefing_se(3, 0x70);
                            break;
                        }
#endif
                        if (brbuf->menu[0] < brbuf->menu_count - 1) {
                            brbuf->next_stage = brbuf->menu[0] + 1;
                        } else {
                            result = 1;
                        }
                        if (result != 1) {
                            if (brbuf->next_stage == 2) {
                                if (general_marker(0, 12) == 0) {
                                    brbuf->next_stage = brbuf->stage6628;
                                    break;
                                }
                                do { } while (0); /* FAKEMATCH: loop note aligns the next arm's label */
                            } else if (brbuf->next_stage == 3) {
                                if ((general_marker(1, 12) ^ 12) == 0) {
                                    brbuf->next_stage = brbuf->stage6628;
                                    break;
                                }
                            }
                            set_menu_VS(0);
                        }
                        repeat_wait = 10;
                        brbuf->menu_fade = 10;
                        briefing_se(3, 0x70);
                    }
                }
                if (repeat_wait == 10) {
                    menu_changed = 1;
                    update_text = 1;
#if DW2_REGION >= DW2_REGION_US
                    moving_cut_disposal();
#endif
                }
                break;
            case 1:                                 /* switch 2 */
#if DW2_REGION >= DW2_REGION_US
                if (bri_voice_wait >= 0) {
                    if (bri_voice_wait == 0) {
                        msVoiceOn(1, 0, brbuf->text_state, 0x7F, 0x40);
                        bri_voice_wait = -1;
                    } else {
                        bri_voice_wait--;
                    }
                }
#endif
                if (pad_tr & BRI_PAD_DECIDE) {
                    msVoiceOff(1, brbuf->text_state);
#if DW2_REGION >= DW2_REGION_US
                    bri_voice_wait = -1;
#endif
                    if (brbuf->text_start == 0) {
                        g_all_clear_font_moji((char *)brbuf + 0x3EC0 - BRI_SHIFT + BRI_BASE);
                        set_menu_item_moji();
                        if (brbuf->text_limit < BRI_TEXT_LIMIT) {
                            brbuf->text_limit = -1;
                        } else {
                            temp_a2_2 = brbuf->text_state + 1;
                            brbuf->text_state = temp_a2_2;
#if DW2_REGION >= DW2_REGION_US
                            bri_voice_wait = 30;
#else
                            msVoiceOn(1, 0, temp_a2_2, 0x7F, 0x40);
#endif
                            brbuf->text_limit = 0;
                        }
                        brbuf->text_wait = 0;
                        briefing_se(3, 0x70);
                        goto block_79;
                    }
                    goto block_82;
                }
block_79:
                if (pad_tr & BRI_PAD_CANCEL) {
                    msVoiceOff(1, brbuf->text_state);
#if DW2_REGION >= DW2_REGION_US
                    bri_voice_wait = -1;
#endif
                }
block_81:
                if (pad_tr & BRI_PAD_CANCEL) {
block_82:
                    briefing_se(4, 0x70);
block_83:
                    update_text = 1;
                    set_menu_VS(0);
                    menu_changed = 1;
                    g_all_clear_font_moji((char *)brbuf + 0x3EC0 - BRI_SHIFT + BRI_BASE);
                    g_set_briefing_stagename((char *)brbuf + 0x3EC0 - BRI_SHIFT + BRI_BASE);
                    brbuf->next_stage = 0;
                    brbuf->menu_fade = -0xA;
                }
                break;
            case 2:                                 /* switch 2 */
                switch (brbuf->camera_state) {                /* switch 3 */
                case 0:
                    ee_copy16_nomem(brbuf->saved_camera, brbuf->camera);
                    ee_copy16_nomem(brbuf->saved_target, brbuf->target);
                    brbuf->camera_state++;
                    break;
                case 1:
                    ee_copy16_nomem(brbuf->from_camera, brbuf->camera);
                    ee_copy16_nomem(brbuf->from_target, brbuf->target);
                    brbuf->to_camera[0] = bf_sh_cam[maindata[0x3e91]].x;
                    brbuf->to_camera[1] = bf_sh_cam[maindata[0x3e91]].y;
                    brbuf->to_camera[2] = bf_sh_cam[maindata[0x3e91]].z;
                    ee_copy16_nomem(brbuf->to_target, brbuf->target);
                    brbuf->to_target[1] = bf_sh_cam[maindata[0x3e91]].h;
                    brbuf->camera_state++;
                    break;
                case 2:
                case 6:
                    ee_copy16_nomem(brbuf->from_camera, brbuf->camera);
                    ee_copy16_nomem(brbuf->from_target, brbuf->target);
                    brbuf->camera_time = 0;
                    brbuf->camera_state++;
                    break;
                case 3:
                case 7:
                    temp_f20 = (f32) brbuf->camera_time / 10.0f;
                    {
                        f32 *cam = brbuf->target;
                        for (i=0; i<3; i++) {
                            cam[-4] = cos_position(cam[12], cam[20], temp_f20);
                            cam[0] = cos_position(cam[16], cam[24], temp_f20);
                            cam++;
                        }
                    }
                    if (++brbuf->camera_time >= 11) {
                        brbuf->camera_state++;
                    }
                    break;
                case 4:
                    if (pad_tr & BRI_PAD_CANCEL) {
                        briefing_se(4, 0x70);
                        brbuf->camera_state++;
                    } else if (pad_tr & BRI_PAD_DECIDE) {
                        if (brbuf->item_wait == 0) {
                            if (brbuf->item_selection < 4) {
                                g_all_clear_font_moji((char *)brbuf + 0x3EC0 - BRI_SHIFT + BRI_BASE);
                                set_menu_item_moji();
                                set_seigenjikan(1);
                                brbuf->item_selection = -1;
                                brbuf->item_progress = 0;
                                brbuf->item_old = -1;
                                brbuf->item_id = -1;
                            }
                            briefing_se(3, 0x70);
                        }
                    }
                    break;
                case 5:
                    ee_copy16_nomem(brbuf->to_camera, brbuf->saved_camera);
                    ee_copy16_nomem(brbuf->to_target, brbuf->saved_target);
                    brbuf->camera_state++;
                    break;
                case 8:
                    ee_copy16_nomem(brbuf->camera, brbuf->saved_camera);
                    ee_copy16_nomem(brbuf->target, brbuf->saved_target);
                    brbuf->camera_state++;
                    break;
                }
                if (brbuf->camera_state >= 9) goto block_83;
                break;
            case 3:                                 /* switch 2 */
                side = 0;
                goto block_117;
            case 4:                                 /* switch 2 */
                side = 1;
block_117:
                switch (brbuf->camera_state) {                /* switch 4 */
                case 0:
                    ee_copy16_nomem(brbuf->saved_camera, brbuf->camera);
                    ee_copy16_nomem(brbuf->saved_target, brbuf->target);
                    brbuf->camera_state++;
                    break;
                case 1:
                    if (side >= 0) {
                        i = general_marker(side, brbuf->leader[side]);
                    } else {
                        i = general_marker(0, brbuf->player);
                    }
                    brbuf->to_camera[0] = 420.0f;
                    brbuf->to_camera[1] = 220.0f;
                    brbuf->to_camera[2] = brbuf->camera[2];
                    ee_copy16_nomem(brbuf->to_target, (char *)(((i * 0x10) + (char *)brbuf)) + 0x5210 - BRI_SHIFT + BRI_BASE);
                    brbuf->to_target[1] += -50.0f;
                    brbuf->camera_state++;
                    break;
                case 2:
                case 6:
                    ee_copy16_nomem(brbuf->from_camera, brbuf->camera);
                    ee_copy16_nomem(brbuf->from_target, brbuf->target);
                    brbuf->camera_time = 0;
                    brbuf->camera_state++;
                case 3:
                case 7:
                    temp_f20 = (f32) brbuf->camera_time / 10.0f;
                    {
                        f32 *cam = brbuf->target;
                        for (i=0; i<3; i++) {
                            cam[-4] = cos_position(cam[12], cam[20], temp_f20);
                            cam[0] = cos_position(cam[16], cam[24], temp_f20);
                            cam++;
                        }
                    }
                    if (++brbuf->camera_time >= 11) {
                        brbuf->camera_state++;
                    }
                    break;
                case 4:
                    if (pad_tr & BRI_PAD_CANCEL) {
                        briefing_se(4, 0x70);
                        brbuf->camera_state++;
                    } else if (side >= 0) {
                        if (pad_data & 0x80) {
                            brbuf->selection_anim = 10;
                            brbuf->selection = 1;
                            get_jh_id(side, -1);
                        } else if (pad_data & 0x20) {
                            brbuf->selection_anim = 10;
                            brbuf->selection = 2;
                            get_jh_id(side, 1);
                        }
                        if (brbuf->selection_anim == 10) {
                            g_all_clear_font_moji((char *)brbuf + 0x3EC0 - BRI_SHIFT + BRI_BASE);
                            set_menu_item_moji();
                            set_j_moji();
                            set_j_gun(side);
                            set_j_syo(side);
                            brbuf->strength = set_j_bu(side);
                            briefing_se(1, 0x70);
                            brbuf->camera_state = 1;
                        }
                    }
                    break;
                case 5:
                    ee_copy16_nomem(brbuf->to_camera, brbuf->saved_camera);
                    ee_copy16_nomem(brbuf->to_target, brbuf->saved_target);
                    brbuf->camera_state++;
                    break;
                case 8:
                    ee_copy16_nomem(brbuf->camera, brbuf->saved_camera);
                    ee_copy16_nomem(brbuf->target, brbuf->saved_target);
                    brbuf->camera_state++;
                    break;
                }
                if (brbuf->camera_state >= 9) goto block_83;
                break;
            case 5:                                 /* switch 2 */
                if (check_on_game(0, brbuf->player) >= 5) {
                    side = -1;
                    goto block_117;
                }
                goto block_81;
            case 6:                                 /* switch 2 */
                temp_v1_8 = brbuf->general_state;
                switch (temp_v1_8) {                /* switch 5; irregular */
                case 0:                             /* switch 5 */
#if DW2_REGION >= DW2_REGION_US
                    g_all_clear_font_moji((char *)brbuf + 0x3EC0 - BRI_SHIFT + BRI_BASE);
                    for (temp_a1_2 = 11; temp_a1_2 >= 0; temp_a1_2--) brbuf->general_name[temp_a1_2] = -1;
                    { s32 none = -1; for (temp_a1_2 = 7; temp_a1_2 >= 0; temp_a1_2--) brbuf->text_handle[temp_a1_2] = none; }
                    { s32 none = -1; for (temp_a1_2 = 1; temp_a1_2 >= 0; temp_a1_2--) (&brbuf->item_id)[temp_a1_2] = none; }   /* item_id, item_old */
                    brbuf->text_id = -1;
                    brbuf->menu_fade = 0;
                    brbuf->scroll = brbuf->stage6628 << 5;
                    set_jr_moji();
                    set_menu_item_moji();
                    brbuf->general_state = (s32) (brbuf->general_state + 1);
                    break;
#else
                    set_jr_moji();
                    goto block_176;
#endif
                case 1:                             /* switch 5 */
                    if (pad_tr & BRI_PAD_CANCEL) {
                        g_all_clear_font_moji((char *)brbuf + 0x3EC0 - BRI_SHIFT + BRI_BASE);
                        set_menu_item_moji();
                        briefing_se(4, 0x70);
#if DW2_REGION < DW2_REGION_US
block_176:
#endif
                        brbuf->general_state = (s32) (brbuf->general_state + 1);
#if DW2_REGION >= DW2_REGION_US
                        moving_cut_disposal();
#endif
                    }
                    break;
                }
                if (brbuf->general_state >= 2) goto block_83;
                break;
            }
#if DW2_REGION >= DW2_REGION_US
            } else {
                moving_cut_disposal();
            }
#endif
            if (repeat_wait != 0) repeat_wait--;
            if (brbuf->selection_anim == 0 || --brbuf->selection_anim == 0) {
                brbuf->selection = 0;
            }
            if (menu_changed == 1) {
                brbuf->stage6628 = (s32) brbuf->next_stage;
            }
            if (pad_data & 8) {
                result = (pad_data & 1) ? 3 : result;
            }
            Bri_draw(1);
            KPutsVifTrans();
            kSndWrapFlush(1);
            wait_vsync();
            brbuf->time = (s32) (brbuf->time + 1);
        }
    }
    if (brbuf->mode6618 == 0) {
        brbuf->fade_active = 0;
        /* FAKEMATCH: the original tests result in place (`if (result == 1) result = 0;`); see the next two notes */
        ret = (result == 1) ? 0 : result;
        result = ret;
        do { } while (0); /* FAKEMATCH: scheduling barrier; ret keeps the second load of result */
        brbuf->loading_state = 0;
        brbuf->loading_rate = 0.0f;
        while (result == 0) {
            switch (brbuf->loading_state) {                     /* switch 6 */
            case 0:                                 /* switch 6 */
                KPutsFade(loop_text, 1, 0x1D);
                ee_copy16_nomem(brbuf->from_camera, brbuf->camera);
                ee_copy16_nomem(brbuf->from_target, brbuf->target);
                general_count = 0;
                temp_s2_3 = brbuf->player;
                brbuf->to_camera[0] = 0;
                i = 0;
                brbuf->to_camera[1] = 0;
                brbuf->to_camera[2] = (f32) brbuf->camera[2];
                general_count = general_marker(0, temp_s2_3);
                ee_copy16_nomem(brbuf->to_target, (char *)(((general_count * 0x10) + (char *)brbuf)) + 0x5210 - BRI_SHIFT + BRI_BASE);
                brbuf->loading_state = (u32) (brbuf->loading_state + 1);
                brbuf->loading_time = 0;
            default:                                /* switch 6 */
                break;
            case 1:                                 /* switch 6 */
                temp_a6 = (char *)brbuf + ((DW2_FRAME_PARITY * (0xD10 - (4 - BRI_EVENTS) * 0x50)) + 0x21C0 + BRI_BASE);
                temp_a1_2 = brbuf->loading_time;
                if (temp_a1_2 < 0x1E) {
                    side = 0x80 - ((s32) (temp_a1_2 << 7) / 30);
                } else {
                    side = 0;
                }
                temp_a1_3 = (u64)side << 0x18;
                {
                BriPacket *packet = temp_a6;
                BriGour *g;
                temp_v0_7 = temp_a1_3 | 0x100606060ULL;
                temp_a0_5 = temp_a1_3 | 0x100200000ULL;
                temp_v1_10 = ((u64)(side >> 1) << 0x18) | 0x100505050ULL;
                packet->spr[0].rgba = temp_v0_7;
                packet->spr[1].rgba = temp_v0_7;
                packet->spr[2].rgba = temp_v0_7;
                g = &packet->gour[3];
                g->v[1].rgba = g->v[0].rgba = temp_v0_7;
                g->v[2].rgba = temp_a0_5;
                g->v[3].rgba = temp_a0_5;
                g = &packet->gour[4];
                g->v[1].rgba = g->v[0].rgba = (g-1)->v[2].rgba;
                g->v[3].rgba = g->v[2].rgba = (g-1)->v[0].rgba;
                g = &packet->gour[1];
                g->v[0].rgba = temp_v1_10;
                g->v[1].rgba = temp_v1_10;
                g->v[2].rgba = temp_a1_3 | 0x100b08080ULL;
                g->v[3].rgba = temp_v1_10;
                g = &packet->gour[2];
                g->v[0].rgba = (g-1)->v[0].rgba;
                g->v[1].rgba = (g-1)->v[1].rgba;
                g->v[2].rgba = (g-1)->v[2].rgba;
                g->v[3].rgba = (g-1)->v[0].rgba;
                }
                font = (char *)brbuf + 0x3EC0 - BRI_SHIFT + BRI_BASE;
                {
                    typedef struct BriFontRows {
                        int handles[50];
                        int used[50];
                    } BriFontRows;
                    const BriFontRows *fonts = font;
                    int n;
                    for (n = 0; n < 50; n++) {
                        if (fonts->used[n] > 0)
                            KPutsPlAlphaSet(fonts->handles[n], 1, side);
                    }
                }
                temp_a1_4 = ((u64)side << 0x18) | 0x100808080ULL;
                for (i = 0; i < BRI_MODE_GLYPHS; i++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    BriGlyph *glyph = (BriGlyph *)(DW2_FRAME_PARITY * BRI_MODE_SIZE + ((__INTPTR_TYPE__)brbuf + 0x20) + i * 0x90);
#else
                    BriGlyph *glyph = (BriGlyph *)(DW2_FRAME_PARITY * BRI_MODE_SIZE + ((int)brbuf + 0x20) + i * 0x90);
#endif
                    glyph->reg[2] = temp_a1_4;
                    glyph->reg[5] = temp_a1_4;
                    glyph->reg[8] = temp_a1_4;
                    glyph->reg[11] = temp_a1_4;
                }
                if (brbuf->loading_time >= 0x1F) {
                    g_kPutsLoopClear();
                    brbuf->loading_state++;
                }
                break;
            case 2:                                 /* switch 6 */
                for (side = 0; side < 2; side++) {
                    temp_a1_5 = (side * BRI_LOOP_SIZE) + (char *)brbuf;
                    temp_a1_5 = (char *)temp_a1_5 + BRI_LOOP_OFS;
                    text_length = 0;
                    for (var_v1_4 = loading_text; *var_v1_4 != 0; var_v1_4++) text_length++;
                    make_loading_glyphs((u64 *)temp_a1_5, 1,
                                        0x270 - text_length * 0x14, BRI_LOADING_Y,
                                        loading_text, BRI_LOOP_GLYPHS, 81);
                    temp_a3_2 = 0x100808080ULL;
                    for (i = 0; i < BRI_LOOP_GLYPHS; i++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        BriGlyph *glyph = (BriGlyph *)(side * BRI_LOOP_SIZE + ((__INTPTR_TYPE__)brbuf + BRI_LOOP_OFS + 0x20) + i * 0x90);
#else
                        BriGlyph *glyph = (BriGlyph *)(side * BRI_LOOP_SIZE + ((int)brbuf + BRI_LOOP_OFS + 0x20) + i * 0x90);
#endif
                        glyph->reg[2] = temp_a3_2;
                        glyph->reg[5] = temp_a3_2;
                        glyph->reg[8] = temp_a3_2;
                        glyph->reg[11] = temp_a3_2;
                    }
                }
                brbuf->loading_time = 0;
                brbuf->loading_state++;
                break;
            case 3:                                 /* switch 6 */
                temp_a2 = 128;
                temp_hi_2 = brbuf->loading_time % temp_a2;
                if ((brbuf->loading_time / temp_a2) & 1) temp_hi_2 = temp_a2 - temp_hi_2;
                temp_a0_8 = ((s64)temp_hi_2 << 0x18) | 0x100808080ULL;
                for (i = 0; i < BRI_LOOP_GLYPHS; i++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    BriGlyph *glyph = (BriGlyph *)(DW2_FRAME_PARITY * BRI_LOOP_SIZE + ((__INTPTR_TYPE__)brbuf + BRI_LOOP_OFS + 0x20) + i * 0x90);
#else
                    BriGlyph *glyph = (BriGlyph *)(DW2_FRAME_PARITY * BRI_LOOP_SIZE + ((int)brbuf + BRI_LOOP_OFS + 0x20) + i * 0x90);
#endif
                    glyph->reg[2] = temp_a0_8;
                    glyph->reg[5] = temp_a0_8;
                    glyph->reg[8] = temp_a0_8;
                    glyph->reg[11] = temp_a0_8;
                }
                temp_f20 = (f32) brbuf->loading_time / 1200.0f;
                if (temp_f20 > 0.8f) {
                    temp_f20 = 0.8f;
                }
                {
                    f32 *cam = brbuf->target;
                    for (i=0; i<3; i++) {
                        cam[-4] = line_position(cam[12], cam[20], temp_f20);
                        cam[0] = sin_position(cam[16], cam[24], temp_f20 * 1.5f);
                        cam++;
                    }
                }
                if (CheckSectorReadList() != 0) {
                    fade_start(0x3C, 0, 1);
                    brbuf->fade_active = 1;
                    brbuf->loading_state = (u32) (brbuf->loading_state + 1);
                    brbuf->loading_rate = temp_f20;
                    brbuf->loading_fade = 0;
                    brbuf->bgm_volume = NowBgmVolumGet();
                }
                break;
            case 4:                                 /* switch 6 */
                temp_v0_8 = brbuf->loading_fade;
                temp_f3_4 = brbuf->loading_rate;
                temp_f20 = temp_f3_4 + (((0.95f - temp_f3_4) * (f32) temp_v0_8) / 60.0f);
                if (temp_f20 > 0.95f) {
                    temp_f20 = 0.95f;
                }
                brbuf->loading_fade = (s32) (temp_v0_8 + 1);
                i = 2;
                {
                    f32 *cam = brbuf->target;
                    for (i=0; i<3; i++) {
                        cam[-4] = line_position(cam[12], cam[20], temp_f20);
                        cam[0] = sin_position(cam[16], cam[24], temp_f20 * 1.5f);
                        cam++;
                    }
                }
                temp_f2 = (f32) brbuf->loading_fade;
                brbuf->camera[2] = (f32) (brbuf->camera[2] + (temp_f2 * 0.0005454154f * temp_f2));
                break;
            }
            temp_s2_4 = ((s64)0xC000 << 0x11);
            brbuf->loading_time = (s32) (brbuf->loading_time + 1);
            set_briefing_model(1);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            temp_s0 = (void *)(DW2_FRAME_PARITY * 0x70 + (__INTPTR_TYPE__)brbuf + 0x3C00 - BRI_SHIFT + BRI_BASE);
#else
            temp_s0 = (void *)(DW2_FRAME_PARITY * 0x70 + (int)brbuf + 0x3C00 - BRI_SHIFT + BRI_BASE);
#endif
            temp_s1 = (s32) counter_345 >> 3;
            BRI_FIELD(temp_s0, s64 *, 8) = (s64) (((u64)(g_get_blink(temp_s1, 0x40) + 0x10) << 0x10) | temp_s2_4);
            BRI_FIELD(temp_s0, s64 *, 0x18) = (s64) (((u64)(g_get_blink(temp_s1 + 0x20, 0x40) + 0x10) << 0x10) | temp_s2_4);
            BRI_FIELD(temp_s0, s64 *, 0x28) = (s64) (((u64)(g_get_blink(temp_s1 + 0x40, 0x40) + 0x10) << 0x10) | temp_s2_4);
            BRI_FIELD(temp_s0, s64 *, 0x38) = (s64) (((u64)(g_get_blink(temp_s1 + 0x60, 0x40) + 0x10) << 0x10) | temp_s2_4);
            counter_345 += 1;
            Bri_draw(1);
            if (brbuf->loading_state == 3) {
                for (i = 0; i < BRI_LOOP_GLYPHS; i++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    d2s_ref_glyph(gVif1Packet[DW2_FRAME_PARITY],   /* (the help line's glyphs as the renderer's draws) */
                        &((BriGlyph (*)[BRI_LOOP_GLYPHS])((char *)brbuf + BRI_LOOP_OFS))[DW2_FRAME_PARITY][i]);
#else
                    sceVif1PkRef(gVif1Packet[DW2_FRAME_PARITY],
                        &((BriGlyph (*)[BRI_LOOP_GLYPHS])((char *)brbuf + BRI_LOOP_OFS))[DW2_FRAME_PARITY][i], 9, 0, 0, 0);
#endif
                }
            }
            KPutsVifTrans();
            kSndWrapFlush(1);
            if (brbuf->fade_active == 1) {
                brbuf->fade_done = fade_proc(gVif1Packet[DW2_FRAME_PARITY], DW2_FRAME_PARITY);
                brbuf->fade_volume = brbuf->bgm_volume * (60 - brbuf->loading_fade) / 60;
                clip_ptr(&brbuf->fade_volume, 0, 0x1FFF);
                kSndWrapBGMvolume(brbuf->fade_volume);
            } else {
                brbuf->fade_done = 0;
            }
            wait_vsync();
            if ((pad_data & 8) && (s32)(pad_data & 1)) {
                result = 3;
                break;
            }
            if (brbuf->fade_done == 1) {
                result = 1;
                break;
            }
            brbuf->time++;
        }
    } else {
        result = ((Bri_fade_loop(1) ^ 3) == 0) ? 3 : result;
        g_kPutsLoopClear();
        if (brbuf->mode6618 == 1) {
            KPutsSeatFlagChg(loop_text >> 0x10, 0);
        }
        g_all_clear_font_moji((char *)brbuf + 0x3EC0 - BRI_SHIFT + BRI_BASE);
    }
    wait_vsync();
    wait_vsync();
    ret = result; /* FAKEMATCH: later last use keeps ret a separate register above */
    return ret;
}
