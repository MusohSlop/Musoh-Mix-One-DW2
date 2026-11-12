typedef struct __attribute__((aligned(8))){float f[4];}Vector;
typedef struct{char pad[80];Vector min,max;}Header;
typedef struct{Header*header;}Model;
typedef struct{char pad[276];Model*model;int index;}Obj;
extern void __aml__7CVectorRC7CMatrix(Vector*,void*);
void GetBoundingBox__13CBaseModelObjR7CVectorT1(Obj*s,Vector*min,Vector*max){*min=s->model->header->min;*max=s->model->header->max;__aml__7CVectorRC7CMatrix(min,(char*)s+96+64*s->index);__aml__7CVectorRC7CMatrix(max,(char*)s+96+64*s->index);}
