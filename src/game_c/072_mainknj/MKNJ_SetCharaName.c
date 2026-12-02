#include "069_setprim.h"
#include "region.h"

typedef struct MknjTex {
    unsigned char flag, width;
    unsigned short code;
} MknjTex;

extern MknjTex MKNJ_Tex[256];
extern GsprmTexInfo MKNJ_NameTexInfo;
extern int MKNJ_NameColor[3][4][4];
typedef struct {
    u_long64 address;
    int width, height, format;
    int reserved[3];
} TextureBuffer;

typedef struct {
    u_long64 address;
    u_long64 reserved[3];
} PaletteBuffer;

extern TextureBuffer *gulTexData;
extern PaletteBuffer *gulClutData;
extern void GSPRM_InitGourTexPacket(GsprmGourTexPacket *, u_long64,
                                   GsprmTexInfo *, int, int (*)[4]);

#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u_long64)(tbp) | ((u_long64)(tbw) << 14) | \
     ((u_long64)(psm) << 20) | ((u_long64)(tw) << 26) | \
     ((u_long64)(th) << 30) | ((u_long64)(tcc) << 34) | \
     ((u_long64)(tfx) << 35) | ((u_long64)(cbp) << 37) | \
     ((u_long64)(cpsm) << 51) | ((u_long64)(csm) << 55) | \
     ((u_long64)(csa) << 56) | ((u_long64)(cld) << 61))

enum {
    NAME_ATLAS_BUFFER = 2,
    NAME_ATLAS_PALETTE = 295,
    NAME_ATLAS_COLUMNS = 42,
    NAME_CELL_SIZE = 24
};

#if DW2_REGION == DW2_REGION_DE /* Germany: 22 name cells */
#define SCN_CELLS 22
#elif DW2_REGION == DW2_REGION_FR /* France: 21 name cells */
#define SCN_CELLS 21
#else
#define SCN_CELLS 15
#endif
#if DW2_REGION >= DW2_REGION_US
/* US: the name is printed letter by letter (up to 15 cells of 32x32 from the ASCII row of
   mojimember, clamped to cell 47), squeezed to 3/4 pitch past 12 letters; one 256-byte packet per
   letter, its UV words stored before the CLAMP word. */
extern unsigned char *chara_name[256];
extern char mojimember[3][48];
extern u_long64 sprt_tex0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern unsigned char ToUpper(unsigned char);   /* as defined */
#else
extern int ToUpper(int);
#endif
extern unsigned int strlen(const unsigned char *);

static inline unsigned int MKNJ_MojiIndex(int ch)
{
    char c = ToUpper(ch);
    unsigned int j;

    for (j = 0; j < 48; j++)
        if (c == mojimember[2][j])
            break;
    return j < 48 ? j : 47;
}

void MKNJ_SetCharaName(unsigned char *packet, int index, int color, int x, int y, int z, int size, int height)
{
    unsigned char *s = chara_name[index];
    u_long64 tex0 = (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[81].address >> 6) << 37);
    unsigned int len = strlen(s), k, j;
    GsprmTexInfo *ti;

    ti = &MKNJ_NameTexInfo;
    for (k = 0; k < SCN_CELLS; k++, s++) {
        if (len < 13)
            ti->x = x + k * size;
        else
            ti->x = x + k * (size * 3 / 4);
        ti->y = y;
        ti->w = size;
        ti->h = height;
        if (k < len)
            j = MKNJ_MojiIndex(*s);
        else
            j = MKNJ_MojiIndex(' ');
        ti->u = (j % 8) * 32;
        ti->v = (j / 8) * 32;
        GSPRM_InitGourTexPacket((GsprmGourTexPacket *)packet, tex0, ti, z, MKNJ_NameColor[color]);
        *(unsigned short *)(packet + 168) = (unsigned short)ti->u * 16;
        *(unsigned short *)(packet + 170) = (unsigned short)ti->v * 16;
        *(unsigned short *)(packet + 192) = (unsigned short)(ti->u + 32) * 16;
        *(unsigned short *)(packet + 194) = (unsigned short)ti->v * 16;
        *(unsigned short *)(packet + 216) = (unsigned short)ti->u * 16;
        *(unsigned short *)(packet + 218) = (unsigned short)(ti->v + 32) * 16;
        *(unsigned short *)(packet + 240) = (unsigned short)(ti->u + 32) * 16;
        *(unsigned short *)(packet + 242) = (unsigned short)(ti->v + 32) * 16;
        *(u_long64 *)(packet + 32) = 10 | ((u_long64)ti->u << 4) | ((u_long64)(ti->u + 31) << 14)
            | ((u_long64)ti->v << 24) | ((u_long64)(ti->v + 31) << 34);
        packet += 256;
    }
}
#else
void MKNJ_SetCharaName(void *packet, int index, int color, int x, int y, int z, int size)
{
    const MknjTex *tex = &MKNJ_Tex[index];
    unsigned int n, column;
    u_long64 tex0, texture, clut;

    MKNJ_NameTexInfo.x = x;
    MKNJ_NameTexInfo.w = tex->width * size;
    MKNJ_NameTexInfo.y = y;
    n = tex->code;
    MKNJ_NameTexInfo.h = size;
    clut = gulClutData[NAME_ATLAS_PALETTE].address;
    texture = gulTexData[NAME_ATLAS_BUFFER].address;
    column = n % NAME_ATLAS_COLUMNS;
    MKNJ_NameTexInfo.u = column * NAME_CELL_SIZE;
    MKNJ_NameTexInfo.v = (unsigned int)tex->code / NAME_ATLAS_COLUMNS * NAME_CELL_SIZE;
    tex0 = SCE_GS_SET_TEX0(texture >> 6, 16, 20, 10, 10, 1, 0, clut >> 6, 2, 0, 0, 4);
    GSPRM_InitGourTexPacket(packet, tex0, &MKNJ_NameTexInfo, z, MKNJ_NameColor[color]);
}
#endif
