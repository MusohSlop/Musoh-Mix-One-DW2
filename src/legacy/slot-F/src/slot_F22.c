typedef unsigned int u32;
typedef struct{u32 data[4];}Prim;
typedef struct{u32 pad[12];int normalCount,normalIndex;u32 pad2[2];int alphaCount,alphaIndex;}Header;
typedef struct{Header*header;Prim*prims;}Model;
typedef struct{short adjust,reserved;u32*(*call)(void*,u32*,Prim*,int,void*);}Entry;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
typedef struct{char leading[84];short texture;unsigned char active,visible;u32 pad;Entry*vtable;char pad2[224];Model*model;char pad3[24];void*start;void*current;}Obj;
#else
typedef struct{char leading[84];short texture;unsigned char active,visible;u32 pad;Entry*vtable;char pad2[180];Model*model;char pad3[24];void*start;void*current;}Obj;
#endif
u32* AddChunkNormalPacket__13CBaseModelObjPUiP15CTextureManager(Obj*s,u32*p,void*t){Model*m=s->model;Entry*v=s->vtable;return v[7].call((char*)s+v[7].adjust,p,m->prims+m->header->normalIndex,m->header->normalCount,t);}
u32* AddChunkAlphaPacket__13CBaseModelObjPUiP15CTextureManager(Obj*s,u32*p,void*t){Model*m=s->model;Entry*v=s->vtable;return v[7].call((char*)s+v[7].adjust,p,m->prims+m->header->alphaIndex,m->header->alphaCount,t);}
