#include "region.h"
/* init_charsel: build the character select work area (packets, sprites, fog layers). */
#include "ee_macros.h"
#include "054_charsel.h"
/* Europe: the disc sectors moved (header 054_charsel.h holds the JP/US values). */
#if DW2_REGION >= DW2_REGION_EU
#undef CSEL_TIM_SECTOR
#define CSEL_TIM_SECTOR DW2_SECTOR(0xe2ad)
/* Europe (PAL): the selection frame (csel_buff->vec[1], vec[3]) sits 46 lines lower (US 0x130 / 0x188). */
#undef CSEL_VEC1_START
#define CSEL_VEC1_START 0x15e
#define CSEL_VEC3_END 0x1b6
#else
#define CSEL_VEC3_END 0x188
#endif
typedef unsigned long long u64;
typedef struct GlyphPacket { u64 words[18]; } GlyphPacket;
typedef struct MenuPacket {
    unsigned command, address, pad, vif;
    u64 tag[2], registers[14];
} MenuPacket;
typedef struct Sprite { u64 texture, primitive, color, uv0, xyz0, uv1, xyz1, pad; } Sprite;
typedef struct Gour { u64 primitive; struct { u64 rgba, xyz; } v[4]; u64 pad; } Gour;
typedef struct GourT { u64 texture, pad; struct { u64 color; u64 uv, xyz; } v[4]; } GourT;
typedef struct Packet {
    u64 vif[2];
    u64 tag0[2]; Sprite spr[19];
    u64 tag1[2]; GourT gt[4];
    u64 tag2[2]; Gour waku;
    u64 tag3[2]; Sprite fog[12];
    u64 tag4[2]; Gour sel[4];
    u64 tag5[2]; Gour cursor[6];
} Packet;
typedef struct CharSelectWork {
    char prefix[0x30];
    MenuPacket environment[2];
    GlyphPacket title[2][CSEL_TITLE_N], subtitle[2][CSEL_SUB_N], mode[2][CSEL_MODE_N];
    Packet packet[2];
    char font[0x39c0 - 0x3830];
    CselObj obj[28];
    int vec[4];
    int timer;
    float previous, target;
    int pad7a9c, slot, selected, direction, count;
    float radius;
    int saved, frame, selecting_side, side;
    int fog_phase[3];
} CharSelectWork;
#define work ((CharSelectWork *)csel_buff)
typedef struct FileSec { int sector, size, pad[2]; } FileSec;
extern CselBuff *csel_buff;
extern int play_side_select;
extern FileSec stfog_file_sec[3];
extern u64 SPTEX_TAG[2], GR_TAG[2], GT_TAG[2];
extern short cs_init_data[][9], ss_init_fogdata0[4][4], ss_init_fogdata1[12][4];
extern int *gulClutData;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memalign(unsigned int, unsigned int), *memset(void *, int, __SIZE_TYPE__);
#else
extern void *memalign(unsigned int, unsigned int), *memset(void *, int, unsigned int);
#endif
extern void FlushCache(int), free(void *);
extern void *sec_read(int, int);
extern u64 load_tim(void *, unsigned short, unsigned short, int, int, int);
extern void InitSelectCharaModels(void), cs_set_rgb0(Gour *), set_ps_cursor(Gour *, int);
extern void g_set_DefMenuEnv(MenuPacket *);
extern void g_make_moji_vifgt(u64 *, int, int, int, const char *, int, u64);
#if DW2_REGION >= DW2_REGION_EU
extern void g_make_moji_vifgt2(u64 *, int, int, int, int, int, const char *, int, u64);
#endif
extern void g_make_mode_moji_vifgt(u64 *);
extern void g_set_vifcode4(void *, int), init_spritex(void *, u64, int), g_ivector_SetInitData(int *, short *, int), g_ivector_SLL_4(int *);
extern void g_set_SprtXYZ(void *, int *, int), g_set_SprtUV(void *, int *), init_gour(void *, int);
extern void g_set_GourXYZ(void *, int *, int), g_init_SpriTex(void *, int);
extern void g_init_GourTex(void *, int), g_set_GourtXYZ(void *, int *, int), g_set_GourtUV(void *, int *);
extern void g_SelLR_init(void *, void *, short *, int, int), g_init_font_moji(void *);

