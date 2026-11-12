extern void MEMFREE(void*);
typedef unsigned int u32;
typedef struct{u32 magic;u32 unused[6];u32 count;void* offsets[1];}Header;
typedef struct{Header*data;int alias;}Motion;
extern int Read__2FUPCcPPUI80Pib(const char*,void**,int*,int);
extern void Trace__FPCce(const char*,...);
int Read__11CMotionDataPCc(Motion*s,const char*name){unsigned i;int size;if(!s->alias&&s->data){MEMFREE(s->data);s->data=0;}s->alias=0;size=0;if(!Read__2FUPCcPPUI80Pib(name,(void**)&s->data,&size,1))return 0;if(s->data->magic!=0x32444f54){Trace__FPCce("(CMotionData::Read) Not TOD2 file !!!\n");return 0;}for(i=0;i<s->data->count;i++)s->data->offsets[i]=(void*)((char*)s->data+16*(u32)s->data->offsets[i]);return 1;}
