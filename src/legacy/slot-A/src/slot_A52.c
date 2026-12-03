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
void vertex_param_set(int id,float x,float y,float z,float rate){VertexList*list=Stg_vanip;if(list){int n=list->count,i;unsigned int*next=list->items;for(i=0;i<n;i++,next++){Vertex*p=DW2_FILE_PTR(Vertex,list,*next);if(DW2_VAN_GOBJ(Obj,p->object)->id==id){p->rate=rate;p->z=z;p->y=y;p->x=x;}}}}
#else
void vertex_param_set(int id,float x,float y,float z,float rate){VertexList*list=Stg_vanip;if(list){int n=list->count,i;Vertex**next=list->items;for(i=0;i<n;i++,next++){Vertex*p=*next;if(p->object->id==id){p->rate=rate;p->z=z;p->y=y;p->x=x;}}}}
#endif
