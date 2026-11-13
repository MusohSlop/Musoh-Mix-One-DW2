#include "166_CoreShader.h"

u32 *CS::RenderTriangleScissor(u32 *p, CModelData::SPrimData *prim)
{
    SNode nodes[66];
    float pos[4];
    u32 *data = prim->data;
    float (*uv)[2] = (float (*)[2])(data + 6);
    int count = data[1] & 0x7fff;
    u32 primReg = ((data[2] >> 15) & 0x58) | 0x25;
    u8 (*colors)[4] = (u8 (*)[4])((char *)uv + count * 8 + 4);
    float (*xyz)[3] = (float (*)[3])((char *)colors + count * 4 + 4);
    float (*normals)[3] = xyz + count;
    u32 clip = 0;
    int i, k, m;

    for (i = 0; i < count; i++)
        nodes[i].done = 0;
    for (i = 0; i < count; i++) {
        pos[0] = (*xyz)[0];
        pos[1] = (*xyz)[1];
        pos[2] = (*xyz)[2];
        xyz++;
        pos[3] = 1.0f;
        clip |= sceVu0ViewVolumeClip(nodes[i].v.pos, g_matL2C, pos) & 0x3f;
        if (i < 2)
            goto next;
        if ((clip & 0x3ffff) == 0)
            goto next;
        if ((clip & 0x10410) == 0x10410 || (clip & 0x20820) == 0x20820
            || (clip & 0x1041) == 0x1041 || (clip & 0x2082) == 0x2082
            || (clip & 0x4104) == 0x4104 || (clip & 0x8208) == 0x8208)
            goto next;
        {
            CVector color, normal, t0, t1;
            SNodeArraySet set;

            for (k = i - 2; k <= i; k++) {
                SNode *n = &nodes[k];
                int l, c;
                float zero;

                if (n->done != 0)
                    continue;
                n->v.st[0] = uv[k][0];
                n->done = 1;
                n->v.st[1] = uv[k][1];
                n->v.st[2] = 1.0f;
                color.x = 0.0f;
                color.y = 0.0f;
                color.z = 0.0f;
                color.w = 0.0f;
                normal.x = normals[k][0];
                normal.y = normals[k][1];
                normal.z = normals[k][2];
                normal.w = 0.0f;
                zero = color.x;
                for (l = 0; l < 3; l++) {
                    float d = -sceVu0InnerProduct(&g_vecLightDir[l].x, &normal.x);

                    if (d < zero)
                        d = 0.0f;
                    sceVu0ScaleVectorXYZ(&t0.x, &g_vecLightColor[l].x, d);
                    sceVu0CopyVector(&t1.x, &t0.x);
                    color += t1;
                }
                color += g_vecAmbient;
                for (c = 0; c < 4; c++) {
                    if (1.0f < (&color.x)[c])
                        (&t1.x)[c] = colors[k][c];
                    else
                        (&t1.x)[c] = colors[k][c] * (&color.x)[c];
                }
                sceVu0CopyVector(n->v.color, &t1.x);
            }
            set.Reset();
            for (m = 0; m < 3; m++)
                set.arrays[0].nodes[m].v = nodes[i - 2 + m].v;
            p = ScissorTriangle(p, primReg, &set);
        }
    next:
        clip <<= 6;
    }
    p[2] = 0;
    p[0] = prim->size | 0x40000000;
    p[1] = (u32)prim->data;
    p[3] = 0;
    return p + 4;
}
