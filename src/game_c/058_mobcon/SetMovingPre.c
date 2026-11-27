#include "region.h"
/* SLES_500.57 runs at 50 Hz: frame counts 5/6, per-frame steps 6/5 */
#if DW2_REGION >= DW2_REGION_EU
#define HZ(ntsc, pal) (pal)
#else
#define HZ(ntsc, pal) (ntsc)
#endif
typedef unsigned char u8;
typedef unsigned short u16;
void set_csel_poli(void) {}
void g_IntMinMaxClip(int *value, int minimum, int maximum) {
    if (*value > maximum) *value = maximum;
    if (*value < minimum) *value = minimum;
}
struct MovingObject { u8 pad0[0x56]; u8 state; u8 pad1[5]; u16 timer; };
int SetMovingPre(struct MovingObject *object) {
    if (object->timer++ > HZ(480, 400)) {
        object->state = 1;
        return 0;
    }
    return 1;
}
int g_get_blink(int frame, int period) {
    int remainder = frame % period;
    return (frame / period) & 1 ? period - remainder : remainder;
}
void g_ivector_SLL_4(int *vector) {
    vector[0] <<= 4;
    vector[1] <<= 4;
    vector[2] <<= 4;
    vector[3] <<= 4;
}
struct SpritePacket {
    u8 pad0[0x18]; u16 u0, v0; u8 pad1[4];
    u16 x0, y0; int z0;
    u16 u1, v1; u8 pad2[4];
    u16 x1, y1; int z1;
};
void g_set_SprtUV(struct SpritePacket *packet, int *coords) {
    packet->u0 = coords[0]; packet->v0 = coords[1];
    packet->u1 = coords[2]; packet->v1 = coords[3];
}
void g_set_SprtXYZ(struct SpritePacket *packet, int *coords, int z) {
    packet->x0 = coords[0]; packet->y0 = coords[1]; packet->z0 = z;
    packet->x1 = coords[2]; packet->y1 = coords[3]; packet->z1 = z;
}
