#include "166_CoreShader.h"

u32 *CS::ScissorTriangle(u32 *p, u32 prim, SNodeArraySet *set)
{
    SNodeArray *active;
    SNodeArray *inactive;
    int i, j, next, nextPlane;

    active = set->active;
    active->count = 3;
    inactive = set->inactive;
    for (i = 0; i < g_scissorPlane.count; i = nextPlane) {
        SPlane *plane = g_scissorPlane.Get(i);
        float sign = 1.0f;
        int mask, axis;

        if (plane->direction & 0x10)
            sign = -1.0f;
        nextPlane = i + 1;
        mask = plane->mask;
        axis = plane->direction & 0xf;
        for (j = 0; j < active->count; j = next) {
            SNode tmp;
            int nextIndex = (j + 1) % active->count;
            SNode *a = &active->nodes[j];
            SNode *b = &active->nodes[nextIndex];
            int flag;

            next = j + 1;
            flag = mask & ClipCheck(a, b);

            if (flag == 0) {
                inactive->Push()->v = a->v;
            } else {
                if (flag & 0x3f) {
                    if (flag & 0xfc0)
                        continue;
                    InterpolateNode(&tmp, a, b, sign, axis);
                    inactive->Push()->v = a->v;
                } else {
                    if (!(flag & 0xfc0))
                        continue;
                    InterpolateNode(&tmp, a, b, sign, axis);
                }
                inactive->Push()->v = tmp.v;
            }
        }
        set->index = !set->index;
        inactive = set->index ? &set->arrays[0] : &set->arrays[1];
        inactive->count = 0;
        set->inactive = inactive;
        active = &set->arrays[set->index];
        set->active = active;
    }
    if (active->count != 0) {
        CCamera *camera;
        float fogNear, fogScale;
        int qwc = active->count * 3 + 1;

        p[1] = 0;
        p[0] = qwc | 0x10000000;
        p += 2;
        *p++ = 0x13000000;
        *p++ = qwc | 0x50000000;
        ((u64 *)p)[0] = (u64)active->count | ((u64)1 << 15) | ((u64)1 << 46) | ((u64)prim << 47) | ((u64)3 << 60);
        ((u64 *)p)[1] = 0x412;
        p += 4;
        camera = CSceneManager::m_pCamera;
        fogScale = camera->m_fFogScale;
        fogNear = camera->m_fFogNear;
        u32 colorAddress = (u32)p + 4 * sizeof(*p);
        for (i = 0; i < active->count; ) {
            float vec[4] __attribute__((aligned(16)));
            SNode *node = &active->nodes[i];
            float q = 1.0f / node->v.pos[3];
            float z, fog;

            sceVu0ScaleVector(vec, node->v.pos, q);
            z = vec[2];
            sceVu0ApplyMatrix(vec, CSceneManager::m_pCamera->m_matW2S, vec);
            fog = 255.0f - fogScale * (z - fogNear);
            vec[3] = fog;
            if (fog < g_fEpsilon)
                vec[3] = 0.0f;
            else if (255.0f < fog)
                vec[3] = 255.0f;
            sceVu0ScaleVector((float *)p, node->v.st, q);
            p += 12;
            ++i;
            sceVu0FTOI0Vector((int *)colorAddress, node->v.color);
            sceVu0FTOI4Vector((int *)(colorAddress + 4 * sizeof(*p)), vec);
            colorAddress += 12 * sizeof(*p);
        }
    }
    return p;
}
