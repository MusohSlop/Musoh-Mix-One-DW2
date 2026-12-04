typedef struct{float matrix[16];char extra[16];}Source;
typedef struct{float matrix[3][16];}Destination;
typedef struct{int pad[4];int count;}Header;
typedef struct{Header*header;}Model;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
typedef struct{char pad[0x130];Destination*previous[2];Source*source;Model*model;int index;}Obj;
#else
typedef struct{char pad[264];Destination*previous[2];Source*source;Model*model;int index;}Obj;
#endif
extern void *__opRA3_A3_f__7CMatrix(void*);
extern void sceVu0CopyMatrix(void*,void*);
void SetPrevMatrix__13CBaseModelObj(Obj*s){int i;Destination*p=s->previous[s->index];for(i=0;i<s->model->header->count;i++){sceVu0CopyMatrix(p[i].matrix,__opRA3_A3_f__7CMatrix(s->source[i].matrix));}}
