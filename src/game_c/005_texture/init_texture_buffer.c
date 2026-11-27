#include "005_texture.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
/* EU: the PAL frame buffers leave half-width texture pages; csel and ending reuse sz */
#define TEX_WIDE_W 512
#define TEX_ED_W 512
#define TEX_ED_H 256
#define TEX_ED_ADR 0xa0000
#define TS_CS sz
#define TS_ED sz
#else
#define TEX_WIDE_W 1024
#define TEX_ED_W 1024
#define TEX_ED_H 1024
#define TEX_ED_ADR 0x90000
#define TS_CS cs
#define TS_ED ed
#endif

typedef struct {
    u64 adr;
    int w;
    int h;
    int psm;
    int pad[3];
} TexBuffData;

extern volatile int gResH;
extern volatile int gResV;
extern TexBuffData *gulTexData;
extern TexBuffData *gulClutData;
extern TexBuffData game_gulTexData[50];
extern TexBuffData csel_gulTexData[45];
extern TexBuffData ending_gulTexData[3];
extern TexBuffData main_gulClutData[720];
extern TexBuffData ending_gulClutData[296];
extern int clut_buff_num;
extern int tex_buff_num;
extern void get_buff_w(int format, unsigned short *width, unsigned short *height);

typedef struct {
    unsigned short width, height;
} TextureSize;

static __inline__ long calc(int format, unsigned short width, unsigned short height)
{
    long size = 0;
    switch (format) {
    case 0: case 1: case 48: case 49: size = width * height; break;
    case 2: case 10: case 50: case 58: size = width * height / 2; break;
    case 19: size = width * height / 4; break;
    case 20: size = width * height / 8; break;
    }
    return size;
}

static __inline__ long set_clut(TextureSize *sz, long adr, int psm, int w, int h)
{
    long size;

    sz->width = w;
    sz->height = h;
    get_buff_w(psm, &sz->width, &sz->height);
    size = calc(psm, sz->width, sz->height);
    gulClutData[clut_buff_num].w = sz->width;
    gulClutData[clut_buff_num].h = sz->height;
    gulClutData[clut_buff_num].psm = psm;
    gulClutData[clut_buff_num].adr = adr;
    clut_buff_num++;
    return adr + size;
}

static __inline__ long set_tex(TextureSize *sz, long adr, int psm, int w, int h)
{
    long size;

    sz->width = w;
    sz->height = h;
    get_buff_w(psm, &sz->width, &sz->height);
    gulTexData[tex_buff_num].w = sz->width;
    gulTexData[tex_buff_num].h = sz->height;
    gulTexData[tex_buff_num].adr = adr;
    size = calc(psm, sz->width, sz->height);
    gulTexData[tex_buff_num].psm = psm;
    tex_buff_num++;
    return adr + size;
}

/* FAKEMATCH: per-call copy of set_tex that reads the height before the width store, so the
   width reload has the shorter local-alloc life (original t2/t3 assignment). */
static __inline__ long set_tex_hw(TextureSize *sz, long adr, int psm, int w, int h)
{
    long size;
    unsigned short hh;

    sz->width = w;
    sz->height = h;
    get_buff_w(psm, &sz->width, &sz->height);
    hh = sz->height;
    gulTexData[tex_buff_num].w = sz->width;
    gulTexData[tex_buff_num].h = hh;
    gulTexData[tex_buff_num].adr = adr;
    size = calc(psm, sz->width, sz->height);
    gulTexData[tex_buff_num].psm = psm;
    tex_buff_num++;
    return adr + size;
}

