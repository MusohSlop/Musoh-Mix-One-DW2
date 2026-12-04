#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" {extern char _vt$12CFixModelObj[],_vt$8CBaseObj[],_vt$15CTextureManager[];extern float g_fPI;void Unit__7CMatrix(void*),RotateX__7CMatrixf(void*,float),SetDefaultMatrix__12CFixModelObj(void*);void*memset(void*,int,__SIZE_TYPE__);}
#else
extern "C" {extern char _vt$12CFixModelObj[],_vt$8CBaseObj[],_vt$15CTextureManager[];extern float g_fPI;void Unit__7CMatrix(void*),RotateX__7CMatrixf(void*,float),SetDefaultMatrix__12CFixModelObj(void*);void*memset(void*,int,unsigned);}
#endif
struct Fix{float matrix[16];void*model;int active,extra;void*vtable;};
struct Vector{float x,y,z,w;void Set(float a,float b,float c,float d){x=a;y=b;z=c;w=d;}};
struct Base{float matrix[16];Vector position;float scale;short texture;unsigned char active,visible,flags;char pad[3];void*vtable;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the array's 4096 pointers are 32768 bytes; all of them cleared, as on the PS2 */
struct Array{void*items[4096];int count;void*pad[2];void Clear(){memset(items,0,sizeof items);count=0;}};
#else
struct Array{void*items[4096];int count;void*pad[2];void Clear(){memset(items,0,16384);count=0;}};
#endif
#else
struct Array{void*items[4096];int count,pad[2];void Clear(){memset(items,0,16384);count=0;}};
#endif
struct Manager{Array textures,files;short current,frame,context,bank,buffer[2],depth[2];void*vtable;};
extern "C" {
Fix*__12CFixModelObjP10CModelData(Fix*s,void*model){s->vtable=_vt$12CFixModelObj;Unit__7CMatrix(s);s->model=model;s->active=1;s->extra=0;if(model)SetDefaultMatrix__12CFixModelObj(s);else RotateX__7CMatrixf(s,g_fPI);return s;}
Base*__8CBaseObji(Base*s,int texture){s->vtable=_vt$8CBaseObj;Unit__7CMatrix(s);s->position.Set(0,0,0,1);s->scale=1;s->texture=texture;s->active=1;s->visible=1;s->flags=0;return s;}
Manager*__15CTextureManager(Manager*s){s->vtable=_vt$15CTextureManager;s->textures.Clear();s->files.Clear();s->buffer[0]=s->buffer[1]=0;return s;}}
