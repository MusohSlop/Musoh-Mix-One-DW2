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
    float (*position)[3] = xyz;
    u32 clip = 0;
    int i, k, m;
    primReg = (primReg & 0x58) | 0x25;

    for (int init = 0; init < count; init++)
        nodeArray.nodes[init].done = 0;
    for (i = 0; i < count; i++, position++, clip <<= 6) {
        float (*clipMatrix)[4] = g_matL2C;
        float x = (*position)[0], y = (*position)[1], z = (*position)[2];
        pos.Set(x, y, z, 1.0f);
        const unsigned int flags = sceVu0ViewVolumeClip(nodeArray.nodes[i].v.pos, clipMatrix, &pos.x);
        clip |= flags & 0x3f;
        if (i < 2)
            continue;
        if ((clip & 0x3ffff) == 0)
            continue;
        if ((clip & 0x10410) == 0x10410 || (clip & 0x20820) == 0x20820
            || (clip & 0x1041) == 0x1041 || (clip & 0x2082) == 0x2082
            || (clip & 0x4104) == 0x4104 || (clip & 0x8208) == 0x8208)
            continue;
        {
            CVector color, normal, t0, t1;
            SNodeArraySet set;
            SNodeArraySet *pset;
            SNodeArraySet *pr;
            int kn;
            int k4;

            k = i - 2;
            pset = &set;
            pr = &set;
            for (; k <= i; k = kn) {
                int l, c;
                float zero;

                kn = k + 1;
                if (nodeArray.nodes[k].done != 0)
                    continue;
                nodeArray.nodes[k].v.st[0] = uv[k][0];
                nodeArray.nodes[k].done = 1;
                color.z = 0.0f;
                nodeArray.nodes[k].v.st[1] = uv[k][1];
                nodeArray.nodes[k].v.st[2] = 1.0f;
                color.x = 0.0f;
                color.y = 0.0f;
                color.w = 0.0f;
                CVector *pt = &t1;
                CVector *pn = &normal;
                normal.Set(normals[k][0], normals[k][1], normals[k][2], 0.0f);
                k4 = k << 2;
                zero = color.x;
                for (l = 0; l < 3; l++) {
                    float d = -sceVu0InnerProduct(&g_vecLightDir[l].x, &pn->x);

                    if (d < zero)
                        d = 0.0f;
                    sceVu0ScaleVectorXYZ(&t0.x, &g_vecLightColor[l].x, d);
                    sceVu0CopyVector(&t1.x, &t0.x);
                    color += *pt;
                }
                color += g_vecAmbient;
                float *light = &color.x;
                float *out = &pt->x;
                u8 *input = (u8 *)(k4 + (int)colors);
                for (c = 0; c < 4; c++) {
                    if (1.0f < *light)
                        *out = *input;
                    else
                        *out = *input * *light;
                    out++; input++; light++;
                }
                sceVu0CopyVector(nodeArray.nodes[k].v.color, &t1.x);
            }
            pr->Reset();
            SNodeArraySet *ps2 = &set;
            m = 0;
            SNode *destination = ps2->arrays[0].nodes;
            do {
                const int sourceIndex = i + m;
                ++m;
                destination->v = nodeArray.nodes[sourceIndex - 2].v;
                ++destination;
            } while (m < 3);
            p = ScissorTriangle(p, primReg, pset);
        }
    }
    u32 size = prim->size;
    u32 *chunk = prim->data;
    p[2] = 0;
    p[3] = 0;
    p[0] = size | 0x40000000;
    p[1] = (u32)chunk;
    return p + 4;
}
