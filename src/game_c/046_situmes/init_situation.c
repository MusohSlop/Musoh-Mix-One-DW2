#include "046_situmes.h"

typedef struct SituSave {
    char text[256];
    SituPoint pos;
    SituPoint extra;
} SituSave;
extern SituSave situ_save_data[4];

/* maindata viewed with its int area_se field at 0x3e8c (021_frame.h FrameMainData). */
typedef struct SituAreaSeView {
    unsigned char pad0[0x3e8c];
    int area_se;                /* 0x3e8c */
} SituAreaSeView;

void init_situation(void)
{
    int i;

    situation_data.state = 0;
    situation_data.active = 1;
    situation_data.interval = 256;
    situation_data.last = 236;
    situation_data.show = 0;
    situation_data.count = 0;
    situation_data.text[0] = 0;
    situation_data.name[0] = 0;
    for (i = 0; i < 4; i++) {
        situ_save_data[i].text[0] = 0;
        situ_save_data[i].pos.x = situ_save_data[i].pos.z = situ_save_data[i].extra.x = situ_save_data[i].extra.z = 0.0f;
    }
    ((SituAreaSeView *)&maindata)->area_se = 0;
}
