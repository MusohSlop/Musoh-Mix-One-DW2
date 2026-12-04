#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
typedef struct{float matrix[16];void*model;int active,extra;void*vtable;char dw2_pad58[8];int texture;}Obj;
#else
typedef struct{float matrix[16];void*model;int active,extra;void*vtable;int texture;}Obj;
#endif
extern char _vt$12CFixModelObj[],_vt$13CFixModelObj2[];
extern float g_fPI;
extern void Unit__7CMatrix(void*),RotateX__7CMatrixf(void*,float),SetDefaultMatrix__12CFixModelObj(void*);
Obj*__13CFixModelObj2P10CModelDatai(Obj*s,void*model,int texture){s->vtable=_vt$12CFixModelObj;Unit__7CMatrix(s);s->model=model;s->active=1;s->extra=0;if(model)SetDefaultMatrix__12CFixModelObj(s);else RotateX__7CMatrixf(s,g_fPI);s->texture=texture;s->vtable=_vt$13CFixModelObj2;return s;}
