#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct { int width,height,state,unused; void *image; } GrayOut;
extern void FlushCache(int);
extern void sceGsSyncPath(int,int);
extern void sceGsSetDefStoreImage(void *,short,short,short,short,short,short,short);
extern void sceGsExecStoreImage(void *,void *);
void GrayGetScene__8CGrayOuts(GrayOut *self, short buffer) {
    u128 store[7];
    self->height=224;
    self->state=0;
    if (self->image) {
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        FlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_sync(0);
#else
        sceGsSyncPath(0,0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_image_store_init(store,buffer,self->width/64,0,0,0,self->width,224);
#else
        sceGsSetDefStoreImage(store,buffer,self->width/64,0,0,0,self->width,224);
#endif
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        FlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_image_store(store,self->image);
#else
        sceGsExecStoreImage(store,self->image);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_sync(0);
#else
        sceGsSyncPath(0,0);
#endif
    }
}
