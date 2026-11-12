typedef struct FobjDataEntry {unsigned int offset;unsigned char count;unsigned char unknown[3];} FobjDataEntry;
typedef struct FobjHeader {void *prev,*next;int id;unsigned char unknown[0x2c];void *data;int count;} FobjHeader;
extern unsigned char *Stg_objp;
extern void init_object_packet(void *,int,int);
extern FobjHeader *GetFobjHeader(int);
void OpenFobjectData(void *unused,int count){int i=0;FobjDataEntry *entry=(FobjDataEntry *)Stg_objp;for(;i<count;i++,entry++){unsigned offset=entry->offset;unsigned char*base=Stg_objp;unsigned char *data=(unsigned char*)(offset+(unsigned)base);int num=entry->count;FobjHeader *object;if(num)init_object_packet(data,num,0);object=GetFobjHeader(i);if(object){object->data=data;object->count=entry->count;}}}
