#include "frame_parity.h"
#include "ee_macros.h"
#include "247_libvu0.h"
#include "069_setprim.h"
#include "region.h"

/* the screen-space bottom clamp and y centre: Europe's PAL frame is 40 lines taller */
#if DW2_REGION >= DW2_REGION_EU
#define CUBE_Y_MAX 255.0f
#define CUBE_Y_CENTER 128.0f
#define CUBE_Y_LIMIT 254
#else
#define CUBE_Y_MAX 215.0f
#define CUBE_Y_CENTER 108.0f
#define CUBE_Y_LIMIT 214
#endif
/* crystal.c: CRYSTAL_MakeCubePacket - per face: lighting, screen projection and the
   GS packet (local->local transfer of the work buffer area + textured strip). */
typedef unsigned long long U64;
typedef unsigned int U128 __attribute__((mode(TI)));

/* The source and work pages both use PSMCT16 and a 640-pixel buffer stride. */
enum {
    CrystalPsmct16 = 2,
    CrystalGsStride = 640 / 64,
    CrystalTextureWidth = 10,
    CrystalTextureHeight = 8,
    CrystalAlternateFrameBase = 0x500,
    GsTrxdirLocalToLocal = 2
};

#define CrystalSourceLayout \
    (((U64)CrystalGsStride << 16) | ((U64)CrystalPsmct16 << 24))
#define CrystalDestinationLayout \
    (((U64)CrystalGsStride << 48) | ((U64)CrystalPsmct16 << 56))
#define CrystalTex0WidthFormat \
    (((U64)CrystalGsStride << 14) | ((U64)CrystalPsmct16 << 20) | ((U64)CrystalTextureWidth << 26))
#define CrystalTex0HeightColor \
    (((U64)CrystalTextureHeight << 30) | (1ULL << 34))

typedef struct {
    U64 control, registers;
} CubeGifTag;

enum {
    CubeVertexCount = 4,
    GsTriangleStrip = 4,
    GsGouraud = 1 << 3,
    GsTexture = 1 << 4,
    GsAlphaBlend = 1 << 6,
    GsContext2 = 1 << 9,
    GifRgbaq = 1,
    GifStq = 2,
    GifXyzf2 = 4,
    GifAd = 14
};

static const U64 CubeTransferTag = 8ULL | (1ULL << 60);
static const U64 CubeTextureTag = 1ULL | (1ULL << 15) | (1ULL << 46) |
    ((U64)(GsTriangleStrip | GsGouraud | GsTexture | GsContext2) << 47) |
    ((U64)(1 + 2 * CubeVertexCount) << 60);
static const U64 CubeTextureRegisters = GifRgbaq |
    ((U64)GifStq << 4) | ((U64)GifXyzf2 << 8) |
    ((U64)GifStq << 12) | ((U64)GifXyzf2 << 16) |
    ((U64)GifStq << 20) | ((U64)GifXyzf2 << 24) |
    ((U64)GifStq << 28) | ((U64)GifXyzf2 << 32);
static const U64 CubeSpecularTag = 1ULL | (1ULL << 15) | (1ULL << 46) |
    ((U64)(GsTriangleStrip | GsGouraud | GsAlphaBlend | GsContext2) << 47) |
    ((U64)(2 + CubeVertexCount) << 60);
static const U64 CubeSpecularRegisters = GifAd | (GifRgbaq << 4) |
    (GifXyzf2 << 8) | (GifXyzf2 << 12) | (GifXyzf2 << 16) | (GifXyzf2 << 20);

typedef GsprmAD CubeAD;
typedef int CubeIVec[4] __attribute__((aligned(16)));
typedef float CubeFVec[4] __attribute__((aligned(16)));
typedef struct {
    U64 vif[2];                 /* 0x000 */
    CubeGifTag transfer_tag;                /* 0x010 */
    CubeAD bitblt, transfer_position, transfer_size, transfer_direction;
    CubeAD tex0, texa, clamp, test;  /* 0x020–0x09f GS register writes */
    CubeGifTag texture_tag;                /* 0x0a0 */
    U128 color;                 /* 0x0b0 */
    struct { U128 st, xyz; } v[4];  /* 0x0c0 */
    CubeGifTag specular_tag;                /* 0x140 */
    CubeAD alpha;               /* 0x150 */
    U128 spec;                  /* 0x160 */
    U128 xyz[4];                /* 0x170 */
} CubePacket;                   /* 0x1b0 */

typedef struct { int active, pad[3]; float position[4], rotation[4], color[4]; } CubeManager;
extern CubeManager CrystalManage[3];
extern CubePacket CrystalCubePkt[2][3][6];
extern float CrystalNormals[6][4] __attribute__((aligned(16)));
extern float CrystalCubeVert[8][4] __attribute__((aligned(16)));
extern int CrystalCubeFace[6][4];
extern float CrystalEyeDir[4], CrystalReflectDir[4];
extern float CrystalLocalRotMatrix[4][4], CrystalLocalScrMatrixReal[4][4];
extern void *CrystalWorkBufferAddr;

