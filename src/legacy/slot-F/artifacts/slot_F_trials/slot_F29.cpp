typedef unsigned int u32;
struct Prim{u32 data[4];};
struct Header{u32 pad[12];int normalCount,normalIndex;u32 pad2[2];int alphaCount,alphaIndex;};
struct Model{Header*header;Prim*prims;};
class CBaseObj{public:char leading[84];short texture;unsigned char active,visible;u32 pad;virtual ~CBaseObj();virtual void a();virtual void b();virtual void c();virtual void d();virtual void e();virtual u32*AddChunk(u32*,Prim*,int,void*);};
class CBaseModelObj:public CBaseObj{public:char pad2[180];Model*model;char pad3[24];};
class CLightModelObj:public CBaseModelObj{public:void*start;void*current;};
extern "C" u32* AddChunk__15CTextureManagerPUiii(void*,u32*,int,int);
extern "C" u32* DisableAlphaBlend__2PUPUi(u32*);
extern "C" u32*AddChunkNormalPacket__14CLightModelObjPUiP15CTextureManager(CLightModelObj*s,u32*p,void*t){if(!s->active||!s->visible)return p;p=AddChunk__15CTextureManagerPUiii(t,p,s->texture,0);s->current=s->start;return s->AddChunk(p,s->model->prims+s->model->header->normalIndex,s->model->header->normalCount,t);}
extern "C" u32*AddChunkNormalPacket__9CModelObjPUiP15CTextureManager(CLightModelObj*s,u32*p,void*t){if(!s->active||!s->visible)return p;p=DisableAlphaBlend__2PUPUi(p);s->current=s->start;return s->AddChunk(p,s->model->prims+s->model->header->normalIndex,s->model->header->normalCount,t);}
