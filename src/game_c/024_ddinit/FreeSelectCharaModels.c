#include "024_ddinit.h"

void FreeSelectCharaModels(void)
{
    int i;
    Model *model;

    FreeMotionData(gMotionData);
    model = gModelData;
    if (model->data)
        free(model->data);
    for (i = 0; i < 28; i++, model++) {
        if (model->parts)
            free(model->parts);
    }
    FreeDispBuffer();
}
