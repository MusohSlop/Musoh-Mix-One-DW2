/* init_charsel: build the character select work area (packets, sprites, fog layers).
   wave6/big5d first draft (m2c + init_stagesel layout).
   BLOCKER: the VU0 store at 0x295ffc is `lqc2 vf1 ; mfc1 t1 ; qmtc2 t1,vf2 ; vftoi0 vf2,vf2 ; vnop x3 ;
   vmtir vi1,vf2x ; viadd vi1,vi0,vi1 ; vnop x2 ; vsqi vf1,(vi1++)`, which ee_vu0_store_vumem (vnop x3 in place
   of viadd + vnop x2) does not model; ee_vu0_store_vumem stands in for it here. */
#include "ee_macros.h"
#include "054_charsel.h"
typedef unsigned long long u64;
#define CB(off) ((char *)csel_buff + (off))
#define U64(p, off) (*(u64 *)((char *)(p) + (off)))
typedef struct FileSec { int sector, size, pad[2]; } FileSec;
extern CselBuff *csel_buff;
extern int play_side_select;
extern FileSec stfog_file_sec[3];
extern u64 SPTEX_TAG[2], GR_TAG[2], GT_TAG[2];
extern short cs_init_data[], ss_init_fogdata0[], ss_init_fogdata1[];
extern int *gulClutData;
extern void *memalign(int, int), FlushCache(int), free(void *), *memset(void *, int, unsigned int);
extern void *sec_read(int, int);
extern u64 load_tim(void *, int, int, int, int, int);
extern void InitSelectCharaModels(void), cs_set_rgb0(void *), set_ps_cursor(void *, int);
extern void g_set_DefMenuEnv(void *), g_make_moji_vifgt(void *, int, int, int, char *, int, int), g_make_mode_moji_vifgt(void *);
extern void g_set_vifcode4(void *, int), init_spritex(void *, u64, int), g_ivector_SetInitData(int *, short *, int), g_ivector_SLL_4(int *);
extern void g_set_SprtXYZ(void *, int *, int), g_set_SprtUV(void *, int *), init_gour(void *, int, u64 *);
extern void g_set_GourXYZ(void *, int *, int), g_init_SpriTex(void *, int);
extern void g_init_GourTex(void *, int), g_set_GourtXYZ(void *, int *, int), g_set_GourtUV(void *, int *);
extern void g_SelLR_init(void *, void *, short *, int, int), g_init_font_moji(void *);

