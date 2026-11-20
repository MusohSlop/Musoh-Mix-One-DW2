/* init_charsel: build the character select work area (packets, sprites, fog layers).
   wave6/big5d first draft (m2c + init_stagesel layout). */
#include "ee_macros.h"
#include "054_charsel.h"
typedef unsigned long long u64;
#define U64(p, off) (*(u64 *)((char *)(p) + (off)))
typedef struct { unsigned tag, address, pad, vif; } DmaHeader;
typedef struct GlyphPacket { u64 words[18]; } GlyphPacket;
typedef struct MenuPacket {
    unsigned command, address, pad, vif;
    u64 tag[2], registers[14];
} MenuPacket;
typedef struct CharSelectDma {
    char prefix[0x30];
    MenuPacket environment[2];
    GlyphPacket title[2][9], subtitle[2][6], mode[2][10];
} CharSelectDma;
typedef struct CharSelectWork { CselBuff state; int fog_phase[3]; } CharSelectWork;
typedef struct SelGour { u64 w[10]; } SelGour;
typedef short Row[9];
typedef struct FileSec { int sector, size, pad[2]; } FileSec;
extern CselBuff *csel_buff;
extern int play_side_select;
extern FileSec stfog_file_sec[3];
extern u64 SPTEX_TAG[2], GR_TAG[2], GT_TAG[2];
extern short cs_init_data[], ss_init_fogdata0[4][4], ss_init_fogdata1[12][4];
extern int *gulClutData;
extern void *memalign(unsigned int, unsigned int), *memset(void *, int, unsigned int);
extern void FlushCache(int), free(void *);
extern void *sec_read(int, int);
extern u64 load_tim(unsigned int *, unsigned short, unsigned short, int, int, int);
extern void InitSelectCharaModels(void), cs_set_rgb0(u64 *), set_ps_cursor(void *, int);
extern void g_set_DefMenuEnv(MenuPacket *);
extern void g_make_moji_vifgt(u64 *, int, int, int, const char *, int, u64);
extern void g_make_mode_moji_vifgt(u64 *);
extern void g_set_vifcode4(DmaHeader *, unsigned int), init_spritex(void *, u64, int), g_ivector_SetInitData(int *, short *, int), g_ivector_SLL_4(int *);
extern void g_set_SprtXYZ(void *, int *, int), g_set_SprtUV(void *, int *), init_gour(u64 *, int);
extern void g_set_GourXYZ(void *, int *, int), g_init_SpriTex(void *, int);
extern void g_init_GourTex(void *, int), g_set_GourtXYZ(void *, int *, int), g_set_GourtUV(void *, int *);
extern void g_SelLR_init(void *, void *, short *, int, int), g_init_font_moji(void *);

static __inline__ void cs_set_vu_col(void)
{
    float col[4] __attribute__((aligned(16)));
    memset(col, 0, 16);
    col[2] = 255.0f;
    ee_vu0_store_vumem_viadd(col, 1054.0f);
}

static __inline__ void cs_set_fog_xyuv(void *p, short *xy, short *uv)
{
    int vec[4] __attribute__((aligned(16)));
    g_ivector_SetInitData(vec, xy, gResV_div);
    g_ivector_ADD_gScreen(vec);
    g_ivector_SLL_4(vec);
    g_set_SprtXYZ(p, vec, 0);
    g_ivector_SetInitData(vec, uv, 1);
    g_ivector_SLL_4(vec);
    g_set_SprtUV(p, vec);
}

