#include "024_ddinit.h"

void ReadSelectCharaModels(void)
{
    int i;
    int size;
    Model *model;

    for (i = 0; i < 28; i++)
        gModelTable[i] = i;
    gModelTable[i] = -1;
    SetSectorReadList(0x5c8, 0x11ca, &gModelData[0].data);
    gModelData[0].face = (char *)gModelData[0].data + 0x52000;
    size = 0xa5;
    model = &gModelData[1];
    for (i = 1; i < 28; i++, model++) {
        model->data = (Block *)((char *)model[-1].data + (size << 11));
        model->face = (char *)model->data + (model_file_sec[i].count << 11);
        size = model_file_sec[i].count + face_mot_sec[i].count;
    }
    gMotionTable[0] = 0;
    gMotionTable[1] = -1;
    SetSectorReadList(0x38ba, 0x164, &gMotionData[0].data);
    gMotionData[0].attacks = 0;
    gMotionData[0].moves = gMotionData[0].data + 0xb1800;
}
