#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
#if DW2_REGION >= DW2_REGION_EU
#define GRAY_SCENE_H(s) ((s)->height)
#else
#define GRAY_SCENE_H(s) 224
#endif
typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct { int width,height,state,unused; void *image; } GrayOut;
extern void FlushCache(int);
extern void sceGsSyncPath(int,int);
extern void sceGsSetDefStoreImage(void *,short,short,short,short,short,short,short);
extern void sceGsExecStoreImage(void *,void *);
void GrayGetScene__8CGrayOuts(GrayOut *self, short buffer) {
    u128 store[7];
#if DW2_REGION < DW2_REGION_EU /* Europe keeps the constructor's 256 */
    self->height=224;
#endif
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
        r_image_store_init(store,buffer,self->width/64,0,0,0,self->width,GRAY_SCENE_H(self));
#else
        sceGsSetDefStoreImage(store,buffer,self->width/64,0,0,0,self->width,GRAY_SCENE_H(self));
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
