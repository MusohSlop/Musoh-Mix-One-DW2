#include "ee_macros.h"
#include "029_effect.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif

struct SheetReg { u32 vif[4]; u64 tag[2]; u64 data, address; };
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the sheet (029_effect.h): the list node's pointers named, the data 16-aligned at 0x20 on x86-64 */
typedef struct SheetInfo { unsigned char prefix[8]; void *dw2_next, *dw2_prev; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_prefix10[0x1b0]; float st[4][2]; } SheetInfo;
#else
typedef struct SheetInfo { unsigned char prefix[0x1c0]; float st[4][2]; } SheetInfo;
#endif
static __inline__ void vertex_stq(SheetInfo *sheet, SheetVertexList *p, int n, float q)
{
    p->vertex[n].s = sheet->st[n][0] * q;
    p->vertex[n].t = sheet->st[n][1] * q;
    p->vertex[n].q = q;
}

void draw_sheet2D(Sheet *sheet, int index)
{
    int iv[4] __attribute__((aligned(16)));
    sceVu0FVECTOR v;
    sceVu0FMATRIX matrix;
    sceVif1Packet *pk;
    SheetPacket *packet;
    SheetVertexList *body;
    int i;
    u32 size;
    u64 colorMask;

    pk = &gVif1Packet[index];
    packet = &sheet->packet[index];
    body = &packet->body;
    ee_unit_matrix(matrix);
    ee_vu0_rot_matrix_z(matrix, matrix, sheet->rotation.v[2]);
    colorMask = 0xffffff;
    for (i = 0; i < 4; i++) {
        sceVu0ApplyMatrix(v, matrix, sheet->corner[i]);
        v[1] *= 0.5f;
        ee_vadd_xyzw(v, &sheet->position, v);
        sceVu0FTOI4Vector(iv, v);
        body->vertex[i].x = iv[0];
        body->vertex[i].y = iv[1];
        body->vertex[i].z = 0xff00ffff;
        if (sheet->state[3] < 256) {
            body->vertex[0].color = (body->vertex[0].color & colorMask) | (((u32)sheet->state[3] << 24) & 0xff000000);
            body->vertex[0].q = 1.0f;
        }
        vertex_stq((SheetInfo *)sheet, body, i, 1.0f);
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    switch (sheet->state[0]) {
    case 1:
        d2s_ref_env(pk, SheetAlphaADD1, 4);
        break;
    case 2:
        d2s_ref_env(pk, SheetAlphaADD2, 4);
        break;
    case 3:
        d2s_ref_env(pk, SheetAlphaSUB, 4);
        break;
    case 0:
        d2s_ref_env(pk, SheetAlphaOff, 4);
        break;
    }
    size = sizeof(struct SheetReg) / sizeof(u128);
    if (sheet->state[0] == 0) {
        d2s_ref_env(pk, TestRegNoAlpha, 1);
    } else {
        d2s_ref_env(pk, TestReg, 1);
    }
    switch (sheet->state[1]) {
    case 0:
        d2s_ref_env(pk, EffDimxReg, 1);
        break;
    case 1:
        d2s_ref_env(pk, EffDimxRegD, 1);
        break;
    case 2:
    default:
        ((struct SheetReg *)RetDimxReg)->data = gDither[index];
        d2s_ref_env(pk, RetDimxReg, 1);
        break;
    }
    colorMask = 0;
    switch (sheet->state[4]) {
    case 0:
    default:
        d2s_ref_env(pk, Tex1RegOn, 1);
        break;
    case 1:
        d2s_ref_env(pk, Tex1RegOff, 1);
        break;
    }
    d2s_ref_env(pk, &sheet->clamp, 1)   /* (colorMask is 0 here) */;
    d2s_ref_sheet(pk, packet);
#else
    switch (sheet->state[0]) {
    case 1:
        sceVif1PkRef(pk, SheetAlphaADD1, sizeof(SheetAlphaADD1) / sizeof(u128), 0, 0, 0);
        break;
    case 2:
        sceVif1PkRef(pk, SheetAlphaADD2, sizeof(SheetAlphaADD2) / sizeof(u128), 0, 0, 0);
        break;
    case 3:
        sceVif1PkRef(pk, SheetAlphaSUB, sizeof(SheetAlphaSUB) / sizeof(u128), 0, 0, 0);
        break;
    case 0:
        sceVif1PkRef(pk, SheetAlphaOff, sizeof(SheetAlphaOff) / sizeof(u128), 0, 0, 0);
        break;
    }
    size = sizeof(struct SheetReg) / sizeof(u128);
    if (sheet->state[0] == 0) {
        sceVif1PkRef(pk, TestRegNoAlpha, size, 0, 0, 0);
    } else {
        sceVif1PkRef(pk, TestReg, size, 0, 0, 0);
    }
    switch (sheet->state[1]) {
    case 0:
        sceVif1PkRef(pk, EffDimxReg, size, 0, 0, 0);
        break;
    case 1:
        sceVif1PkRef(pk, EffDimxRegD, size, 0, 0, 0);
        break;
    case 2:
    default:
        ((struct SheetReg *)RetDimxReg)->data = gDither[index];
        sceVif1PkRef(pk, RetDimxReg, size, 0, 0, 0);
        break;
    }
    colorMask = 0;
    switch (sheet->state[4]) {
    case 0:
    default:
        sceVif1PkRef(pk, Tex1RegOn, size, 0, 0, 0);
        break;
    case 1:
        sceVif1PkRef(pk, Tex1RegOff, size, 0, 0, 0);
        break;
    }
    sceVif1PkRef(pk, &sheet->clamp, size, colorMask, 0, 0);
    sceVif1PkRef(pk, packet, sizeof(*packet) / sizeof(u128), 0, 0, 0);
#endif
}
