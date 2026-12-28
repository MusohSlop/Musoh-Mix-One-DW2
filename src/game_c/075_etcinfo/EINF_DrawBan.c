#include "ee_macros.h"
#include "075_etcinfo.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#include "dw2_wide_clip.h"
#endif

static __inline__ float project_fog_vertex(int *screen, float world[4][4], float *position, float zero)
{
    EVec4 vertex;
    float q;
    sceVu0ApplyMatrix(vertex, world, position);
    q = 1.0f / vertex[3];
    sceVu0ScaleVector(vertex, vertex, q);
    vertex[3] = Fog_inf.f[4] + Fog_inf.f[5] * q;
    if (vertex[3] > 255.0f)
        vertex[3] = 255.0f;
    else if (vertex[3] < zero)
        vertex[3] = zero;
    vertex[2] *= 0.0625f;
    vertex[3] *= 0.0625f;
    sceVu0FTOI4Vector(screen, vertex);
    return q;
}

void EINF_DrawBan(void)
{
    EVec4 axis, position;
    int screen[4] __attribute__((aligned(16)));
    int corner0[4] __attribute__((aligned(16)));
    int corner1[4] __attribute__((aligned(16)));
    float rotation[4][4] __attribute__((aligned(16)));
    float local[4][4] __attribute__((aligned(16)));
    float world[4][4] __attribute__((aligned(16)));
    int tex[4] __attribute__((aligned(16)));
    BanManager *man = &EInf_BanMan;
    BanPacket *packet = &EInf_BanPkt[EINF_DBUF_ID];
    BanSprite *sprite;
    int alpha, frame, offset0, offset1;
    float zero, ax, ay;
    u_long64 tex0;

    if (man->active == 0)
        return;
    GetViewRot(position);
    ax = position[0];
    ay = position[1];
    axis[1] = ay;
    axis[0] = ax;
    axis[2] = 0.0f;
    axis[3] = 1.0f;
    ee_unit_matrix(rotation);
    zero = axis[2];
    ee_vu0_rot_matrix_z(rotation, rotation, zero);
    ee_vu0_rot_matrix_x(rotation, rotation, ax);
    ee_vu0_rot_matrix_y(rotation, rotation, ay);
    alpha = man->timer > 15 ? 64 : man->timer * 4;
    frame = (man->frame & 31) >> 1;
    if (frame >= 9)
        frame = 16 - frame;
    position[0] = man->position[0];
    position[1] = man->position[1];
    position[2] = man->position[2];
    position[3] = man->position[3];
    sceVu0TransMatrix(local, rotation, position);
    sceVu0MulMatrix(world, GsWSMATRIX, local);
    if (sceVu0ClipAll(GSPRM_ClipMinv, GSPRM_ClipMaxv, GsWSMATRIX, position, 1))
        return;
    project_fog_vertex(screen, world, EInf_BanVert, zero);

    corner0[0] = screen[0] - 384;
    corner1[0] = screen[0] + 384;
    corner0[1] = screen[1] - 768 / gResV_div;
    sprite = &packet->sprite[0];
    sprite->x0 = corner0[0];
    corner1[1] = screen[1];
    sprite->y0 = corner0[1];
    sprite->z0 = screen[2];
    sprite->x1 = corner1[0];
    sprite->y1 = corner1[1];
    sprite->rgbaq = EINF_GS_RGBAQ(0x80, 0x80, 0x80, alpha, 1);
    sprite->z1 = screen[2];
    if (man->type == 0) {
        tex0 = (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[131].words[0] >> 6) << 37);
        tex[0] = 736;
        tex[1] = 208;
        tex[2] = 768;
        tex[3] = 240;
    } else {
        tex0 = (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[133].words[0] >> 6) << 37);
        tex[0] = 736;
        tex[1] = 128;
        tex[2] = 768;
        tex[3] = 160;
    }
    sprite->tex0 = tex0;
    sprite->u0 = tex[0] << 4;
    sprite->v0 = tex[1] << 4;
    sprite->u1 = tex[2] << 4;
    sprite->v1 = tex[3] << 4;
    sprite->clamp = EINF_GS_CLAMP(2, 2, tex[0], tex[2] - 1, tex[1], tex[3] - 1);

    corner0[0] = screen[0] - 128;
    corner1[0] = screen[0] + 128;
    offset0 = (frame << 4) / gResV_div;
    corner0[1] = screen[1] + offset0;
    sprite = &packet->sprite[1];
    offset1 = ((frame + 16) << 4) / gResV_div;
    sprite->x0 = corner0[0];
    sprite->y0 = corner0[1];
    corner1[1] = screen[1] + offset1;
    sprite->z0 = screen[2];
    sprite->x1 = corner1[0];
    sprite->y1 = corner1[1];
    sprite->z1 = screen[2];
    sprite->rgbaq = EINF_GS_RGBAQ(0x80, 0x80, 0x80, alpha, 1);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* the banner as the renderer's draws: two sprites */
        d2_open(packet, 27);
        d2s_sprite(&packet->sprite[0]);
        d2s_sprite(&packet->sprite[1]);
        d2_close(gVif1Packet[EINF_DBUF_ID]);
    }
#else
    sceVif1PkRef(gVif1Packet[EINF_DBUF_ID], packet, 27, 0, 0, 0);
#endif
}
