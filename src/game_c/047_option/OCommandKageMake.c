#define OC_REGION_ONLY
#include "047_option.h"
#if DW2_REGION >= DW2_REGION_EU
#define OC_ROW_PITCH 32   /* menu row pitch (PAL screen) */
#else
#define OC_ROW_PITCH 28
#endif
typedef unsigned long long u64;
struct Message639 {int active,style,packet,animation[20];struct Message639 *next;};
struct Vertex639 {u64 rgba,uv,xyz;};
struct Payload639 {u64 texture,primitive;struct Vertex639 vertex[4];};
struct Packet639 {char header[32];struct Payload639 payload;};
struct List639 {int active;struct Message639 *head;};
struct Option639 {char header[320];struct Packet639 packets[2][OC_PACKETS];char gap[(0x38eec + OC_GROW)-0x35180];struct List639 lists[OC_LISTS];struct Message639 pool[OC_PACKETS];};
struct Command639 {int count,id,type,y,width,height;unsigned short flags,special;};
extern struct Option639 *ocp;
extern struct {char prefix[0x1e1c];int unlocked,opening;}gstatus;
extern void OCommandMsgSetPos(int,int,int,int,int),OCommandMsgSetPosMcps2(int,int,int,int,int,int);
static __inline__ void Clone639(int frame,int source_id,int target_id,int first){
 struct Message639 *source=ocp->lists[source_id].head;
 struct Message639 *destination,*last;
 struct List639 *target=&ocp->lists[target_id];
 target->head=&ocp->pool[first];target->active=1;
 destination=target->head;
 last=destination;
 for(;source;source=source->next,destination=destination->next){
  struct Packet639 *base=ocp->packets[frame];
  struct Packet639 *from=&base[source->packet],*to=&base[destination->packet];
  destination->next=destination+1;destination->active=1;destination->style=1;last=destination;
  *to=*from;
 }
 last->next=0;
}
static __inline__ void Shade639(struct Payload639*p,u64 color){p->vertex[0].rgba=color;p->vertex[1].rgba=color;p->vertex[2].rgba=color;p->vertex[3].rgba=color;}
void OCommandKageMake(int frame,struct Command639 *command){
 int width,height;struct Message639 *message;
 Clone639(frame,command->id+97,96,96);
 width=command->width;height=command->height;
 if(!gstatus.opening&&command->id<9&&command->id>=7)height-=OC_ROW_PITCH;
 if(!gstatus.unlocked&&command->id<32&&command->id>=29)height-=OC_ROW_PITCH;
#if DW2_PLATFORM == DW2_PLATFORM_PC
 {
  extern int PcOptionRowPage(int);   /* port/include/pc_option_rows.h: the PC build's rows on the SOUND page */
  if(!gstatus.unlocked&&PcOptionRowPage(command->id)==3)height-=OC_ROW_PITCH;   /* they move up with DEFAULT and EXIT */
  if(!gstatus.opening&&PcOptionRowPage(command->id)==0)height-=OC_ROW_PITCH;    /* MODIFICATIONS, below OPENING EDIT */
 }
#endif
 OCommandMsgSetPos(frame,command->id+97,width-1,height-1,command->type);
 OCommandMsgSetPosMcps2(frame,96,width+2,height+2,command->type,command->id+97==102);
 for(message=ocp->lists[96].head;message;message=message->next){
  struct Payload639 *payload=&ocp->packets[frame][message->packet].payload;
  Shade639(payload,0x180101010ULL);
 }
}
