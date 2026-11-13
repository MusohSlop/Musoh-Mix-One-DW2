#include "020_stage.h"
extern int Boxpot_cnt;
extern void set_stage_draw_env(void *pk, int mode);
extern void stage_clip_and_draw(void *pk);

void draw_stage(void *stage)
{
    void *pk = &gVif1Packet[STAGE_DBUF_ID];

    Boxpot_cnt = 0;
    stage_calc_fog_fab();
    set_stage_draw_env(pk, 1);
    stage_clip_and_draw(stage);
}
