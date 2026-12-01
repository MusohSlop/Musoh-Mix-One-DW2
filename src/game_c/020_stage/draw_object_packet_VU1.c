#include "020_stage.h"

void draw_object_packet_VU1(int num, StageQuad *data, void *pk)
{
    int i, size;

    for (i = 0; i < num; i++) {
        size = *(int *)data;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        {   /* the block drawn without the vector unit (port/src/native_stage.c) */
            extern int dw2_native_ref(void *, const void *, unsigned int);
            if (!dw2_native_ref(pk, data + 1, size))
                sceVif1PkRef(pk, data + 1, size, 0, 0, 0);
        }
#else
        sceVif1PkRef(pk, data + 1, size, 0, 0, 0);
#endif
        data = data + size + 1;
    }
}
