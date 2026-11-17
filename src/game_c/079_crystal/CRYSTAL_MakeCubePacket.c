#include "ee_macros.h"
#include "247_libvu0.h"
#include "069_setprim.h"
/* crystal.c: CRYSTAL_MakeCubePacket - per face: lighting, screen projection and the
   GS packet (local->local transfer of the work buffer area + textured strip). */
typedef unsigned long long U64;
typedef unsigned int U128 __attribute__((mode(TI)));
typedef GsprmAD CubeAD;
typedef int CubeIVec[4] __attribute__((aligned(16)));
typedef float CubeFVec[4] __attribute__((aligned(16)));
typedef struct {
    U64 vif[2];                 /* 0x000 */
    U64 tag0[2];                /* 0x010 */
    CubeAD bitblt, transfer_position, transfer_size, transfer_direction;
    CubeAD tex0, texa, clamp, test;  /* 0x020–0x09f GS register writes */
    U64 tag1[2];                /* 0x0a0 */
    U128 color;                 /* 0x0b0 */
    struct { U128 st, xyz; } v[4];  /* 0x0c0 */
    U64 tag2[2];                /* 0x140 */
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
    float color[4] __attribute__((aligned(16)));
    int icolor[4] __attribute__((aligned(16)));
    CubeIVec spec = { 0x50, 0x50, 0x50, 0x80 };
    float bbox[4] __attribute__((aligned(16)));
    float scr[4][4] __attribute__((aligned(16)));
    float st[4][4] __attribute__((aligned(16)));
    int xyz[4][4] __attribute__((aligned(16)));
    int ibox[4] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));
    float base[4] __attribute__((aligned(16)));
    CubePacket *pkt;
    CubeAD *bitblt, *trxpos, *trxreg, *trxdir;
    CubeAD *tex0, *texa, *clamp, *test, *alpha;
    float bright, gloss, x, y;
    int face, v;
    int *vert;
    U64 work;

    base[0] = CrystalManage[index].color[0];
    base[1] = CrystalManage[index].color[1];
    base[2] = CrystalManage[index].color[2];
    base[3] = CrystalManage[index].color[3];
    for (face = 0; face < 6; face++) {
        pkt = &CrystalCubePkt[*(int *)0x70003ffc][index][face];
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
        vert = CrystalCubeFace[face];
        bitblt = &pkt->bitblt;
        trxpos = &pkt->transfer_position;
        trxreg = &pkt->transfer_size;
        trxdir = &pkt->transfer_direction;
        tex0 = &pkt->tex0;
        texa = &pkt->texa;
        clamp = &pkt->clamp;
        test = &pkt->test;
        alpha = &pkt->alpha;
        spec[3] = gloss * 255.0f;
        bbox[0] = 639.0f;
        bbox[1] = 215.0f;
        bbox[3] = 0.0f;
        bbox[2] = 0.0f;
        for (v = 0; v < 4; v++) {
            sceVu0ApplyMatrix(scr[v], CrystalLocalScrMatrixReal, CrystalCubeVert[*vert]);
            sceVu0ScaleVector(scr[v], scr[v], (1.0f / scr[v][3]));
            x = scr[v][0] - 2048.0f + 320.0f - normal[0] * 4.0f;
            y = scr[v][1] - 2048.0f + 108.0f - normal[1] * 4.0f;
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
            vert++;
        }
        sceVu0FTOI0Vector(ibox, bbox);
        if (ibox[0] <= 0)
            ibox[0] = 1;
        if (ibox[1] <= 0)
            ibox[1] = 1;
        if (ibox[2] >= 638)
            ibox[2] = 637;
        if (ibox[3] >= 214)
            ibox[3] = 213;
        /* The transfer and texture descriptors share the same work-buffer page. */
        work = (unsigned int)CrystalWorkBufferAddr;
        pkt->tag0[0] = 0x1000000000000008ULL;
        pkt->bitblt.data = 0x20a0000 | (frame ? 0x500 : 0) | (work << 32) |
                          ((U64)0x8280 << 42);
        pkt->tag0[1] = 14;
        bitblt->addr = 0x50;
        pkt->transfer_position.data = (U64)(ibox[0] - 1) | ((U64)(ibox[1] - 1) << 48) |
                          (((U64)(ibox[0] - 1) << 32) | ((U64)(ibox[1] - 1) << 16));
        trxpos->addr = 0x51;
        pkt->transfer_size.data = (U64)(ibox[2] - ibox[0] + 3) | ((U64)(ibox[3] - ibox[1] + 3) << 32);
        trxreg->addr = 0x52;
        pkt->transfer_direction.data = 2;
        trxdir->addr = 0x53;
        pkt->tex0.data = work | 0x28228000 | ((U64)0xc000 << 19);
        tex0->addr = 7;
        pkt->texa.data = 1;
        texa->addr = 0x3f;
        pkt->clamp.data = 0;
        clamp->addr = 9;
        pkt->test.data = 0x50000;
        test->addr = 0x48;
        pkt->tag1[0] = 0x910e400000008001ULL;
        pkt->tag1[1] = 0x424242421ULL;
        pkt->color = *(U128 *)icolor;
        pkt->v[0].st = *(U128 *)st[0];
        pkt->v[1].st = *(U128 *)st[1];
        pkt->v[0].xyz = *(U128 *)xyz[0];
        pkt->v[1].xyz = *(U128 *)xyz[1];
        pkt->tag2[0] = 0x6126400000008001ULL;
        pkt->alpha.data = 0x48;
        pkt->tag2[1] = 0x44441e;
        alpha->addr = 0x43;
        pkt->v[2].st = *(U128 *)st[2];
        pkt->v[3].st = *(U128 *)st[3];
        pkt->spec = *(U128 *)spec;
        pkt->xyz[0] = *(U128 *)xyz[0];
        pkt->xyz[1] = *(U128 *)xyz[1];
        pkt->xyz[2] = *(U128 *)xyz[2];
        pkt->v[2].xyz = *(U128 *)xyz[2];
        pkt->xyz[3] = *(U128 *)xyz[3];
        pkt->v[3].xyz = *(U128 *)xyz[3];
    }
}
