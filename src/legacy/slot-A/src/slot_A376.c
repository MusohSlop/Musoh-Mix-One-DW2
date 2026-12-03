typedef unsigned char u8;
extern u8 *unit_group;
extern u8 maindata[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the game object's list and pobj pointers (general_object_clip2's Gobject) */
typedef struct Obj {struct Obj *prev;struct Obj *next;void *dw2_pobj;u8 pad[15];u8 id;unsigned int flags;} Obj;
#else
typedef struct Obj {int prefix;struct Obj *next;u8 pad[19];u8 id;unsigned int flags;} Obj;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC (64-bit): the stage file's words (include/dw2_fileptr.h): items[i] from the list, object the game object's word */
typedef struct Vertex {u8 prefix[12];unsigned int object;u8 pad[12];float rate,unused,x,y,z;} Vertex;
typedef struct {int count;unsigned int items[1];} VertexList;
#else
typedef struct Vertex {u8 prefix[12];Obj*object;u8 pad[12];float rate,unused,x,y,z;} Vertex;
typedef struct {int count;Vertex *items[1];} VertexList;
#endif
extern VertexList*Stg_vanip;
extern Obj*pGobjHead;
extern Vertex*pEvent_flags;
extern u8 *Stg_tanip,*Stg_free_objp;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void event_flag_on(int id){VertexList*list=Stg_vanip;if(list){Obj*object=pGobjHead;int count=list->count;while(object&&object->id!=id)object=object->next;if(object){unsigned int*next=list->items;int i=0;for(;i<count;i++,next++){if(DW2_VAN_GOBJ(Obj,DW2_FILE_PTR(Vertex,list,*next)->object)==object){pEvent_flags=DW2_FILE_PTR(Vertex,list,*next);break;}}object->flags|=0x20000;}}}
#else
void event_flag_on(int id){VertexList*list=Stg_vanip;if(list){Obj*object=pGobjHead;int count=list->count;while(object&&object->id!=id)object=object->next;if(object){Vertex**next=list->items;int i=0;for(;i<count;i++,next++){if((*next)->object==object){pEvent_flags=*next;break;}}object->flags|=0x20000;}}}
#endif
