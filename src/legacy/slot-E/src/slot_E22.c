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
        FlushCache(0);
        sceGsSyncPath(0,0);
        sceGsSetDefStoreImage(store,buffer,self->width/64,0,0,0,self->width,224);
        FlushCache(0);
        sceGsExecStoreImage(store,self->image);
        sceGsSyncPath(0,0);
    }
}