void init_charsel(void)
{
    u64 fog[3];
    float col[4] __attribute__((aligned(16)));
    u64 tim;
    void *file;
    int i, j, k, f;
    char *pk, *p;
    short *d;
    int *alpha;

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
    memset(col, 0, 16);
    col[2] = 255.0f;
    ee_vu0_store_vumem(col, 1054.0f);
    for (f = 0; f < 2; f++) {
        g_set_DefMenuEnv(CB(f * 0x90 + 0x30));
        g_make_moji_vifgt(CB(f * 0x510 + 0x150), 2, 0x10, 0x14, "CHARACTER", 9, 0x51);
        g_make_moji_vifgt(CB(f * 0x360 + 0xb70), 2, 0x80, 0x38, "SELECT", 6, 0x51);
        g_make_mode_moji_vifgt(CB(f * 0x5a0 + 0x1230));
        pk = CB(f * 0xd60 + 0x1d70);
        g_set_vifcode4(pk, 0xd60);
        U64(pk, 0x6b0) = GR_TAG[0] + 1;
        U64(pk, 0x6b8) = GR_TAG[1];
        p = pk + 0x6c0;
        init_gour(p, 1, GR_TAG);
        csel_buff->vec[0] = 0x82;
        csel_buff->vec[2] = 0x1fe;
        csel_buff->vec[1] = 0x148 / gResV_div;
        csel_buff->vec[3] = 0x188 / gResV_div;
        g_ivector_ADD_gScreen(csel_buff->vec);
        g_ivector_SLL_4(csel_buff->vec);
        g_set_GourXYZ(p, csel_buff->vec, 0xfff0);
        cs_set_rgb0(p);
        U64(pk, 0x10) = SPTEX_TAG[0] + 19;
        U64(pk, 0x18) = (SPTEX_TAG[1] & ~0xfULL) | 7;
        p = pk + 0x20;
        d = cs_init_data + 8;
        for (j = 0; j < 19; j++, p += 0x40, d += 9) {
            if (j == 11) init_spritex(p, tim, 1);
            else g_init_SpriTex(p, d[0] + 0x50);
            g_ivector_SetInitData(csel_buff->vec, d - 8, gResV_div);
            g_ivector_ADD_gScreen(csel_buff->vec);
            g_ivector_SLL_4(csel_buff->vec);
            g_set_SprtXYZ(p, csel_buff->vec, 0xfff8);
            g_ivector_SetInitData(csel_buff->vec, d - 4, 1);
            g_ivector_SLL_4(csel_buff->vec);
            g_set_SprtUV(p, csel_buff->vec);
        }
        U64(pk, 0x4e0) = GT_TAG[0] + 4;
        U64(pk, 0x4e8) = (GT_TAG[1] & ~0xfULL) | 7;
        p = pk + 0x4f0;
        d = cs_init_data + j * 9;
        for (k = 0; k < 4; k++, p += 0x70, d += 9) {
            g_init_GourTex(p, d[8] + 0x50);
            g_ivector_SetInitData(csel_buff->vec, d, gResV_div);
            g_ivector_ADD_gScreen(csel_buff->vec);
            g_ivector_SLL_4(csel_buff->vec);
            g_set_GourtXYZ(p, csel_buff->vec, 0xfff8);
            g_ivector_SetInitData(csel_buff->vec, d + 4, 1);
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
        }
        U64(pk, 0x710) = SPTEX_TAG[0] + 12;
        U64(pk, 0x718) = (SPTEX_TAG[1] & ~0xfULL) | 7;
        p = pk + 0x720;
        for (i = 0; i < 3; i++) {
            alpha = (int *)CB(0x7ac4) + i;
            *alpha = (2 - i) * 43 + 1;
            d = ss_init_fogdata0;
            for (k = 0; k < 4; k++, p += 0x40, d += 4) {
                init_spritex(p, fog[i], 1);
                U64(p, 0) = (U64(p, 0) & 0xfff8001fffffffffULL) | (*(u64 *)((char *)gulClutData + 0x2560) >> 6 << 37);
                g_ivector_SetInitData((int *)col, d, gResV_div);
                g_ivector_ADD_gScreen((int *)col);
                g_ivector_SLL_4((int *)col);
                g_set_SprtXYZ(p, (int *)col, 0);
                g_ivector_SetInitData((int *)col, ss_init_fogdata1 + i * 4, 1);
                g_ivector_SLL_4((int *)col);
                g_set_SprtUV(p, (int *)col);
                U64(p, 0x10) = ((u64)(*alpha & 0x3f) << 24) | 0x100707070ULL;
            }
        }
        g_SelLR_init(pk + 0xa20, pk + 0xa30, cs_init_data + 171, 4, 0xffff);
        U64(pk, 0xb70) = GR_TAG[0] + 6;
        U64(pk, 0xb78) = GR_TAG[1];
        p = pk + 0xb80;
        for (k = 0; k < 6; k++, p += 0x50) {
            init_gour(p, 1, GR_TAG);
            set_ps_cursor(p, k);
            U64(p, 0x38) = 0x100000000ULL;
            U64(p, 0x28) = 0x100000000ULL;
            U64(p, 0x18) = 0x100000000ULL;
            U64(p, 0x8) = 0x100000000ULL;
        }
    }
    g_init_font_moji(CB(0x3830));
}
