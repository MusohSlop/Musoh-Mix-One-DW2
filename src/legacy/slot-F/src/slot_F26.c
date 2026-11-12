typedef struct{float matrix[16];char extra[16];}Source;
typedef struct{float matrix[3][16];}Destination;
typedef struct{int pad[4];int count;}Header;
typedef struct{Header*header;}Model;
typedef struct{char pad[264];Destination*previous[2];Source*source;Model*model;int index;}Obj;
extern void *__opRA3_A3_f__7CMatrix(void*);
extern void sceVu0CopyMatrix(void*,void*);
void SetPrevMatrix__13CBaseModelObj(Obj*s){int i;Destination*p=s->previous[s->index];for(i=0;i<s->model->header->count;i++){sceVu0CopyMatrix(p[i].matrix,__opRA3_A3_f__7CMatrix(s->source[i].matrix));}}
