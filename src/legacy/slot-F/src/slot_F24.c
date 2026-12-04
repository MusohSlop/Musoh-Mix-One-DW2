typedef struct __attribute__((aligned(8))){float f[4];}Vector;
typedef struct{char pad[80];Vector min,max;}Header;
typedef struct{Header*header;}Model;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
typedef struct{char pad[328];Model*model;int index;}Obj;
#else
typedef struct{char pad[276];Model*model;int index;}Obj;
#endif
extern void __aml__7CVectorRC7CMatrix(Vector*,void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
void GetBoundingBox__13CBaseModelObjR7CVectorT1(Obj*s,Vector*min,Vector*max){*min=s->model->header->min;*max=s->model->header->max;__aml__7CVectorRC7CMatrix(min,(char*)s+112+64*s->index);__aml__7CVectorRC7CMatrix(max,(char*)s+112+64*s->index);}
#else
void GetBoundingBox__13CBaseModelObjR7CVectorT1(Obj*s,Vector*min,Vector*max){*min=s->model->header->min;*max=s->model->header->max;__aml__7CVectorRC7CMatrix(min,(char*)s+96+64*s->index);__aml__7CVectorRC7CMatrix(max,(char*)s+96+64*s->index);}
#endif
