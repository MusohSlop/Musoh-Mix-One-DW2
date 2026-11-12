typedef unsigned char u8;
extern u8 *unit_group;
extern u8 maindata[];
typedef struct Obj {int prefix;struct Obj *next;u8 pad[19];u8 id;unsigned int flags;} Obj;
typedef struct Vertex {u8 prefix[12];Obj*object;u8 pad[12];float rate,unused,x,y,z;} Vertex;
typedef struct {int count;Vertex *items[1];} VertexList;
extern VertexList*Stg_vanip;
extern Obj*pGobjHead;
extern Vertex*pEvent_flags;
extern u8 *Stg_tanip,*Stg_free_objp;
void event_flag_on(int id){VertexList*list=Stg_vanip;if(list){Obj*object=pGobjHead;int count=list->count;while(object&&object->id!=id)object=object->next;if(object){Vertex**next=list->items;int i=0;for(;i<count;i++,next++){if((*next)->object==object){pEvent_flags=*next;break;}}object->flags|=0x20000;}}}
