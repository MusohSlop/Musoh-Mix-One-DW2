#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the model's active word where CBaseModelObj has it (include/177_ModelObj.h activeFlag: 0x154 in 64-bit) */
typedef struct Parent{char pad[__SIZEOF_POINTER__ == 8 ? 0x154 : 284];int active;}Parent;
#else
typedef struct Parent{char pad[284];int active;}Parent;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Cloth{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60;Parent*parent;char pad2[0]; void *dw2_p68[4096]; char dw2_pad2_4068[4]; void *dw2_p406c[4098]; char dw2_pad2_8074[4]; void *dw2_p8078[4]; char dw2_pad2_8088[4]; void *dw2_p808c[2]; char dw2_pad2_8094[4]; void *dw2_p8098[2]; char dw2_pad2_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad2_80a4[4];int enabled,pad3;int reset;}Cloth;
#else
typedef struct Cloth{char pad[100];Parent*parent;char pad2[32936-104];int enabled,pad3;int reset;}Cloth;
#endif
typedef struct PtrArray{Cloth*ptr[4096];}PtrArray;
void Scene05ResetCloth__FRCQ22CUt9CPtrArray2Z9CClothObji4096(const PtrArray*arr){
static const int nCheckClothID[]={1,5,6,10,15,22,-1};
int i,id;
for(i=0;(id=nCheckClothID[i])!=-1;i++){Cloth*c=arr->ptr[id];if(c&&c->parent&&c->parent->active&&c->enabled)c->reset=1;}}
