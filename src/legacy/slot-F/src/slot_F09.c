typedef unsigned int u32;
extern void ModifyVertex__10CModelDatabiiRQ210CModelData7SVertex(void*,int,int,int,void*);
void GetVertex__10CModelDataiiRQ210CModelData7SVertex(void*s,int a,int b,void*v){ModifyVertex__10CModelDatabiiRQ210CModelData7SVertex(s,1,a,b,v);}
void SetVertex__10CModelDataiiRQ210CModelData7SVertex(void*s,int a,int b,void*v){ModifyVertex__10CModelDatabiiRQ210CModelData7SVertex(s,0,a,b,v);}
extern void MakeClipMatrix__7CCamera(void*),MakeScreenMatrix__7CCamera(void*);
void RecalcMatrix__7CCamera(void*s){MakeClipMatrix__7CCamera(s);MakeScreenMatrix__7CCamera(s);}
extern void ClearFront__14CSpriteManager(void*),ClearBack__14CSpriteManager(void*);
void Clear__14CSpriteManager(void*s){ClearFront__14CSpriteManager(s);ClearBack__14CSpriteManager(s);}
extern u32 *RenderSprite__FPUiR15CTextureManagerRQ22CUt9CPtrArray2Z7CSpritei4096(u32*,void*,void*);
u32 *RenderFront__14CSpriteManagerPUiP15CTextureManager(void*s,u32*p,void*t){return RenderSprite__FPUiR15CTextureManagerRQ22CUt9CPtrArray2Z7CSpritei4096(p,t,s);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
u32 *RenderBack__14CSpriteManagerPUiP15CTextureManager(void*s,u32*p,void*t){return RenderSprite__FPUiR15CTextureManagerRQ22CUt9CPtrArray2Z7CSpritei4096(p,t,(char*)s+0x8010);}
#else
u32 *RenderBack__14CSpriteManagerPUiP15CTextureManager(void*s,u32*p,void*t){return RenderSprite__FPUiR15CTextureManagerRQ22CUt9CPtrArray2Z7CSpritei4096(p,t,(char*)s+0x400c);}
#endif
typedef struct {u32 pad[12];int normalCount,normalIndex;u32 pad2[2];int alphaCount,alphaIndex;} Header;
typedef struct {u32 data[4];} Prim;
typedef struct {Header *header;Prim *prims;} Model;
extern u32 *AddChunk__2CSPUiP9CModelObjPQ210CModelData9SPrimDatai(u32*,void*,Prim*,int);
extern u32 *AddChunkFixObj__2CSPUiP12CFixModelObjPQ210CModelData9SPrimDatai(u32*,void*,Prim*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
u32 *AddChunkNormalPacket__2CSPUiP9CModelObj(u32*p,void*o){Model*m=*(Model**)((char*)o+0x148);return AddChunk__2CSPUiP9CModelObjPQ210CModelData9SPrimDatai(p,o,m->prims+m->header->normalIndex,m->header->normalCount);}
#else
u32 *AddChunkNormalPacket__2CSPUiP9CModelObj(u32*p,void*o){Model*m=*(Model**)((char*)o+0x114);return AddChunk__2CSPUiP9CModelObjPQ210CModelData9SPrimDatai(p,o,m->prims+m->header->normalIndex,m->header->normalCount);}
#endif
u32 *AddChunkNormalPacket__2CSPUiP12CFixModelObj(u32*p,void*o){Model*m=*(Model**)((char*)o+0x40);return AddChunkFixObj__2CSPUiP12CFixModelObjPQ210CModelData9SPrimDatai(p,o,m->prims+m->header->normalIndex,m->header->normalCount);}
u32 *AddChunkAlphaPacket__2CSPUiP12CFixModelObj(u32*p,void*o){Model*m=*(Model**)((char*)o+0x40);return AddChunkFixObj__2CSPUiP12CFixModelObjPQ210CModelData9SPrimDatai(p,o,m->prims+m->header->alphaIndex,m->header->alphaCount);}
