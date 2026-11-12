typedef struct{float matrix[16];void*model;int active,extra;void*vtable;int texture;}Obj;
extern char _vt$12CFixModelObj[],_vt$13CFixModelObj2[];
extern float g_fPI;
extern void Unit__7CMatrix(void*),RotateX__7CMatrixf(void*,float),SetDefaultMatrix__12CFixModelObj(void*);
Obj*__13CFixModelObj2P10CModelDatai(Obj*s,void*model,int texture){s->vtable=_vt$12CFixModelObj;Unit__7CMatrix(s);s->model=model;s->active=1;s->extra=0;if(model)SetDefaultMatrix__12CFixModelObj(s);else RotateX__7CMatrixf(s,g_fPI);s->texture=texture;s->vtable=_vt$13CFixModelObj2;return s;}
