/* stage.c: init_env_packet */
#include "ee_macros.h"
#include "020_stage.h"

typedef union EnvQuad {
    StageQuad q;
    unsigned int w[4];
} EnvQuad;

typedef struct EnvPacket {
    EnvQuad head;             /* 0x000 */
    EnvQuad unpack;           /* 0x010: word 3 = unpack code */
    StageMatrix world;          /* 0x020 */
    StageMatrix light;          /* 0x060: [3][0] = 128, [3][3] = 1 */
    StageMatrix clip;           /* 0x0a0 */
    StageMatrix color;          /* 0x0e0 */
    EnvQuad tail;             /* 0x120 */
} EnvPacket;

extern void sceVu0CopyMatrix(StageMatrix dst, StageMatrix src);
extern void sceVu0InversMatrix(StageMatrix dst, StageMatrix src);
extern void sceVu0NormalLightMatrix(StageMatrix m, float *l0, float *l1, float *l2);
extern void sceVu0LightColorMatrix(StageMatrix m, float *c0, float *c1, float *c2, float *a);
extern void calc_stage_light_for_stage(StageMatrix light, StageMatrix color, StageMatrix inverse, int index);
extern float no_color0[4], no_ambient[4];
extern StageMatrix GsWCMATRIX2;

void init_env_packet(void *env, StageMatrix matrix, int mode, int light)
{
    EnvPacket *packet = env;
    StageMatrix inverse;

    if (matrix) {
        sceVu0CopyMatrix(packet->world, matrix);
        ((StageQuad *)inverse)[0] = ((StageQuad *)matrix)[0];
        ((StageQuad *)inverse)[1] = ((StageQuad *)matrix)[1];
        ((StageQuad *)inverse)[2] = ((StageQuad *)matrix)[2];
        inverse[3][0] = 0.0f;   /* original: qmfc2 $9,vf0 (row = VF0), no primitive yet */
        inverse[3][1] = 0.0f;
        inverse[3][2] = 0.0f;
        inverse[3][3] = 1.0f;
        sceVu0InversMatrix(inverse, inverse);
    } else {
        ee_unit_matrix(packet->world);
    }
    if (light == 0) {
        sceVu0NormalLightMatrix(packet->light, no_color0, no_color0, no_color0);
        sceVu0LightColorMatrix(packet->color, no_color0, no_color0, no_color0, no_ambient);
    } else if (matrix) {
        calc_stage_light_for_stage(packet->light, packet->color, inverse, light - 1);
    } else {
        calc_stage_light_for_stage(packet->light, packet->color, 0, light - 1);
    }
    packet->light[3][0] = 128.0f;
    sceVu0CopyMatrix(packet->clip, GsWCMATRIX2);
    packet->head.q = 0;
    packet->unpack.q = 0;
    packet->head.w[0] = 0x10000012;
    packet->tail.q = 0;
    packet->unpack.w[3] = 0x6c100000;
    packet->light[3][3] = 1.0f;
    if (mode == 0)
        packet->tail.w[0] = 0x14000700;
    else if (mode == 1)
        packet->tail.w[0] = 0x14000500;
    else if (mode == 2)
        packet->tail.w[0] = 0x14000770;
    else if (mode == 3)
        packet->tail.w[0] = 0x14000448;
    packet->tail.w[1] = 0x17000000;
}
