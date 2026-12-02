typedef unsigned int u32;
typedef struct{u32 address,count,pad;unsigned short reserved,texture;}Prim;
typedef struct{u32 pad[12];int normalCount,normalIndex;u32 pad2[2];int alphaCount,alphaIndex;}Header;
typedef struct{Header*header;Prim*prims;}Model;
typedef struct{char pad[64];Model*model;char pad2[12];int texture;}Obj;
extern u32*AddChunk__15CTextureManagerPUiii(void*,u32*,int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: each batch's reference as a scene job when the scenes are drawn natively (port/include/dw2_native.h) */
#include "dw2_native.h"
static u32*ref_prim(u32*p,u32 address,u32 count){if(dw2_scene_on())return dw2_scene_batch(p,(const void*)address,count);p[0]=count|0x40000000;p[1]=address;p[2]=0;p[3]=0;return p+4;}
u32*AddChunkNormalPacket__12CFixModelObjPUiP15CTextureManager(Obj*s,u32*p,void*t){int last=-1;Prim*prim=s->model->prims+s->model->header->normalIndex;Prim*end=prim+s->model->header->normalCount;for(;prim!=end;prim++){if(last!=prim->texture){p=AddChunk__15CTextureManagerPUiii(t,p,prim->texture,0);last=prim->texture;}p=ref_prim(p,prim->address,prim->count);}return p;}
u32*AddChunkAlphaPacket__12CFixModelObjPUiP15CTextureManager(Obj*s,u32*p,void*t){int last=-1;Prim*prim=s->model->prims+s->model->header->alphaIndex;Prim*end=prim+s->model->header->alphaCount;for(;prim!=end;prim++){if(last!=prim->texture){p=AddChunk__15CTextureManagerPUiii(t,p,prim->texture,0);last=prim->texture;}p=ref_prim(p,prim->address,prim->count);}return p;}
#else
u32*AddChunkNormalPacket__12CFixModelObjPUiP15CTextureManager(Obj*s,u32*p,void*t){int last=-1;Prim*prim=s->model->prims+s->model->header->normalIndex;Prim*end=prim+s->model->header->normalCount;for(;prim!=end;prim++,p+=4){u32 count,address;if(last!=prim->texture){p=AddChunk__15CTextureManagerPUiii(t,p,prim->texture,0);last=prim->texture;}count=prim->count;address=prim->address;p[0]=count|0x40000000;p[1]=address;p[2]=0;p[3]=0;}return p;}
u32*AddChunkAlphaPacket__12CFixModelObjPUiP15CTextureManager(Obj*s,u32*p,void*t){int last=-1;Prim*prim=s->model->prims+s->model->header->alphaIndex;Prim*end=prim+s->model->header->alphaCount;for(;prim!=end;prim++,p+=4){u32 count,address;if(last!=prim->texture){p=AddChunk__15CTextureManagerPUiii(t,p,prim->texture,0);last=prim->texture;}count=prim->count;address=prim->address;p[0]=count|0x40000000;p[1]=address;p[2]=0;p[3]=0;}return p;}
#endif
