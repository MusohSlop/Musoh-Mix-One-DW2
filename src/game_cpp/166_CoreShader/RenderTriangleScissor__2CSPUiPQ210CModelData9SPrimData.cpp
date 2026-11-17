#include "166_CoreShader.h"

u32 *CS::RenderTriangleScissor(u32 *p, CModelData::SPrimData *prim)
{
    SNodeArray nodeArray;
    CVector pos;
    u32 *data = prim->data;
    int count = data[1] & 0x7fff;
    u32 primReg = data[2] >> 15;
    float (*uv)[2] = (float (*)[2])(data + 6);
    u8 (*colors)[4] = (u8 (*)[4])((char *)uv + count * 8 + 4);
    float (*xyz)[3] = (float (*)[3])((char *)colors + count * 4 + 4);
    float (*normals)[3] = xyz + count;
    u32 clip = 0;
    int i, k, m;
    primReg = (primReg & 0x58) | 0x25;

    for (int init = 0; init < count; init++)
        nodeArray.nodes[init].done = 0;
    for (i = 0; i < count; i++) {
        float x = (*xyz)[0], y = (*xyz)[1], z = (*xyz)[2];
        pos.Set(x, y, z, 1.0f);
        xyz++;
        clip |= sceVu0ViewVolumeClip(nodeArray.nodes[i].v.pos, g_matL2C, &pos.x) & 0x3f;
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
                int l, c;
                float zero;

                if (nodeArray.nodes[k].done != 0)
                    continue;
                nodeArray.nodes[k].v.st[0] = uv[k][0];
                nodeArray.nodes[k].done = 1;
                nodeArray.nodes[k].v.st[1] = uv[k][1];
                nodeArray.nodes[k].v.st[2] = 1.0f;
                color.x = 0.0f;
                color.y = 0.0f;
                color.z = 0.0f;
                color.w = 0.0f;
                normal.Set(normals[k][0], normals[k][1], normals[k][2], 0.0f);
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
                float *light = &color.x;
                float *out = &t1.x;
                u8 *input = colors[k];
                for (c = 0; c < 4; c++) {
                    if (1.0f < *light)
                        *out = *input;
                    else
                        *out = *input * *light;
                    out++; input++; light++;
                }
                sceVu0CopyVector(nodeArray.nodes[k].v.color, &t1.x);
            }
            set.Reset();
            for (m = 0; m < 3; m++)
                set.arrays[0].nodes[m].v = nodeArray.nodes[i + m - 2].v;
            p = ScissorTriangle(p, primReg, &set);
        }
    next:
        clip <<= 6;
    }
    u32 size = prim->size;
    u32 *chunk = prim->data;
    p[2] = 0;
    p[0] = size | 0x40000000;
    p[1] = (u32)chunk;
    p[3] = 0;
    return p + 4;
}
