typedef struct { unsigned char pad[8]; unsigned int index; } ModelData;
typedef struct {
    void *items[4096];
    int count;
    void **begin;
    void **end;
} CollisionArray;
typedef struct {
    unsigned char pad0[96];
    ModelData *data;
    void *model;
    unsigned char pad1[0x80b8-104];
    CollisionArray objects;
} Cloth;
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
