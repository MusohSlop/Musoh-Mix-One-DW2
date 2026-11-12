typedef unsigned int u32;
typedef struct{u32 address,count,pad[2];}Prim;
typedef struct{u32 pad[12];int normalCount,normalIndex;u32 pad2[2];int alphaCount,alphaIndex;}Header;
typedef struct{Header*header;Prim*prims;}Model;
typedef struct{char pad[64];Model*model;char pad2[12];int texture;}Obj;
extern u32*AddChunk__15CTextureManagerPUiii(void*,u32*,int,int);
u32*AddChunkNormalPacket__13CFixModelObj2PUiP15CTextureManager(Obj*s,u32*p,void*t){Prim*prim=s->model->prims+s->model->header->normalIndex;Prim*end=prim+s->model->header->normalCount;p=AddChunk__15CTextureManagerPUiii(t,p,s->texture,0);for(;prim!=end;prim++,p+=4){u32 count=prim->count;u32 address=prim->address;p[0]=count|0x40000000;p[1]=address;p[2]=0;p[3]=0;}return p;}
u32*AddChunkAlphaPacket__13CFixModelObj2PUiP15CTextureManager(Obj*s,u32*p,void*t){Prim*prim=s->model->prims+s->model->header->alphaIndex;Prim*end=prim+s->model->header->alphaCount;p=AddChunk__15CTextureManagerPUiii(t,p,s->texture,0);for(;prim!=end;prim++,p+=4){u32 count=prim->count;u32 address=prim->address;p[0]=count|0x40000000;p[1]=address;p[2]=0;p[3]=0;}return p;}
