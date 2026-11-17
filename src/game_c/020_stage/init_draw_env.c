#include "020_stage.h"

void *init_draw_env(void *pk, StageMatrix matrix, void *light, unsigned int flags)
{
    int lights = (flags & 0x10) >> 4;
    int type = (flags & 0xf80) >> 7;
    int mode;
    void *env;
    lights++;
    mode = 0;

    if (flags & 0x2000) {
        mode = 2;
        lights = 0;
    } else if (light) {
        set_stage_effect_light_for_stage(light, type);
    }
    if (flags & 2)
        mode++;
    env = sceVif1PkReserve(pk, 76);
    init_env_packet(env, matrix, mode, lights);
    return env;
}
