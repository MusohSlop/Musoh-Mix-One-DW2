#include "frame_parity.h"
/* briefing.c: Bri_draw */
#define BRI_LAYOUT_ONLY
#include "060_briefing.h"
typedef struct BriMatrix { float m[4][4]; } BriMatrix;

typedef struct BriefingBuf {
    unsigned char pad0[0x4050 - BRI_SHIFT + BRI_BASE];
    unsigned char stage_draw[0x40];     /* 0x4050 */
    unsigned char stage_model[0x40];    /* 0x4090 */
    unsigned char stage_env[0x60];      /* 0x40d0 */
    BriMatrix object[81];               /* 0x4130 */
    BriMatrix orientation[54];          /* 0x5570 */
    unsigned char pad62f0[0x6468 + BRI_MID - (0x62f0 - BRI_SHIFT)];
    float alpha[54];                    /* 0x6468: gen_alpha[24] + obj_alpha[30] */
    unsigned char pad6540[0x661c - 0x6540];
    int time;                           /* 0x661c */
    unsigned char pad6620[0x6720 - 0x6620 - BRI_MID + BRI_TAIL];
    int state[54];                      /* 0x6720 */
    int kind[54];                       /* 0x67f8 */
} BriefingBuf;

extern BriefingBuf *brbuf;
extern char gVif1Packet[2][32];
extern void set_stage_draw_env(void *packet, int mode);
extern void g_draw_briefing_back(void *packet, void *back);
extern void draw_briefing_stage(void *draw, void *model, void *env);
extern void set_draw_ministage_env(void *packet, int mode);
extern void draw_briefing_object(BriMatrix *object, int kind, BriMatrix *orientation, void *env, float alpha);
extern void sceVif1PkRef(void *packet, void *addr, int size, int opt1, int opt2, int flag);

#define SPR_FRAME (DW2_FRAME_PARITY)

struct BriFramePackets {char packets[2][BRI_MODE_GLYPHS][144];};
struct BriHeaderPackets {char pad[0x3cc0 - BRI_SHIFT + BRI_BASE];char frame[2][256];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the menu panel (BriPacket, Bri_init) as the renderer's draws, in the order of its words
   (port/include/dw2_draw2d.h; docs/pc_port/native/layouts/briefing.md): 14 sprites, 18 bar sprites, 9 Gouraud quads,
   the 2 selection arrows, the BRI_EVENTS event frames, each group under its own tag. */
#include "dw2_setprim_rec.h"
#include "dw2_prompts_draw.h"
extern int gResV_div;
/* sprite 13, the button that turns the Background page: the player's own (it ends where the picture's does) */
static int bri_button(const d2_u64 *w, const d2_u64 *env)
{
    dw2_prompt_line line = { 0, env, 7, gResV_div, 0, 0, 0, 0, 0, 0 };
    float x = (float)(w[6] & 0xffff) / 16, y = (float)(w[4] >> 16 & 0xffff) / 16, h = (float)(w[6] >> 16 & 0xffff) / 16 - y;
    int button = DW2_REGION >= DW2_REGION_US ? 14 : 13;
    float wide = dw2_prompts_symbol(0, 0, button, 0, 0, h, gResV_div, 0);
    if (wide <= 0 || !(w[2] & 0xffffff))
        return 0;
    dw2_prompts_symbol(&line, 0, button, x - wide, y, h, gResV_div, (unsigned int)w[2]);
    return 1;
}
static void bri_record(void *pk, const char *p, const char *env)
{
    const d2_u64 *w = (const d2_u64 *)p + 2;
    int k;
    d2_open(p, BRI_PACKET_QWC);
    d2_tag(0, 0); w += 2; for (k = 0; k < 14; k++, w += 8) if (k < 13 || !bri_button(w, (const d2_u64 *)env + 4)) d2s_sprite_words(w); d2_tag_end();
    d2_tag(0, 0); w += 2; for (k = 0; k < 18; k++, w += 8) d2s_sprite_words(w); d2_tag_end();
    d2_tag(0, 0); w += 2; for (k = 0; k < 9; k++, w += 10) d2s_gour_words(w); d2_tag_end();
    d2_tag(0, 0); w += 2; for (k = 0; k < 2; k++, w += 10) d2s_gour_words(w); d2_tag_end();
    d2_tag(0, 0); w += 2; for (k = 0; k < BRI_EVENTS; k++, w += 10) d2s_gour_words(w); d2_tag_end();
    d2_close(pk);
}
#endif
void Bri_draw(void)
{
    int i, j;
    char *packet;
    char *p;
    float alpha;

    packet = gVif1Packet[SPR_FRAME];
    set_stage_draw_env(packet, 0);
    g_draw_briefing_back(packet, (char *)brbuf + (0x3be0 - BRI_SHIFT + BRI_BASE) + SPR_FRAME * 112);
    draw_briefing_stage(brbuf->stage_draw, brbuf->stage_model, brbuf->stage_env);
    set_draw_ministage_env(packet, 1);
    for (i = 0; i < 54; i++) {
        switch (brbuf->state[i]) {
        case 1:
            alpha = brbuf->alpha[i];
            break;
        case 2:
            alpha = brbuf->alpha[i];
            if (alpha > 64.0f)
                alpha = 64.0f;
            break;
        case 3: {
            int t = brbuf->time * 4;
            int v = t % 104;

            if ((t / 104) & 1)
                v = 104 - v;

            alpha = (float)v + 24.0f;
            break;
        }
        default:
            continue;
        }
        draw_briefing_object(&brbuf->object[i], brbuf->kind[i], &brbuf->orientation[i], brbuf->stage_env, alpha);
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2s_ref_env(packet, (char *)brbuf + 0x20a0 + BRI_BASE + SPR_FRAME * 144, 7);
    d2s_ref_line5(packet, (char *)brbuf + (0x3cc0 - BRI_SHIFT + BRI_BASE) + SPR_FRAME * 256);
    d2s_ref_line5(packet, ((struct BriHeaderPackets*)brbuf)->frame[SPR_FRAME]+128);
    bri_record(packet, (char *)brbuf + 0x21c0 + BRI_BASE + SPR_FRAME * (BRI_PACKET_QWC * 16),
               (char *)brbuf + 0x20a0 + BRI_BASE + SPR_FRAME * 144);
    p = (char *)(SPR_FRAME * sizeof(((struct BriFramePackets*)0)->packets[0]) + (__UINTPTR_TYPE__)brbuf);
    for (j = 0; j < BRI_MODE_GLYPHS; j++, p += 144)
        d2s_ref_glyph(packet, p);
#else
    sceVif1PkRef(packet, (char *)brbuf + 0x20a0 + BRI_BASE + SPR_FRAME * 144, 9, 0, 0, 0);
    sceVif1PkRef(packet, (char *)brbuf + (0x3cc0 - BRI_SHIFT + BRI_BASE) + SPR_FRAME * 256, 8, 0, 0, 0);
    sceVif1PkRef(packet, ((struct BriHeaderPackets*)brbuf)->frame[SPR_FRAME]+128, 8, 0, 0, 0);
    sceVif1PkRef(packet, (char *)brbuf + 0x21c0 + BRI_BASE + SPR_FRAME * (BRI_PACKET_QWC * 16), BRI_PACKET_QWC, 0, 0, 0);
    p = (char *)(SPR_FRAME * sizeof(((struct BriFramePackets*)0)->packets[0]) + (unsigned int)brbuf);
    for (j = 0; j < BRI_MODE_GLYPHS; j++, p += 144)
        sceVif1PkRef(packet, p, 9, 0, 0, 0);
#endif
}
