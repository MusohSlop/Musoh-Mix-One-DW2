#include "166_CoreShader.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
#endif

/* CVector with its inline assignment (sceVu0CopyVector), as the light loop uses it. */
struct SColor : CVector {
    SColor() {}
    SColor &operator=(const SColor &src)
    {
        sceVu0CopyVector(&x, (float *)&src.x);
        return *this;
    }
};

struct STriangleSet : CS::SNodeArraySet {
    STriangleSet *Init()
    {
        Reset();
        return this;
    }
};

u32 *CS::RenderTriangleScissor(u32 *p, CModelData::SPrimData *prim)
{
    SNodeArray nodeArray;
    CVector pos;
    u32 *data = prim->data;
    int count = data[1] & 0x7fff;
    u32 primReg = data[2] >> 15;
    /* The packet holds the UVs, colors, positions and normals one after the other. */
    u32 *cursor = data + 6;
    float (*uv)[2] = (float (*)[2])cursor;
    cursor = (u32 *)((char *)cursor + count * 8 + 4);
    u8 (*colors)[4] = (u8 (*)[4])cursor;
    cursor = (u32 *)((char *)cursor + count * 4 + 4);
    float (*xyz)[3] = (float (*)[3])cursor;
    float (*normals)[3] = xyz + count;
    float (*position)[3] = xyz;
    u32 clip = 0;
    int i, m;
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
            CVector color, normal;
            SColor t0, t1;
            STriangleSet set;
            /* FAKEMATCH: the set address kept in a local; the original likely passes &set. */
            SNodeArraySet *pset = &set;

            for (int k = i - 2; k <= i; k++) {
                int l, c;

                if (nodeArray.nodes[k].done != 0)
                    continue;
                nodeArray.nodes[k].done = 1;
                nodeArray.nodes[k].v.st[0] = uv[k][0];
                nodeArray.nodes[k].v.st[1] = uv[k][1];
                nodeArray.nodes[k].v.st[2] = 1.0f;
                color.Set(0.0f, 0.0f, 0.0f, 0.0f);
                normal.Set(normals[k][0], normals[k][1], normals[k][2], 0.0f);
                for (l = 0; l < 3; l++) {
                    float d = -sceVu0InnerProduct(&g_vecLightDir[l].x, &normal.x);

                    if (d < 0.0f)
                        d = 0.0f;
                    sceVu0ScaleVectorXYZ(&t0.x, &g_vecLightColor[l].x, d);
                    t1 = t0;
                    color += t1;
                }
                color += g_vecAmbient;
                float *light = &color.x;
                float *out = &t1.x;
                for (c = 0; c < 4; c++) {
                    if (1.0f < light[c])
                        out[c] = colors[k][c];
                    else
                        out[c] = colors[k][c] * light[c];
                }
                sceVu0CopyVector(nodeArray.nodes[k].v.color, &t1.x);
            }
            set.Init();
            /* FAKEMATCH: separate destination counter n (always m) and the m++ in the source index, for the
             * loop.c giv order; the original copies nodes i - 2 .. i. */
            int n = 0;
            for (m = 0; m < 3; n++) {
                const int sourceIndex = i + m++;
                set.arrays[0].nodes[n].v = nodeArray.nodes[sourceIndex - 2].v;
            }
            p = ScissorTriangle(p, primReg, pset);
        }
    }
    u32 size = prim->size;
    u32 *chunk = prim->data;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (dw2_scene_on())
        return dw2_scene_batch(p, chunk, size);     /* PC: the batch as a scene job */
#endif
    p[2] = 0;
    p[3] = 0;
    p[0] = size | 0x40000000;
    p[1] = (u32)chunk;
    return p + 4;
}
