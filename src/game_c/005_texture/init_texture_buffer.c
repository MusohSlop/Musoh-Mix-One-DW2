#include "005_texture.h"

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
extern TexBuffData game_gulTexData[];
extern TexBuffData csel_gulTexData[];
extern TexBuffData ending_gulTexData[];
extern TexBuffData main_gulClutData[];
extern TexBuffData ending_gulClutData[];
extern int clut_buff_num;
extern int tex_buff_num;
extern void get_buff_w(int format, unsigned short *width, unsigned short *height);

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

static __inline__ long set_clut(unsigned short *sz, long adr, int psm, int w, int h)
{
    long size;

    sz[0] = w;
    sz[1] = h;
    get_buff_w(psm, &sz[0], &sz[1]);
    size = calc(psm, sz[0], sz[1]);
    gulClutData[clut_buff_num].w = sz[0];
    gulClutData[clut_buff_num].h = sz[1];
    gulClutData[clut_buff_num].psm = psm;
    gulClutData[clut_buff_num].adr = adr;
    clut_buff_num++;
    return adr + size;
}

static __inline__ long set_tex(unsigned short *sz, long adr, int psm, int w, int h)
{
    sz[0] = w;
    sz[1] = h;
    get_buff_w(psm, &sz[0], &sz[1]);
    gulTexData[tex_buff_num].w = sz[0];
    gulTexData[tex_buff_num].h = sz[1];
    gulTexData[tex_buff_num].adr = adr;
    gulTexData[tex_buff_num].psm = psm;
    tex_buff_num++;
    return adr + calc(psm, sz[0], sz[1]);
}

void init_texture_buffer(void)
{
    unsigned short fb[2];
    unsigned short sz[2];
    unsigned short cs[2];
    unsigned short ed[2];
    long fbsize;
    long adr;
    long tex_adr;
    int i, j;
    unsigned short w, h;
    unsigned short *fbh = &fb[1];

    w = gResH / 64 * 64;
    h = gResV / 64 * 64;
    fb[0] = w;
    gulTexData = game_gulTexData;
    gulClutData = main_gulClutData;
    fb[1] = h;
    clut_buff_num = 0;
    get_buff_w(2, &fb[0], fbh);
    fbsize = fb[0] * fb[1] / 2;
    fb[0] = 64;
    h = gResV % 64 / 32 * 32;
    fb[1] = h;
    get_buff_w(2, &fb[0], fbh);
    adr = fbsize;
    for (i = 0; i < gResH / 64; i++) {
        adr += fb[0] * fb[1] / 2;
        for (j = 0; j < 8; j++) {
            adr = set_clut(sz, adr, 2, 16, 16);
        }
    }
    adr += fbsize;
    for (i = 0; i < gResH / 64; i++) {
        adr += fb[0] * fb[1] / 2;
        for (j = 0; j < 16; j++) {
            adr = set_clut(sz, adr, 2, 8, 2);
        }
    }
    adr += fbsize;
    for (i = 0; i < gResH / 64; i++) {
        if (i < gResH / 128) {
            for (j = 0; j < 8; j++) {
                adr = set_clut(sz, adr, 2, 16, 16);
            }
        } else {
            for (j = 0; j < 16; j++) {
                adr = set_clut(sz, adr, 2, 8, 2);
            }
        }
        adr += fb[0] * fb[1] / 2;
    }
    fb[0] = gResH;
    fb[1] = gResV;
    get_buff_w(50, &fb[0], fbh);
    fbsize = fb[0] * fb[1] / 2;
    adr = fbsize * 3;
    for (j = 0; j < 320; j++) {
        adr = set_clut(sz, adr, 2, 16, 16);
    }
    for (j = 0; j < 8; j++) {
        adr = set_clut(sz, adr, 0, 16, 16);
    }
    for (j = 0; j < 32; j++) {
        adr = set_clut(sz, adr, 0, 8, 2);
    }

    tex_buff_num = 0;
    tex_adr = adr;
    adr = set_tex(sz, adr, 20, 768, 256);
    adr = set_tex(sz, adr, 20, 256, 256);
    adr = set_tex(sz, adr, 20, 1024, 256);
    for (j = 0; j < 24; j++) {
        adr = set_tex(sz, adr, 19, 256, 256);
    }
    adr = set_tex(sz, adr, 19, 256, 128);
    adr = set_tex(sz, adr, 19, 256, 128);
    adr = set_tex(sz, adr, 19, 256, 64);
    adr = set_tex(sz, adr, 20, 256, 256);
    for (j = 0; j < 12; j++) {
        adr = set_tex(sz, adr, 19, 256, 256);
    }
    adr = set_tex(sz, adr, 19, 512, 128);
    for (j = 0; j < 4; j++) {
        adr = set_tex(sz, adr, 20, 256, 256);
    }
    adr = set_tex(sz, adr, 19, 256, 128);
    adr = set_tex(sz, adr, 20, 512, 256);

    gulTexData = csel_gulTexData;
    gulClutData = main_gulClutData;
    tex_buff_num = 0;
    adr = tex_adr;
    adr = set_tex(cs, adr, 20, 768, 256);
    adr = set_tex(cs, adr, 20, 256, 256);
    adr = set_tex(cs, adr, 20, 1024, 256);
    for (j = 0; j < 29; j++) {
        adr = set_tex(cs, adr, 19, 256, 256);
    }
    adr = set_tex(cs, adr, 19, 640, 448);
    adr = set_tex(cs, adr, 19, 64, 64);
    adr = set_tex(cs, adr, 19, 512, 384);
    for (j = 0; j < 8; j++) {
        adr = set_tex(cs, adr, 19, 256, 128);
    }
    adr = set_tex(cs, adr, 20, 160, 224);
    adr = set_tex(cs, adr, 20, 256, 256);

    adr = 0x90000;
    gulTexData = ending_gulTexData;
    gulClutData = ending_gulClutData;
    clut_buff_num = 0;
    for (j = 0; j < 280; j++) {
        adr = set_clut(ed, adr, 2, 8, 2);
    }
    for (j = 0; j < 16; j++) {
        adr = set_clut(ed, adr, 2, 8, 2);
    }
    tex_buff_num = 0;
    adr = set_tex(ed, adr, 0, 320, 320);
    adr = set_tex(ed, adr, 0, 320, 320);
    adr = set_tex(ed, adr, 20, 1024, 1024);
    gulTexData = game_gulTexData;
    gulClutData = main_gulClutData;
}
