typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u8 pad[86]; u8 active,visible; } BaseModel;
typedef struct { u8 pad[20]; unsigned int alpha; } ClothData;
typedef struct {
    BaseModel base;
    u8 pad[8];
    ClothData *data;
    BaseModel *parent;
    u8 normal[0x400c];
    u8 alpha[0x400c];
} Cloth;
extern u32 *DisableAlphaBlend__2PUPUi(u32 *);
extern u32 *EnableAlphaBlend__2PUPUi(u32 *);
extern u32 *EnableAlphaBlend__2PUPUiUc(u32 *,u8);
extern u32 *AddChunk__9CClothObjPUiRQ22CUt9CPtrArray2ZQ29CClothObj10CClothPrimi4096P15CTextureManager(Cloth *,u32 *,void *,void *);
u32 *AddChunkNormalPacket__9CClothObjPUiP15CTextureManager(Cloth *self,u32 *packet,void *textures) {
    if(!self->base.active || !self->base.visible) return packet;
    if(self->parent && !self->parent->active) return packet;
    packet=DisableAlphaBlend__2PUPUi(packet);
    return AddChunk__9CClothObjPUiRQ22CUt9CPtrArray2ZQ29CClothObj10CClothPrimi4096P15CTextureManager(self,packet,self->normal,textures);
}
u32 *AddChunkAlphaPacket__9CClothObjPUiP15CTextureManager(Cloth *self,u32 *packet,void *textures) {
    unsigned int alpha;
    if(!self->base.active || !self->base.visible) return packet;
    if(self->parent && !self->parent->active) return packet;
    alpha=self->data->alpha;
    if(alpha) packet=EnableAlphaBlend__2PUPUiUc(packet,alpha);
    else packet=EnableAlphaBlend__2PUPUi(packet);
    return AddChunk__9CClothObjPUiRQ22CUt9CPtrArray2ZQ29CClothObj10CClothPrimi4096P15CTextureManager(self,packet,self->alpha,textures);
}
