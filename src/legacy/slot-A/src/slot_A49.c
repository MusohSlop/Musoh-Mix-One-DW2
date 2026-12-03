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
int check_leader_killed_player(u8*p){int result=1;if(p[53]<145){if(*(unsigned short*)(unit_group+p[53]*5344+24)!=0x9000)result=0;}else result=p[51]==maindata[0x3e38];return result;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* p + 76: the group's Def (DW2_REL32 on x86-64) */
int check_leader_ride_horse(u8*p){if(p[53]<145)return unit_group[p[53]*5344+22]==4;else{u8*q=DW2_REL_AT(u8,p+76);return (unsigned int)(q[17]-4)<2;}}
#else
int check_leader_ride_horse(u8*p){if(p[53]<145)return unit_group[p[53]*5344+22]==4;else{u8*q=*(u8**)(p+76);return (unsigned int)(q[17]-4)<2;}}
#endif
void link_van_with_gob(void){if(Stg_vanip){Obj*p=pGobjHead;Vertex**next=Stg_vanip->items;while(p){if(p->flags&0x10000){(*next)->object=p;next++;}p=p->next;}pEvent_flags=0;}}
