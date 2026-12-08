#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits */
#else
#define DW2_SLOT(lv) (lv)          /* the PS2: the byte (a legacy unit has no include path) */
#define DW2_SLOT_SET(lv, v) ((lv) = (v))
#define DW2_FIELD_SLOTS 145
#endif
typedef unsigned char u8;
extern u8 *unit_group;
extern u8 maindata[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the game object's list and pobj pointers (general_object_clip2's Gobject) */
typedef struct Obj {struct Obj *prev;struct Obj *next;void *dw2_pobj;u8 pad[15];u8 id;unsigned int flags;} Obj;
/* a unit group is 0x1730 bytes on x86-64 (unit_algo_one.c's UnitGroup) */
#define DW2_GROUP_BYTES (__SIZEOF_POINTER__ == 8 ? 0x1730 : 5344)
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
int check_leader_killed_player(u8*p){int result=1;if(p[53]<145){if(*(unsigned short*)(unit_group+DW2_SLOT(p[53])*DW2_GROUP_BYTES+24)!=0x9000)result=0;}else result=p[51]==maindata[0x3e38];return result;}
#else
int check_leader_killed_player(u8*p){int result=1;if(p[53]<145){if(*(unsigned short*)(unit_group+p[53]*5344+24)!=0x9000)result=0;}else result=p[51]==maindata[0x3e38];return result;}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* p + 76: the group's Def (DW2_REL32 on x86-64) */
int check_leader_ride_horse(u8*p){if(p[53]<145)return unit_group[DW2_SLOT(p[53])*DW2_GROUP_BYTES+22]==4;else{u8*q=DW2_REL_AT(u8,p+76);return (unsigned int)(q[17]-4)<2;}}
#else
int check_leader_ride_horse(u8*p){if(p[53]<145)return unit_group[p[53]*5344+22]==4;else{u8*q=*(u8**)(p+76);return (unsigned int)(q[17]-4)<2;}}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void link_van_with_gob(void){if(Stg_vanip){Obj*p=pGobjHead;unsigned int*next=Stg_vanip->items;while(p){if(p->flags&0x10000){DW2_FILE_PTR(Vertex,Stg_vanip,*next)->object=DW2_VAN_GOBJ_WORD(p);next++;}p=p->next;}pEvent_flags=0;}}
#else
void link_van_with_gob(void){if(Stg_vanip){Obj*p=pGobjHead;Vertex**next=Stg_vanip->items;while(p){if(p->flags&0x10000){(*next)->object=p;next++;}p=p->next;}pEvent_flags=0;}}
#endif
