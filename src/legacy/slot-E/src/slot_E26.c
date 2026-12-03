typedef struct { unsigned char pad[8]; unsigned int index; } ModelData;
typedef struct {
    void *items[4096];
    int count;
    void **begin;
    void **end;
} CollisionArray;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[92]; void *dw2_p5c;
    char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); ModelData *data;
    void *model;
    unsigned char pad1[0]; void *dw2_p68[4096]; unsigned char dw2_pad1_4068[4]; void *dw2_p406c[4098]; unsigned char dw2_pad1_8074[4]; void *dw2_p8078[4]; unsigned char dw2_pad1_8088[4]; void *dw2_p808c[2]; unsigned char dw2_pad1_8094[4]; void *dw2_p8098[2]; unsigned char dw2_pad1_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad1_80a4[20];
    CollisionArray objects;
} Cloth;
#else
typedef struct {
    unsigned char pad0[96];
    ModelData *data;
    void *model;
    unsigned char pad1[0x80b8-104];
    CollisionArray objects;
} Cloth;
#endif
extern void Initialize__16CCollisionObject(void *);
extern void Initialize__16CCollisionObjectRC13CBaseModelObjUi(void *,void *,unsigned int);
static inline void **begin(CollisionArray *a) { return a->begin=a->items; }
static inline void **end(CollisionArray *a) { return a->end=a->items+a->count; }
void InitCollisionObjects__9CClothObj(Cloth *self) {
    void **p;
    for(p=begin(&self->objects);p!=end(&self->objects);++p) {
        if(!self->model) Initialize__16CCollisionObject(*p);
        else Initialize__16CCollisionObjectRC13CBaseModelObjUi(*p,self->model,self->data->index);
    }
}
