#include "020_stage.h"

void draw_object_packet_VU1(int num, StageQuad *data, void *pk)
{
    int i, size;

    for (i = 0; i < num; i++) {
        size = *(int *)data;
        sceVif1PkRef(pk, data + 1, size, 0, 0, 0);
        data = data + size + 1;
    }
}
