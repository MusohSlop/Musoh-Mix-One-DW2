#include "ee_macros.h"
#include "039_shadow.h"

static __inline__ ShadowQuad *InitCommand(ShadowQuad *p, unsigned int value, unsigned int command)
{
    p->w[0] = value;
    p->w[1] = 0;
    p->w[2] = 0;
    p->w[3] = command;
    return p + 1;
}

void InitShadow(Shadow *shadow, float radius)
{
    ShadowPacket *packet;
    ShadowQuad *q;
    int i, j;

    shadow->radius = radius;
    for (packet = shadow->packets, i = 0; i < 2; i++, packet++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no VIF quadword or GIF tag (d2s_ref_shadow says the tag as a call and reads the ten vertices) */
#else
        packet->quad[0].w[0] = 0;
        packet->quad[0].w[1] = 0;
        packet->quad[0].w[2] = 0;
        packet->quad[0].w[3] = 0x50000015;
        packet->quad[1].d[0] = 0x2136c0000000800aULL;
        packet->quad[1].d[1] = 0x41;
#endif
        q = &packet->quad[2];
        q = InitCommand(q, 0, 0x60);
        q = InitCommand(q, 0, 0);
        q = &packet->quad[5];
        for (j = 0; j < 9; j++) {
            q[-1].w[0] = 0;
            q[-1].w[1] = 0;
            q[-1].w[2] = 0;
            q[-1].w[3] = 0;
            q[0].w[0] = 0;
            q[0].w[1] = 0;
            q[0].w[2] = 0;
            q[0].w[3] = 0;
            q += 2;
        }
    }
    shadow->points[0][0] = 0.0f;
    shadow->points[0][1] = 0.0f;
    shadow->points[0][2] = 0.0f;
    shadow->points[0][3] = 1.0f;
    for (j = 0; j < 9; j++) {
        float s, c, angle;

        angle = ((float)j * 360.0f * 0.125f) * 3.1415927410125732f / 180.0f;
        ee_vu0_sincos(angle, &s, &c);
        shadow->points[j + 1][0] = radius * c;
        shadow->points[j + 1][1] = 0.0f;
        shadow->points[j + 1][2] = radius * s;
        shadow->points[j + 1][3] = 1.0f;
    }
}