/* SetFogOff's parameter qword (0, 0, 255, 0), written inline; a statement expression, so its slot is free again for sprt_fog */
#define set_fog_off() ({     float fog[4] __attribute__((aligned(16)));     memset(fog, 0, 16);     fog[2] = 255.0f;     ee_vu0_store_vumem_viadd(fog, 1054.0f); })
static __inline__ void sprt_fog(Sprite *p, short *xy, short *uv, int z)
{
    int v[4] __attribute__((aligned(16)));
    g_ivector_SetInitData(v,xy,gResV_div);g_ivector_ADD_gScreen(v);g_ivector_SLL_4(v);
    g_set_SprtXYZ(p,v,z);
    g_ivector_SetInitData(v,uv,1);g_ivector_SLL_4(v);
    g_set_SprtUV(p,v);
}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the select packet's GIF tags are not written (its recorders read the sprites' and quads' words and say the
   tags as calls) */
static __inline__ void sptex_tag(u64 *tag, int n)
{
    (void)tag, (void)n;
}
static __inline__ void gr_tag(u64 *tag, int n)
{
    (void)tag, (void)n;
}
#else
static __inline__ void sptex_tag(u64 *tag, int n)
{
    tag[0] = SPTEX_TAG[0] + n;
    tag[1] = (SPTEX_TAG[1] & ~15ULL) | 7;
}
static __inline__ void gr_tag(u64 *tag, int n)
{
    tag[0] = GR_TAG[0] + n;
    tag[1] = GR_TAG[1];
}
#endif
static __inline__ void gourt_col(GourT *p, u64 c0, u64 c1, u64 c2, u64 c3)
{
    p->v[0].color = c0; p->v[1].color = c1; p->v[2].color = c2; p->v[3].color = c3;
}
static __inline__ void gour_col(Gour *p, u64 c)
{
    p->v[3].rgba = c; p->v[2].rgba = c; p->v[1].rgba = c; p->v[0].rgba = c;
}
static __inline__ void fog_init(Sprite *p, u64 *fg, int *phase, u64 *tag)
{
  int i,k;
  sptex_tag(tag,12);
  for (i = 0; i < 3; i++) {
   phase[i]=(2-i)*43+1;
   for (k = 0; k < 4; k++, p++) {
    init_spritex(p,fg[i],1);
    p->texture=(p->texture&0xfff8001fffffffffULL)|(*(u64 *)((char *)gulClutData+0x2560)>>6<<37);
    sprt_fog(p,ss_init_fogdata0[k],ss_init_fogdata1[i],0);
    p->color=((u64)(phase[i]&0x3f)<<24)|0x100707070ULL;
   }
  }
}
void init_charsel(void)
{
    u64 fog[3];
    u64 tim;
    void *file;
    int i, f, j, r;
    Sprite *p;
    GourT *t;
    Gour *g;
    csel_buff = memalign(16, CSEL_VEC_OFS + 0x50);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
    work->frame = 30;
    work->side = 0;
    play_side_select = 0;
    work->count = 0;
    file = sec_read(CSEL_TIM_SECTOR, 0x11);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
    tim = load_tim(file, 0, 0, 1, 0x131, 0);
    free(file);
    for (i = 0; i < 3; i++) {
        file = sec_read(stfog_file_sec[i].sector, stfog_file_sec[i].size);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        FlushCache(0);
#endif
        fog[i] = load_tim(file, (i << 7) & 0x80, (i << 6) & 0x80, 0x2c, i + 0x12a, 0);
        free(file);
    }
    InitSelectCharaModels();
    set_fog_off();
    for (f = 0; f < 2; f++) {
        Packet *pk;
        g_set_DefMenuEnv(&work->environment[f]);
#if DW2_REGION >= DW2_REGION_EU
        /* Europe: the titles use g_make_moji_vifgt2 with an explicit 32 x 32 glyph size. */
        g_make_moji_vifgt2(work->title[f][0].words, 2, 0x10, 0x14, SEL_TITLE_SIZE, 32, CSEL_TITLE_TEXT, CSEL_TITLE_N, 0x51);
        g_make_moji_vifgt2(work->subtitle[f][0].words, 2, SEL_SUB_X, 0x38, SEL_TITLE_SIZE, 32, SEL_SUB_TEXT, CSEL_SUB_N, 0x51);
#else
        g_make_moji_vifgt(work->title[f][0].words, 2, 0x10, 0x14, "CHARACTER", 9, 0x51);
        g_make_moji_vifgt(work->subtitle[f][0].words, 2, 0x80, 0x38, "SELECT", 6, 0x51);
#endif
        g_make_mode_moji_vifgt(work->mode[f][0].words);
        pk = &work->packet[f];
        g_set_vifcode4(pk, 0xd60);
#if DW2_REGION >= DW2_REGION_EU
        /* Europe: the tag2 and tag0 GIF tags are written in place, like tag1 and tag5 (not through gr_tag / sptex_tag). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no GIF tag */
#else
        pk->tag2[0] = GR_TAG[0] + 1; pk->tag2[1] = GR_TAG[1];
#endif
#else
        gr_tag(pk->tag2, 1);
#endif
        g = &pk->waku;
        init_gour(g, 1);
        work->vec[0] = 0x82;
        work->vec[1] = CSEL_VEC1_START / gResV_div;
        work->vec[2] = 0x1fe;
        work->vec[3] = CSEL_VEC3_END / gResV_div;
        g_ivector_ADD_gScreen(work->vec);
        g_ivector_SLL_4(work->vec);
        g_set_GourXYZ(g, work->vec, 0xfff0);
        cs_set_rgb0(g);
#if DW2_REGION >= DW2_REGION_EU
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no GIF tag */
#else
        pk->tag0[0] = SPTEX_TAG[0] + 19; pk->tag0[1] = (SPTEX_TAG[1] & ~15ULL) | 7;
#endif
#else
        sptex_tag(pk->tag0, 19);
#endif
        p = pk->spr;
        r = 0;
        for (j = 0; j < 19; j++, p++) {

            if (j == 11) init_spritex(p, tim, 1);
            else g_init_SpriTex(p, cs_init_data[r][8] + 0x50);
            g_ivector_SetInitData(work->vec, cs_init_data[r], gResV_div);
            g_ivector_ADD_gScreen(work->vec);
            g_ivector_SLL_4(work->vec);
            g_set_SprtXYZ(p, work->vec, 0xfff8);
            g_ivector_SetInitData(work->vec, &cs_init_data[r][4], 1);
            g_ivector_SLL_4(work->vec);
            g_set_SprtUV(p, work->vec);
            r++;
        }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no GIF tag */
#else
        pk->tag1[0] = GT_TAG[0] + 4;
        pk->tag1[1] = (GT_TAG[1] & ~0xfULL) | 7;
#endif
        t = pk->gt;
        for (j = 0; j < 4; j++, t++) {
            g_init_GourTex(t, cs_init_data[r][8] + 0x50);
            g_ivector_SetInitData(work->vec, cs_init_data[r], gResV_div);
            g_ivector_ADD_gScreen(work->vec);
            g_ivector_SLL_4(work->vec);
            g_set_GourtXYZ(t, work->vec, 0xfff8);
            g_ivector_SetInitData(work->vec, &cs_init_data[r][4], 1);
            g_ivector_SLL_4(work->vec);
            g_set_GourtUV(t, work->vec);
            if ((unsigned)j < 2) {
                gourt_col(t, 0x100404040ULL, 0x180404040ULL, 0x100404040ULL, 0x180404040ULL);
            } else if ((unsigned)(j - 2) < 2) {
                gourt_col(t, 0x180404040ULL, 0x100404040ULL, 0x180404040ULL, 0x100404040ULL);
            }
            r++;
        }
        fog_init(pk->fog, fog, work->fog_phase, pk->tag3);
        g_SelLR_init(pk->tag4, pk->sel, cs_init_data[19], 4, 0xffff);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no GIF tag */
#else
        pk->tag5[0] = GR_TAG[0] + 6; pk->tag5[1] = GR_TAG[1];
#endif
        for (j = 0; j < 6; j++) {
            g = &pk->cursor[j];
            init_gour(g, 1);
            set_ps_cursor(g, j);
            gour_col(g, 0x100000000ULL);
        }
    }
    g_init_font_moji(work->font);
}