void init_charsel(void)
{
    u64 fog[3];
    u64 tim;
    void *file;
    int i, j, k, f;
    char *pk, *p, *q;
    short *d;
    int *phase;
    int n; short *e, *sb; Row *rows;
    u64 *fp;
    int m;

    csel_buff = memalign(16, 0x7ad0);
    FlushCache(0);
    csel_buff->frame = 30;
    csel_buff->side = 0;
    play_side_select = 0;
    csel_buff->count = 0;
    file = sec_read(0xeb30, 0x11);
    FlushCache(0);
    tim = load_tim(file, 0, 0, 1, 0x131, 0);
    free(file);
    for (i = 0; i < 3; i++) {
        file = sec_read(stfog_file_sec[i].sector, stfog_file_sec[i].size);
        FlushCache(0);
        fog[i] = load_tim(file, (i << 7) & 0x80, (i << 6) & 0x80, 0x2c, i + 0x12a, 0);
        free(file);
    }
    InitSelectCharaModels();
    cs_set_vu_col();
    for (f = 0; f < 2; f++) {
        g_set_DefMenuEnv(&((CharSelectDma *)csel_buff)->environment[f]);
        g_make_moji_vifgt(((CharSelectDma *)csel_buff)->title[f][0].words, 2, 0x10, 0x14, "CHARACTER", 9, 0x51);
        g_make_moji_vifgt(((CharSelectDma *)csel_buff)->subtitle[f][0].words, 2, 0x80, 0x38, "SELECT", 6, 0x51);
        g_make_mode_moji_vifgt(((CharSelectDma *)csel_buff)->mode[f][0].words);
        pk = csel_buff->pkt[f];
        g_set_vifcode4((DmaHeader *)pk, 0xd60);
        q = pk + 0x20;
        U64(pk, 0x6b0) = GR_TAG[0] + 1;
        U64(pk, 0x6b8) = GR_TAG[1];
        p = pk + 0x6c0;
        init_gour((u64 *)p, 1);
        csel_buff->vec[0] = 0x82;
        csel_buff->vec[1] = 0x148 / gResV_div;
        csel_buff->vec[2] = 0x1fe;
        csel_buff->vec[3] = 0x188 / gResV_div;
        g_ivector_ADD_gScreen(csel_buff->vec);
        g_ivector_SLL_4(csel_buff->vec);
        g_set_GourXYZ(p, csel_buff->vec, 0xfff0);
        cs_set_rgb0((u64 *)p);
        U64(pk, 0x10) = SPTEX_TAG[0] + 19;
        U64(pk, 0x18) = (SPTEX_TAG[1] & ~0xfULL) | 7;
        p = pk + 0x20;
        n = 0;
        rows = (Row *)cs_init_data;
        sb = cs_init_data;
        for (k = 0; k < 19; k++) {
            p = q + k * 0x40;
            e = &sb[n * 9 + 8];
            if (k == 11) init_spritex(p, tim, 1);
            else g_init_SpriTex(p, *e + 0x50);
            g_ivector_SetInitData(csel_buff->vec, &sb[n * 9], gResV_div);
            g_ivector_ADD_gScreen(csel_buff->vec);
            g_ivector_SLL_4(csel_buff->vec);
            g_set_SprtXYZ(p, csel_buff->vec, 0xfff8);
            g_ivector_SetInitData(csel_buff->vec, &sb[n * 9 + 4], 1);
            g_ivector_SLL_4(csel_buff->vec);
            g_set_SprtUV(p, csel_buff->vec);
            n++;
        }
        q = pk + 0x710;
        U64(pk, 0x4e0) = GT_TAG[0] + 4;
        U64(pk, 0x4e8) = (GT_TAG[1] & ~0xfULL) | 7;
        p = pk + 0x4f0;
        for (k = 0; k < 4; k++, p += 0x70) {
            g_init_GourTex(p, ((short *)((Row *)cs_init_data + n))[8] + 0x50);
            g_ivector_SetInitData(csel_buff->vec, (short *)((Row *)cs_init_data + n), gResV_div);
            g_ivector_ADD_gScreen(csel_buff->vec);
            g_ivector_SLL_4(csel_buff->vec);
            g_set_GourtXYZ(p, csel_buff->vec, 0xfff8);
            g_ivector_SetInitData(csel_buff->vec, (short *)((Row *)cs_init_data + n) + 4, 1);
            g_ivector_SLL_4(csel_buff->vec);
            g_set_GourtUV(p, csel_buff->vec);
            if ((unsigned)k < 2) {
                U64(p, 0x10) = 0x100404040ULL;
                U64(p, 0x28) = 0x180404040ULL;
                U64(p, 0x40) = 0x100404040ULL;
                U64(p, 0x58) = 0x180404040ULL;
            } else if ((unsigned)(k - 2) < 2) {
                U64(p, 0x10) = 0x180404040ULL;
                U64(p, 0x28) = 0x100404040ULL;
                U64(p, 0x40) = 0x180404040ULL;
                U64(p, 0x58) = 0x100404040ULL;
            }
            n++;
        }
        U64(pk, 0x710) = SPTEX_TAG[0] + 12;
        U64(pk, 0x718) = (SPTEX_TAG[1] & ~0xfULL) | 7;
        p = q + 0x10;
        phase = ((CharSelectWork *)csel_buff)->fog_phase;
        fp = fog;
        for (m = 0; m < 3; m++) {
            int *alpha = &phase[m];
            *alpha = (2 - m) * 43 + 1;
            for (k = 0; (unsigned)k < 4; k++, p += 0x40) {
                init_spritex(p, fp[m], 1);
                U64(p, 0) = (U64(p, 0) & 0xfff8001fffffffffULL) | (*(u64 *)((char *)gulClutData + 0x2560) >> 6 << 37);
                cs_set_fog_xyuv(p, ss_init_fogdata0[k], ss_init_fogdata1[m]);
                U64(p, 0x10) = ((u64)(*alpha & 0x3f) << 24) | 0x100707070ULL;
            }
        }
        g_SelLR_init(pk + 0xa20, pk + 0xa30, cs_init_data + 171, 4, 0xffff);
        U64(pk, 0xb70) = GR_TAG[0] + 6;
        U64(pk, 0xb78) = GR_TAG[1];
        for (k = 0; k < 6; k++) {
            char *c = (char *)((SelGour *)(pk + 0xb80) + k);
            init_gour((u64 *)c, 1);
            set_ps_cursor(c, k);
            U64(c, 0x38) = 0x100000000ULL;
            U64(c, 0x28) = 0x100000000ULL;
            U64(c, 0x18) = 0x100000000ULL;
            U64(c, 0x8) = 0x100000000ULL;
        }
    }
    g_init_font_moji(csel_buff->font);
}