void init_texture_buffer(void)
{
    TextureSize fb;
    TextureSize sz;
#if DW2_REGION < DW2_REGION_EU
    TextureSize cs;
    TextureSize ed;
#endif
    long fbsize;
    long adr;
    long tex_adr;
    int i, j;
    unsigned short w, h;

#if DW2_REGION >= DW2_REGION_EU
    /* EU: one 50-format frame buffer for the 512-line screen, the clut blocks as flat runs */
    w = gResH;
    h = gResV;
    gulTexData = game_gulTexData;
    gulClutData = main_gulClutData;
    fb.width = w;
    fb.height = h;
    clut_buff_num = 0;
    get_buff_w(50, &fb.width, &fb.height);
    adr = fb.width * fb.height / 2;
    adr *= 3;
    for (i = 0; i < 80; i++) {
        adr = set_clut(&sz, adr, 2, 16, 16);
    }
    for (i = 0; i < 160; i++) {
        adr = set_clut(&sz, adr, 2, 8, 2);
    }
    for (i = 0; i < 40; i++) {
        adr = set_clut(&sz, adr, 2, 16, 16);
    }
    for (i = 0; i < 80; i++) {
        adr = set_clut(&sz, adr, 2, 8, 2);
    }
    for (i = 0; i < 208; i++) {
        adr = set_clut(&sz, adr, 2, 16, 16);
    }
#else
    w = gResH / 64 * 64;
    h = gResV / 64 * 64;
    fb.width = w;
    gulTexData = game_gulTexData;
    gulClutData = main_gulClutData;
    fb.height = h;
    clut_buff_num = 0;
    get_buff_w(2, &fb.width, &fb.height);
    fbsize = fb.width * fb.height / 2;
    fb.width = 64;
    h = gResV % 64 / 32 * 32;
    fb.height = h;
    get_buff_w(2, &fb.width, &fb.height);
    adr = fbsize;
    for (i = 0; i < gResH / 64; i++) {
        adr += fb.width * fb.height / 2;
        for (j = 0; j < 8; j++) {
            adr = set_clut(&sz, adr, 2, 16, 16);
        }
    }
    adr += fbsize;
    for (i = 0; i < gResH / 64; i++) {
        adr += fb.width * fb.height / 2;
        for (j = 0; j < 16; j++) {
            adr = set_clut(&sz, adr, 2, 8, 2);
        }
    }
    adr += fbsize;
    for (i = 0; i < gResH / 64; i++) {
        if (i < gResH / 128) {
            for (j = 0; j < 8; j++) {
                adr = set_clut(&sz, adr, 2, 16, 16);
            }
        } else {
            for (j = 0; j < 16; j++) {
                adr = set_clut(&sz, adr, 2, 8, 2);
            }
        }
        adr += fb.width * fb.height / 2;
    }
    fb.width = gResH;
    fb.height = gResV;
    get_buff_w(50, &fb.width, &fb.height);
    fbsize = fb.width * fb.height / 2;
    adr = fbsize * 3;
    for (i = 0; i < 320; i++) {
        adr = set_clut(&sz, adr, 2, 16, 16);
    }
#endif
    for (i = 0; i < 8; i++) {
        adr = set_clut(&sz, adr, 0, 16, 16);
    }
    for (i = 0; i < 32; i++) {
        adr = set_clut(&sz, adr, 0, 8, 2);
    }

    tex_buff_num = 0;
    tex_adr = adr;
    adr = set_tex(&sz, adr, 20, 768, 256);
    adr = set_tex(&sz, adr, 20, 256, 256);
    adr = set_tex(&sz, adr, 20, TEX_WIDE_W, 256);
    for (i = 0; i < 24; i++) {
        adr = set_tex(&sz, adr, 19, 256, 256);
    }
    adr = set_tex(&sz, adr, 19, 256, 128);
    adr = set_tex(&sz, adr, 19, 256, 128);
    /* FAKEMATCH: height-first set_tex copy (see set_tex_hw) */
    adr = set_tex_hw(&sz, adr, 19, 256, 64);
    adr = set_tex(&sz, adr, 20, 256, 256);
    for (i = 0; i < 12; i++) {
        adr = set_tex(&sz, adr, 19, 256, 256);
    }
    adr = set_tex(&sz, adr, 19, 512, 128);
    for (i = 0; i < 4; i++) {
        adr = set_tex(&sz, adr, 20, 256, 256);
    }
    /* FAKEMATCH: height-first set_tex copy (see set_tex_hw) */
    adr = set_tex_hw(&sz, adr, 19, 256, 128);
    adr = set_tex(&sz, adr, 20, 512, 256);

    gulTexData = csel_gulTexData;
    gulClutData = main_gulClutData;
    tex_buff_num = 0;
    adr = tex_adr;
    adr = set_tex(&TS_CS, adr, 20, 768, 256);
    adr = set_tex(&TS_CS, adr, 20, 256, 256);
    adr = set_tex(&TS_CS, adr, 20, TEX_WIDE_W, 256);
    for (i = 0; i < 29; i++) {
        adr = set_tex(&TS_CS, adr, 19, 256, 256);
    }
    adr = set_tex(&TS_CS, adr, 19, 640, 448);
    adr = set_tex(&TS_CS, adr, 19, 64, 64);
    adr = set_tex(&TS_CS, adr, 19, 512, 384);
    for (i = 0; i < 8; i++) {
        adr = set_tex(&TS_CS, adr, 19, 256, 128);
    }
    adr = set_tex(&TS_CS, adr, 20, 160, 224);
    adr = set_tex(&TS_CS, adr, 20, 256, 256);

    adr = TEX_ED_ADR;
    gulTexData = ending_gulTexData;
    gulClutData = ending_gulClutData;
    clut_buff_num = 0;
    for (i = 0; i < 280; i++) {
        adr = set_clut(&TS_ED, adr, 2, 8, 2);
    }
    for (i = 0; i < 16; i++) {
        adr = set_clut(&TS_ED, adr, 2, 8, 2);
    }
    tex_buff_num = 0;
    adr = set_tex(&TS_ED, adr, 0, 320, 320);
    adr = set_tex(&TS_ED, adr, 0, 320, 320);
    adr = set_tex(&TS_ED, adr, 20, TEX_ED_W, TEX_ED_H);
    gulTexData = game_gulTexData;
    gulClutData = main_gulClutData;
}
