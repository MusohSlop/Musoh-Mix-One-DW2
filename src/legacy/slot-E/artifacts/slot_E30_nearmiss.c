typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { short adjust,flags; u32 *(*call)(void *,u32 *,void *); } VEntry;
typedef struct {
    u8 prefix[86];
    u8 active;
    u8 padding[5];
    VEntry *vtable;
} Base;
typedef struct { Base base; u8 padding[224]; } Model;
typedef struct {
    Base base;
    u8 prefix[240];
    Model weapons[2];
    int unused;
    Base *attachments[4];
    int count;
} Human;
extern u32 *AddChunkNormalPacket__9CModelObjPUiP15CTextureManager(void *,u32 *,void *);
extern u32 *AddChunkNormalPacket__14CLightModelObjPUiP15CTextureManager(void *,u32 *,void *);
extern u32 *AddChunkShadowPacket__14CLightModelObjPUiPA3_f(void *,u32 *,void *);
u32 *AddChunkNormalPacket__9CHumanObjPUiP15CTextureManager(Human *self,u32 *packet,void *textures) {
    int i;
    if(self->weapons[0].base.active) packet=AddChunkNormalPacket__9CModelObjPUiP15CTextureManager(&self->weapons[0],packet,textures);
    if(self->weapons[1].base.active) packet=AddChunkNormalPacket__9CModelObjPUiP15CTextureManager(&self->weapons[1],packet,textures);
    if(self->base.active) {
        packet=AddChunkNormalPacket__14CLightModelObjPUiP15CTextureManager(self,packet,textures);
        for(i=0;i<self->count;++i) {
            Base *attachment=self->attachments[i];
            packet=attachment->vtable[3].call((u8 *)attachment+attachment->vtable[3].adjust,packet,textures);
        }
    }
    return packet;
}
u32 *AddChunkShadowPacket__9CHumanObjPUiPA3_f(Human *self,u32 *packet,void *matrix) {
    int i;
    if(self->base.active) {
        packet=AddChunkShadowPacket__14CLightModelObjPUiPA3_f(self,packet,matrix);
        for(i=0;i<self->count;++i) {
            Base *attachment=self->attachments[i];
            packet=attachment->vtable[5].call((u8 *)attachment+attachment->vtable[5].adjust,packet,matrix);
        }
    }
    return packet;
}
