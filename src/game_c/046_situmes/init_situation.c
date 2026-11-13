#include "046_situmes.h"

typedef struct SituSave {
    char text[256];
    SituPoint pos;
    SituPoint extra;
} SituSave;
extern SituSave situ_save_data[4];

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
    *(int *)&maindata.pad3e68[0x24] = 0;
}
