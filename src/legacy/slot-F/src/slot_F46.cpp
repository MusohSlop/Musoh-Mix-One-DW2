typedef unsigned int u32;
struct Prim{u32 data[4];};
struct Header{char pad[13];unsigned char alpha;char pad1[34];int normalCount,normalIndex;u32 pad2[2];int alphaCount,alphaIndex;};
struct Model{Header*header;Prim*prims;};
class CBaseObj{public:char leading[84];short texture;unsigned char active,visible;u32 pad;virtual ~CBaseObj();virtual void a();virtual void b();virtual void c();virtual void d();virtual void e();virtual u32*AddChunk(u32*,Prim*,int,void*);};
class CBaseModelObj:public CBaseObj{public:char pad2[180];Model*model;char pad3[24];};
class CLightModelObj:public CBaseModelObj{public:void*start;void*current;};
class CModelObj:public CBaseModelObj{public:void*start;void*current;};
extern "C" u32* AddChunk__15CTextureManagerPUiii(void*,u32*,int,int);
extern "C" u32* DisableAlphaBlend__2PUPUi(u32*);
extern "C" u32*EnableAlphaBlend__2PUPUi(u32*);
extern "C" u32*EnableAlphaBlend__2PUPUiUc(u32*,unsigned char);
extern "C" u32*AddChunkAlphaPacket__9CModelObjPUiP15CTextureManager(CModelObj*s,u32*p,void*t){if(!s->active||!s->visible)return p;unsigned char alpha=s->model->header->alpha;if(alpha)p=EnableAlphaBlend__2PUPUiUc(p,alpha);else p=EnableAlphaBlend__2PUPUi(p);return s->AddChunk(p,s->model->prims+s->model->header->alphaIndex,s->model->header->alphaCount,t);}
extern "C" u32*AddChunkAlphaPacket__14CLightModelObjPUiP15CTextureManager(CLightModelObj*s,u32*p,void*t){if(!s->active||!s->visible)return p;p=AddChunk__15CTextureManagerPUiii(t,p,s->texture,0);unsigned char alpha=s->model->header->alpha;if(alpha)p=EnableAlphaBlend__2PUPUiUc(p,alpha);else p=EnableAlphaBlend__2PUPUi(p);return s->AddChunk(p,s->model->prims+s->model->header->alphaIndex,s->model->header->alphaCount,t);}
