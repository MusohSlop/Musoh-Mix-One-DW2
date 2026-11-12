typedef unsigned char u8;
typedef struct { u8 pad[284]; int bound; } Parent;
typedef struct {
    u8 pad0[100]; Parent *parent;
    u8 pad1[0x80b0-104]; int reset,enabled;
} Cloth;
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
