#include "024_ddinit.h"

void ReadSelectCharaModels(void)
{
    int i;
    int size;
    Model *model;
    Motion *motion;
    int *table = gModelTable;

    {
        int i;
        for (i = 0; i < 28; i++, table++)
            *table = i;
    }
    *table = -1;
    model = gModelData;
    SetSectorReadList(0x5c8, 0x11ca, &model->data);
    model->face = (char *)model->data + 0x52000;
    size = 0xa5;
    model = &gModelData[1];
    for (i = 1; i < 28; i++, model++) {
        model->data = (Block *)((char *)model[-1].data + (size << 11));
        model->face = (char *)model->data + (model_file_sec[i].count << 11);
        size = model_file_sec[i].count + face_mot_sec[i].count;
    }
    table = gMotionTable;
    *table++ = 0;
    *table = -1;
    motion = gMotionData;
    SetSectorReadList(0x38ba, 0x164, &motion->data);
    motion->attacks = 0;
    motion->moves = motion->data + 0xb1800;
}
