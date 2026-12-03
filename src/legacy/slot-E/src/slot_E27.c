typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u8 pad[86]; u8 active,visible; } BaseModel;
typedef struct { u8 pad[20]; unsigned int alpha; } ClothData;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { void *items[4096]; int count; void **begin, **end; } ClothPrims;
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    BaseModel base;
    u8 pad[4]; void *dw2_p5c;
    char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); ClothData *data;
    BaseModel *parent;
    ClothPrims normal[1];       /* PC: the two primitive arrays (CPtrArray2<CClothPrim, 4096>) typed */
    ClothPrims alpha[1];
} Cloth;
#else
typedef struct {
    BaseModel base;
    u8 pad[8];
    ClothData *data;
    BaseModel *parent;
    u8 normal[0x400c];
    u8 alpha[0x400c];
} Cloth;
#endif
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
