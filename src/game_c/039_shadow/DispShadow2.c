#include "ee_macros.h"
#include "039_shadow.h"

void DispShadow2(float *pos, Shadow *shadow, float rot_x, float rot_y)
{
    ShadowMatrix work;
    ShadowVector center;
    void *pk = gVif1Packet + SHADOW_DBUF_ID * 32;
    ShadowPacket *packet = &shadow->packets[SHADOW_DBUF_ID];
    ShadowQuad *q;
    float depth, angle, radius, s, c;
    int fog, i;

    ee_copy16(center, pos);
    center[1] -= 5.0f;
    center[3] = 1.0f;
    ee_unit_matrix(work);
    ee_vu0_rot_matrix_x(work, work, rot_x);
    ee_vu0_rot_matrix_y(work, work, rot_y);
    sceVu0TransMatrix(work, work, center);
    sceVu0MulMatrix(work, GsWSMATRIX, work);
    fog = (unsigned int)(Fog_inf.base + Fog_inf.scale / work[3][3]);
    if (fog >= 256)
        fog = 255;
    else if (fog < 0)
        fog = 0;
    center[0] = 0.0f;
    center[1] = 0.0f;
    center[2] = 0.0f;
    center[3] = 1.0f;
    q = &packet->quad[3];
    sceVu0RotTransPers(q, work, center, 0);
    fog <<= 4;
    depth = work[3][3];
    q->w[3] = fog;
    if (depth < 200.0f)
        q->w[3] = fog | 0x8000;
    q = &packet->quad[4];
    for (i = 0; i < 9; i++) {
        q++;
        angle = ((float)i * 360.0f * 0.125f) * 3.1415927410125732f / 180.0f;
        if (ee_fabs_mask(angle) < 1.5707963705062866f)
            radius = 180.0f;
        else
            radius = 100.0f;
        ee_vu0_sincos(angle, &s, &c);
        center[2] = radius * s;
        center[0] = c * 50.0f;
        sceVu0RotTransPers(q, work, center, 0);
        depth = work[3][3];
        q->w[3] = fog;
        if (depth < 200.0f)
            q->w[3] = fog | 0x8000;
        q++;
    }
    sceVif1PkRef(pk, packet, 22, 0, 0, 0);
}
