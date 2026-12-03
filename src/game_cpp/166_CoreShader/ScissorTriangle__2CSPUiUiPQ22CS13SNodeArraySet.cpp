#include "166_CoreShader.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"     /* PC: the fans recorded into the opening's list */
#endif

union SGifQword {
    u64 d[2];
    u32 w[4];
};

u32 *CS::ScissorTriangle(u32 *p, u32 prim, SNodeArraySet *set)
{
    SNodeArray *active;
    SNodeArray *inactive;
    int i, j, k, next, nextPlane;

    active = set->active;
    inactive = set->inactive;
    active->count = 3;
    for (i = 0; i < g_scissorPlane.count; i = nextPlane) {
        SPlane *plane = g_scissorPlane.Get(i);
        float sign = 1.0f;
        int mask, axis;

        if (plane->direction & 0x10)
            sign = -1.0f;
        axis = plane->direction & 0xf;
        mask = plane->mask;
        nextPlane = i + 1;
        for (j = 0; j < active->count; j = next) {
            SNode tmp;
            int nextIndex = (j + 1) % active->count;
            SNode *a = &active->nodes[j];
            SNode *b = &active->nodes[nextIndex];
            int flag;

            flag = mask & ClipCheck(a, b);
            next = j + 1;

            if (flag == 0) {
                inactive->Push()->v = a->v;
            } else if (flag & 0x3f) {
                if (flag & 0xfc0)
                    continue;
                InterpolateNode(&tmp, a, b, sign, axis);
                inactive->Push()->v = a->v;
                inactive->Push()->v = tmp.v;
            } else {
                if (!(flag & 0xfc0))
                    continue;
                InterpolateNode(&tmp, a, b, sign, axis);
                inactive->Push()->v = tmp.v;
            }
        }
        int index = !set->index;
        set->index = index;
        SNodeArray *t = index ? &set->arrays[0] : &set->arrays[1];
        t->count = 0;
        inactive = set->inactive = t;
        active = set->active = &set->arrays[index];
    }
    if (active->count != 0) {
        CCamera *camera;
        float fogNear, fogScale;
        int qwc = active->count * 3 + 1;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: the fan recorded into the opening's list (port/include/dw2_draw2d.h): PRIM `prim`, per vertex ST (with Q),
           RGBAQ, XYZF2 */
        (void)qwc;
        d2_list_begin();
        d2_direct();
        d2_tag(1, prim);
#else
        p[1] = 0;
        p[0] = qwc | 0x10000000;
        p += 2;
        *p++ = 0x13000000;
        *p++ = qwc | 0x50000000;
        ((SGifQword *)p)->d[0] = (u64)active->count | ((u64)1 << 15) | ((u64)1 << 46) | ((u64)prim << 47) | ((u64)3 << 60);
        ((SGifQword *)p)->d[1] = 0x412;
        p += 4;
#endif
        camera = CSceneManager::m_pCamera;
        fogScale = camera->m_fFogScale;
        fogNear = camera->m_fFogNear;
        k = 0;
        if (k < active->count) {
            while (1) {
                float vec[4] __attribute__((aligned(16)));
                SNode *node = &active->nodes[k];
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                {
                    float st[4] __attribute__((aligned(16)));
                    int c[4] __attribute__((aligned(16))), x[4] __attribute__((aligned(16)));
                    sceVu0ScaleVector(st, node->v.st, q);
                    d2_st(st[0], st[1], st[2], 1);
                    sceVu0FTOI0Vector(c, node->v.color);
                    d2_p_rgba(c[0], c[1], c[2], c[3]);
                    sceVu0FTOI4Vector(x, vec);
                    d2_p_xyzf(x[0], x[1], x[2], x[3]);
                }
#else
                sceVu0ScaleVector((float *)p, node->v.st, q);
                p += 4;
                sceVu0FTOI0Vector((int *)p, node->v.color);
                p += 4;
                sceVu0FTOI4Vector((int *)p, vec);
                p += 4;
#endif
                if (++k >= active->count)
                    break;
            }
        }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        d2_tag_end();
        d2_list_end(p);
#endif
    }
    return p;
}
