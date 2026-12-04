extern void MEMFREE(void*);
typedef unsigned int u32;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): a motion keeps its header as the file has it: each frame word (count of them from 0x20) keeps the
   frame's offset from the word itself (include/dw2_fileptr.h, DW2_REL32_IN; CMotionData::Create and Read store
   them so) and reads and converts like the pointer; 0 stays a null pointer */
typedef struct{u32 unused[7];u32 count;int offsets[1];}Header;
#else
typedef struct{u32 unused[7];u32 count;void* offsets[1];}Header;
#endif
typedef struct{Header*data;int alias;}Motion;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
void Create__11CMotionDataPUI80(Motion*s,Header*data){unsigned i;if(!s->alias&&s->data){MEMFREE(s->data);s->data=0;}s->data=data;s->alias=1;for(i=0;i<s->data->count;i++)s->data->offsets[i]=(int)((char*)s->data+16*(u32)s->data->offsets[i]-(char*)&s->data->offsets[i]);}
#else
void Create__11CMotionDataPUI80(Motion*s,Header*data){unsigned i;if(!s->alias&&s->data){MEMFREE(s->data);s->data=0;}s->data=data;s->alias=1;for(i=0;i<s->data->count;i++)s->data->offsets[i]=(void*)((char*)s->data+16*(u32)s->data->offsets[i]);}
#endif
