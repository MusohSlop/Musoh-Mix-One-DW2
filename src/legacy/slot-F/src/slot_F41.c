extern void MEMFREE(void*);
typedef unsigned int u32;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): a motion keeps its header as the file has it: each frame word (count of them from 0x20) keeps the
   frame's offset from the word itself (include/dw2_fileptr.h, DW2_REL32_IN; CMotionData::Create and Read store
   them so) and reads and converts like the pointer; 0 stays a null pointer */
typedef struct{u32 magic;u32 unused[6];u32 count;int offsets[1];}Header;
#else
typedef struct{u32 magic;u32 unused[6];u32 count;void* offsets[1];}Header;
#endif
typedef struct{Header*data;int alias;}Motion;
extern int Read__2FUPCcPPUI80Pib(const char*,void**,int*,int);
extern void Trace__FPCce(const char*,...);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
int Read__11CMotionDataPCc(Motion*s,const char*name){unsigned i;int size;if(!s->alias&&s->data){MEMFREE(s->data);s->data=0;}s->alias=0;size=0;if(!Read__2FUPCcPPUI80Pib(name,(void**)&s->data,&size,1))return 0;if(s->data->magic!=0x32444f54){Trace__FPCce("(CMotionData::Read) Not TOD2 file !!!\n");return 0;}for(i=0;i<s->data->count;i++)s->data->offsets[i]=(int)((char*)s->data+16*(u32)s->data->offsets[i]-(char*)&s->data->offsets[i]);return 1;}
#else
int Read__11CMotionDataPCc(Motion*s,const char*name){unsigned i;int size;if(!s->alias&&s->data){MEMFREE(s->data);s->data=0;}s->alias=0;size=0;if(!Read__2FUPCcPPUI80Pib(name,(void**)&s->data,&size,1))return 0;if(s->data->magic!=0x32444f54){Trace__FPCce("(CMotionData::Read) Not TOD2 file !!!\n");return 0;}for(i=0;i<s->data->count;i++)s->data->offsets[i]=(void*)((char*)s->data+16*(u32)s->data->offsets[i]);return 1;}
#endif
