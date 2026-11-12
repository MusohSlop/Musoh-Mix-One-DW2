extern void MEMFREE(void*);
typedef unsigned int u32;
typedef struct{u32 unused[7];u32 count;void* offsets[1];}Header;
typedef struct{Header*data;int alias;}Motion;
void Create__11CMotionDataPUI80(Motion*s,Header*data){unsigned i;if(!s->alias&&s->data){MEMFREE(s->data);s->data=0;}s->data=data;s->alias=1;for(i=0;i<s->data->count;i++)s->data->offsets[i]=(void*)((char*)s->data+16*(u32)s->data->offsets[i]);}
