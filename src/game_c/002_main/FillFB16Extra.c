#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
extern volatile int gResH;
extern int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(void *, void *);
extern int sceGsSyncPath(int, int);
extern void FlushCache(int);
extern void free(void *);
extern void *memalign(unsigned int, unsigned int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *, int, __SIZE_TYPE__);
#else
extern void *memset(void *, int, unsigned int);
#endif

void FillFB16Extra(int x, int y, int width, int height)
{
    char image[96] __attribute__((aligned(16)));
    int i;
    void *data;

    for (i = 0; i < height; i++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_image_load_init(image, 0, gResH / 64, 2, x, y + i, width, 1);
#else
        sceGsSetDefLoadImage(image, 0, gResH / 64, 2, x, y + i, width, 1);
#endif
        data = memalign(16, width * 2);
        memset(data, 255, width * 2);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        FlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_image_load(image, data);
#else
        sceGsExecLoadImage(image, data);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_sync(0);
#else
        sceGsSyncPath(0, 0);
#endif
        free(data);
    }
}
