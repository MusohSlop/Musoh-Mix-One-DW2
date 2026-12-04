typedef struct FobjDataEntry {unsigned int offset;unsigned char count;unsigned char unknown[3];} FobjDataEntry;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): 032_fobcon.h FobjHeader, its bounds 16-aligned and its blocks pointer at 0x40: the data at 0x50 */
typedef struct FobjHeader {void *prev,*next;int id,block_count;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char bounds[0x20];void *blocks;int flags;void *data;int count;} FobjHeader;
#else
typedef struct FobjHeader {void *prev,*next;int id;unsigned char unknown[0x2c];void *data;int count;} FobjHeader;
#endif
extern unsigned char *Stg_objp;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the stage number comes in unused (slot_B_openfobj), the textures argument is a pointer,
   and the object data's address is summed in a pointer-sized integer */
extern void init_object_packet(void *,int,void *);
extern FobjHeader *GetFobjHeader(int);
void OpenFobjectData(int unused,int count){int i=0;FobjDataEntry *entry=(FobjDataEntry *)Stg_objp;for(;i<count;i++,entry++){unsigned offset=entry->offset;unsigned char*base=Stg_objp;unsigned char *data=(unsigned char*)(offset+(__UINTPTR_TYPE__)base);int num=entry->count;FobjHeader *object;if(num)init_object_packet(data,num,0);object=GetFobjHeader(i);if(object){object->data=data;object->count=entry->count;}}}
#else
extern void init_object_packet(void *,int,int);
extern FobjHeader *GetFobjHeader(int);
void OpenFobjectData(void *unused,int count){int i=0;FobjDataEntry *entry=(FobjDataEntry *)Stg_objp;for(;i<count;i++,entry++){unsigned offset=entry->offset;unsigned char*base=Stg_objp;unsigned char *data=(unsigned char*)(offset+(unsigned)base);int num=entry->count;FobjHeader *object;if(num)init_object_packet(data,num,0);object=GetFobjHeader(i);if(object){object->data=data;object->count=entry->count;}}}
#endif
