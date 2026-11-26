#include "046_situmes.h"

typedef struct SituSave {
    char text[256];
    SituPoint pos;
    SituPoint extra;
} SituSave;
extern SituSave situ_save_data[SITU_SAVES];

/* maindata viewed with its int area_se field at 0x3e8c (021_frame.h FrameMainData). */
typedef struct SituAreaSeView {
    unsigned char pad0[0x3e8c];
    int area_se;                /* 0x3e8c */
    unsigned char pad3e90[0xc];
    unsigned short resume;      /* 0x3e9c: US, restore the situation from the stage save */
} SituAreaSeView;
#if DW2_REGION >= DW2_REGION_US
/* Stage saves (US 0x392e80 for the event stage, 0x380270 otherwise); situation_data at +0x11e40. */
typedef struct SituStageSave { unsigned char pad[0x11e40]; SituData situ; } SituStageSave;
extern SituStageSave situ_stage_save_event, situ_stage_save;
#endif

void init_situation(void)
{
    int i;

    situation_data.state = 0;
    situation_data.active = 1;
    situation_data.interval = SITU_NO_TEXT;
    situation_data.last = 236;
    situation_data.show = 0;
    situation_data.count = 0;
    SITU_TEXT[0] = 0;
    SITU_NAME[0] = 0;
    for (i = 0; i < SITU_SAVES; i++) {
        situ_save_data[i].text[0] = 0;
        situ_save_data[i].pos.x = situ_save_data[i].pos.z = situ_save_data[i].extra.x = situ_save_data[i].extra.z = 0.0f;
    }
#if DW2_REGION >= DW2_REGION_US
    if (!((SituAreaSeView *)&maindata)->resume)
        ((SituAreaSeView *)&maindata)->area_se = 0;
    else
        situation_data = (maindata.stage == SITU_EVENT_STAGE ? &situ_stage_save_event : &situ_stage_save)->situ;
#else
    ((SituAreaSeView *)&maindata)->area_se = 0;
#endif
}