void CRYSTAL_MakeCubePacket(int frame, int index)
{
    int face;
    CubeAD *tex0;
    float color[4] __attribute__((aligned(16)));
    int icolor[4] __attribute__((aligned(16)));
    CubeIVec spec = { 0x50, 0x50, 0x50, 0x80 };
    float bbox[4] __attribute__((aligned(16)));
    float bright;
    int source_page;
    float scr[4][4] __attribute__((aligned(16)));
    CubeAD *clamp;
    float st[4][4] __attribute__((aligned(16)));
    CubeAD *texa;
    CubeAD *trxreg;
    CubePacket *pkt;
    int xyz[4][4] __attribute__((aligned(16)));
    float gloss;
    int ibox[4] __attribute__((aligned(16)));
    float x;
    CubeAD *test;
    int v;
    CubeAD *trxdir;
    int work_page;
    CubeAD *bitblt;
    CubeAD *trxpos;
    float normal[4] __attribute__((aligned(16)));
    CubeAD *alpha;
    float base[4] __attribute__((aligned(16)));
    float y;

    base[0] = CrystalManage[index].color[0];
    base[1] = CrystalManage[index].color[1];
    base[2] = CrystalManage[index].color[2];
    base[3] = CrystalManage[index].color[3];
    for (face = 0; face < 6; face++) {
        pkt = &CrystalCubePkt[DW2_FRAME_PARITY][index][face];
        sceVu0ApplyMatrix(normal, CrystalLocalRotMatrix, CrystalNormals[face]);
        bright = ee_vdot3(normal, CrystalEyeDir);
        if (bright < 0.5f)
            bright = 0.5f;
        if (bright > 1.0f)
            bright = 1.0f;
        sceVu0ScaleVector(color, base, bright);
        gloss = ee_vdot3(normal, CrystalReflectDir);
        gloss = gloss * (gloss * gloss * gloss * gloss);
        if (gloss < 0.0f)
            gloss = 0.0f;
        sceVu0FTOI0Vector(icolor, color);
        spec[3] = gloss * 255.0f;
        bitblt = &pkt->bitblt;
        bbox[0] = 639.0f;
        trxpos = &pkt->transfer_position;
        trxreg = &pkt->transfer_size;
        bbox[1] = CUBE_Y_MAX;
        bbox[2] = 0.0f;
        bbox[3] = 0.0f;
        for (v = 0; v < 4; v++) {
            sceVu0ApplyMatrix(scr[v], CrystalLocalScrMatrixReal, CrystalCubeVert[CrystalCubeFace[face][v]]);
            sceVu0ScaleVector(scr[v], scr[v], (1.0f / scr[v][3]));
            x = scr[v][0] - 2048.0f + 320.0f - normal[0] * 4.0f;
            y = scr[v][1] - 2048.0f + CUBE_Y_CENTER - normal[1] * 4.0f;
            if (frame == 0)
                y -= 0.5f;
            if (x < bbox[0])
                bbox[0] = x;
            if (y < bbox[1])
                bbox[1] = y;
            if (bbox[2] < x)
                bbox[2] = x;
            if (bbox[3] < y)
                bbox[3] = y;
            st[v][2] = 1.0f;
            st[v][0] = x * (1.0f / 1024.0f);
            st[v][1] = y * (1.0f / 256.0f);
            sceVu0FTOI4Vector(xyz[v], scr[v]);
            /* FAKEMATCH: the original's spill slots follow gcse PRE reaching registers for these six A+D
               pointers; setting them inside the vertex loop (loop-invariant, re-set each pass) recreates that order. */
            trxdir = &pkt->transfer_direction;
            tex0 = &pkt->tex0;
            texa = &pkt->texa;
            clamp = &pkt->clamp;
            test = &pkt->test;
            alpha = &pkt->alpha;
        }
        sceVu0FTOI0Vector(ibox, bbox);
        if (ibox[0] <= 0)
            ibox[0] = 1;
        if (ibox[1] <= 0)
            ibox[1] = 1;
        if (ibox[2] >= 638)
            ibox[2] = 637;
        if (ibox[3] >= CUBE_Y_LIMIT)
            ibox[3] = CUBE_Y_LIMIT - 1;
        /* Select the source frame page before setting up the copy to the work page. */
        source_page = frame ? CrystalAlternateFrameBase : 0;
        /* The signed work-page word feeds both BITBLTBUF and TEX0. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        work_page = (int)(__INTPTR_TYPE__)CrystalWorkBufferAddr;   /* a GS page number kept in a pointer word */
#else
        work_page = (int)CrystalWorkBufferAddr;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no GIF tag (CRYSTAL_RecordCube says the tags as calls) */
#else
        pkt->transfer_tag.control = CubeTransferTag;
#endif
        pkt->bitblt.data = CrystalSourceLayout | source_page |
                           ((U64)work_page << 32) | CrystalDestinationLayout;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no GIF tag (CRYSTAL_RecordCube says the tags as calls) */
#else
        pkt->transfer_tag.registers = GifAd;
#endif
        bitblt->addr = 0x50;
        {
            int x = ibox[0] - 1, y = ibox[1] - 1;
            pkt->transfer_position.data = (U64)x | ((U64)y << 16) | ((U64)x << 32) | ((U64)y << 48);
        }
        trxpos->addr = 0x51;
        pkt->transfer_size.data = (U64)(ibox[2] - ibox[0] + 3) | ((U64)(ibox[3] - ibox[1] + 3) << 32);
        trxreg->addr = 0x52;
        pkt->transfer_direction.data = GsTrxdirLocalToLocal;
        trxdir->addr = 0x53;
        {
            int texture_page = work_page | (int)CrystalTex0WidthFormat;
            pkt->tex0.data = (U64)texture_page | CrystalTex0HeightColor;
        }
        tex0->addr = 7;
        pkt->texa.data = 1;
        texa->addr = 0x3f;
        pkt->clamp.data = 0;
        clamp->addr = 9;
        pkt->test.data = 0x50000;
        test->addr = 0x48;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no GIF tag (CRYSTAL_RecordCube says the tags as calls) */
#else
        pkt->texture_tag.control = CubeTextureTag;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no GIF tag (CRYSTAL_RecordCube says the tags as calls) */
#else
        pkt->texture_tag.registers = CubeTextureRegisters;
#endif
        pkt->v[0].xyz = *(U128 *)xyz[0];
        pkt->color = *(U128 *)icolor;
        pkt->v[0].st = *(U128 *)st[0];
        pkt->v[1].st = *(U128 *)st[1];
        pkt->v[1].xyz = *(U128 *)xyz[1];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no GIF tag (CRYSTAL_RecordCube says the tags as calls) */
#else
        pkt->specular_tag.control = CubeSpecularTag;
#endif
        pkt->alpha.data = 0x48;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no GIF tag (CRYSTAL_RecordCube says the tags as calls) */
#else
        pkt->specular_tag.registers = CubeSpecularRegisters;
#endif
        pkt->v[2].st = *(U128 *)st[2];
        alpha->addr = 0x43;
        pkt->v[2].xyz = *(U128 *)xyz[2];
        pkt->v[3].st = *(U128 *)st[3];
        pkt->spec = *(U128 *)spec;
        pkt->xyz[0] = *(U128 *)xyz[0];
        pkt->xyz[1] = *(U128 *)xyz[1];
        pkt->xyz[2] = *(U128 *)xyz[2];
        pkt->v[3].xyz = *(U128 *)xyz[3];
        pkt->xyz[3] = *(U128 *)xyz[3];
    }
}

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: a face's packet as the renderer's draws, in the order of its words (port/include/dw2_draw2d.h;
   docs/pc_port/native/layouts/menus.md): the eight state words (the local copy of the picture under the face, the
   texture set-up), the textured strip (packed: RGBAQ, then STQ and XYZF2 of four corners), the highlight (ALPHA_2,
   RGBAQ, four XYZF2). CRYSTAL_Draw records it where the PS2 referenced it. */
#include "dw2_draw2d.h"
void CRYSTAL_RecordCube(void *pk, void *face)
{
    CubePacket *pkt = (CubePacket *)face;
    int v;
    d2_open(pkt, sizeof(CubePacket) / 16);
    d2_tag(0, 0);
    d2_ads(&pkt->bitblt.data, 8);
    d2_tag_end();
    d2_tag(1, CubeTextureTag >> 47 & 0x7ff);
    d2_rgba_packed((const unsigned int *)&pkt->color);
    for (v = 0; v < 4; v++) {
        const float *st = (const float *)&pkt->v[v].st;
        d2_st(st[0], st[1], st[2], 1);
        d2_xyz_packed(4, (const unsigned int *)&pkt->v[v].xyz);
    }
    d2_tag_end();
    d2_tag(1, CubeSpecularTag >> 47 & 0x7ff);
    d2_ad((int)(pkt->alpha.addr & 0xff), pkt->alpha.data);
    d2_rgba_packed((const unsigned int *)&pkt->spec);
    for (v = 0; v < 4; v++)
        d2_xyz_packed(4, (const unsigned int *)&pkt->xyz[v]);
    d2_tag_end();
    d2_close(pk);
}
#endif
