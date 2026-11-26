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
/* Stage saves in gstatus2 (US 0x380270, 0x25830 bytes): half 1 (+0x12c10) for the event stage, half 0
   otherwise; situation_data at +0x11e40 of each. */
typedef struct SituStageSave {
    unsigned char pad[0x11e40];
    SituData situ;
    unsigned char tail[0x12c10 - 0x11e40 - sizeof(SituData)];
} SituStageSave;
typedef struct SituStatus2 {
    SituStageSave musou;
    SituStageSave free;
    unsigned char tail[0x25830 - 2 * 0x12c10];
} SituStatus2;
extern SituStatus2 gstatus2;
#endif

void init_situation(void)
{
    int i;

#if DW2_REGION >= DW2_REGION_US
    situation_data.last = 236;
    situation_data.interval = SITU_NO_TEXT;
    situation_data.active = 1;
    SITU_TEXT[0] = 0;
    SITU_NAME[0] = 0;
    situation_data.count = 0;
    situation_data.state = 0;
    situation_data.show = 0;
#else
    situation_data.state = 0;
    situation_data.active = 1;
    situation_data.interval = SITU_NO_TEXT;
    situation_data.last = 236;
    situation_data.show = 0;
    situation_data.count = 0;
    SITU_TEXT[0] = 0;
    SITU_NAME[0] = 0;
#endif
    for (i = 0; i < SITU_SAVES; i++) {
        situ_save_data[i].text[0] = 0;
        situ_save_data[i].pos.x = situ_save_data[i].pos.z = situ_save_data[i].extra.x = situ_save_data[i].extra.z = 0.0f;
    }
#if DW2_REGION >= DW2_REGION_US
    if (!((SituAreaSeView *)&maindata)->resume)
        ((SituAreaSeView *)&maindata)->area_se = 0;
    else
    {
        SituStageSave *p;
        if (maindata.stage == SITU_EVENT_STAGE)
            p = &gstatus2.free;
        else
            p = &gstatus2.musou;
        situation_data = p->situ;
    }
#else
    ((SituAreaSeView *)&maindata)->area_se = 0;
#endif
}
