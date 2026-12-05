typedef unsigned char u8;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the model's active word where CBaseModelObj has it (include/177_ModelObj.h activeFlag: 0x154 in 64-bit). At
   0x11c the 64-bit program read inside the model's matrices: no cloth was activated or reset at a scene's start */
typedef struct { u8 pad[__SIZEOF_POINTER__ == 8 ? 0x154 : 284]; int bound; } Parent;
#else
typedef struct { u8 pad[284]; int bound; } Parent;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    u8 pad0[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60; Parent *parent;
    u8 pad1[0]; void *dw2_p68[4096]; u8 dw2_pad1_4068[4]; void *dw2_p406c[4098]; u8 dw2_pad1_8074[4]; void *dw2_p8078[4]; u8 dw2_pad1_8088[4]; void *dw2_p808c[2]; u8 dw2_pad1_8094[4]; void *dw2_p8098[2]; u8 dw2_pad1_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); u8 dw2_pad1_80a4[12]; int reset,enabled;
} Cloth;
#else
typedef struct {
    u8 pad0[100]; Parent *parent;
    u8 pad1[0x80b0-104]; int reset,enabled;
} Cloth;
#endif
typedef struct { u8 pad[56];u8 flags[28]; } ClothDef;
extern ClothDef s_clothDefs[23];
extern void Activate__9CClothObjb(Cloth *,int);
static inline void enable(Cloth *self,int flag) {
    if(flag && !self->enabled) self->reset=1;
    self->enabled=flag;
}
void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int stage,Cloth **objects) {
    int i;
    for(i=1;i<23;++i) {
        if(!objects[i] || !objects[i]->parent || !objects[i]->parent->bound) continue;
        if(s_clothDefs[i].flags[stage]&1) Activate__9CClothObjb(objects[i],1);
        else Activate__9CClothObjb(objects[i],0);
        if(s_clothDefs[i].flags[stage]&2) enable(objects[i],1);
        else enable(objects[i],0);
    }
}
