typedef struct Parent{char pad[284];int active;}Parent;
typedef struct Cloth{char pad[100];Parent*parent;char pad2[32936-104];int enabled,pad3;int reset;}Cloth;
typedef struct PtrArray{Cloth*ptr[4096];}PtrArray;
void Scene05ResetCloth__FRCQ22CUt9CPtrArray2Z9CClothObji4096(const PtrArray*arr){
static const int nCheckClothID[]={1,5,6,10,15,22,-1};
int i,id;
for(i=0;(id=nCheckClothID[i])!=-1;i++){Cloth*c=arr->ptr[id];if(c&&c->parent&&c->parent->active&&c->enabled)c->reset=1;}}
