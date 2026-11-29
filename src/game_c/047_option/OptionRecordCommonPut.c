#define OC_REGION_ONLY
#include "047_option.h"
typedef unsigned long long u64;
typedef struct Message103 {int active,style,packet;int animation[20];struct Message103 *next;} Message103;
typedef struct List103 {int flags;Message103 *head;} List103;
typedef struct Graphic103 {char pad[8];u64 mode;struct {u64 rgba;char pad[16];} vertex[3];u64 last;char tail[16];} Graphic103;
typedef struct Packet103 {char header[32];Graphic103 graphic;} Packet103;
typedef struct Option103 {char header[0x140];Packet103 packet[2][OC_PACKETS];char gap[0x3bfc];int menu;char gap1[4];int selected;char gap2[0x164 + OC_GROW];List103 list[OC_LISTS];} Option103;
extern Option103 *ocp;
extern struct {char pad[0x1e1c];int unlocked,opening;} gstatus;
typedef struct Command103 {int unused,id,x,y,width,height;unsigned short type,special;} Command103;
typedef struct Menu103 {Command103 title;Command103 rows[8][8];} Menu103;
extern Menu103 ost[8];
#if DW2_REGION == DW2_REGION_FR
#define REC_X5 104
#elif DW2_REGION == DW2_REGION_DE
#define REC_X5 182
#endif
static int record_positions[3][6][2] = {
#if DW2_REGION >= DW2_REGION_FR   /* FR/DE: the last column at x 104 / 182 */
    {{32,72},{112,72},{320,72},{464,72},{640,512},{REC_X5,408}},
    {{32,72},{112,72},{496,72},{312,72},{640,512},{REC_X5,408}},
    {{32,72},{112,72},{640,512},{640,512},{344,72},{REC_X5,408}},
#elif DW2_REGION >= DW2_REGION_EU   /* Europe: the record columns sit at y 72 (PAL screen) */
    {{32,72},{112,72},{320,72},{464,72},{640,512},{152,408}},
    {{32,72},{112,72},{496,72},{312,72},{640,512},{152,408}},
    {{32,72},{112,72},{640,512},{640,512},{344,72},{152,408}},
#elif DW2_REGION >= DW2_REGION_US
 {{32,64},{112,64},{320,64},{464,64},{640,480},{206,376}},
 {{32,64},{112,64},{496,64},{312,64},{640,480},{206,376}},
 {{32,64},{112,64},{640,480},{640,480},{344,64},{206,376}}
#else
 {{72,64},{184,64},{280,64},{448,64},{640,480},{206,376}},
 {{72,64},{184,64},{448,64},{280,64},{640,480},{206,376}},
 {{112,64},{216,64},{640,480},{640,480},{320,64},{206,376}}
#endif
};
extern void OCommandMsgSetPos(int,int,int,int,int),OCommandMsgOnOff(int,int,int,int,int),OptionCsr23FreePut(int,int,int,int,int);
static __inline__ void Enable(int id,int enabled)
{
 if(id>=OC_LISTS)return;
 if(!gstatus.opening&&id==104){ocp->list[id].flags=0;return;}
 if(!gstatus.unlocked&&(id==14||id==126)){ocp->list[id].flags=0;return;}
 ocp->list[id].flags=enabled;
}
static inline Packet103 *GetPacket(int frame,int packet){return (Packet103 *)((char *)ocp+(frame*OC_FRAME_SIZE+0x140))+packet;}
static inline void SetMode(int frame,int id,int mode){if(id<OC_LISTS){Message103 *message=ocp->list[id].head;while(message){Packet103 *p=GetPacket(frame,message->packet);p->graphic.mode=mode;message=message->next;}}}
static __inline__ void SetAlpha(int frame,int id,u64 alpha)
{
 Message103 *message;
 if(id>=OC_LISTS)return;
 message=ocp->list[id].head;
 while(message){
  Graphic103 *p=&GetPacket(frame,message->packet)->graphic;
  u64 a=p->vertex[0].rgba,b=p->vertex[1].rgba,c=p->vertex[2].rgba,d=p->last;
  a=(a&0xffffffff00ffffffULL)|(alpha<<24);b=(b&0xffffffff00ffffffULL)|(alpha<<24);
  c=(c&0xffffffff00ffffffULL)|(alpha<<24);d=(d&0xffffffff00ffffffULL)|(alpha<<24);
  p->vertex[0].rgba=a;p->vertex[1].rgba=b;p->vertex[2].rgba=c;p->last=d;
  message=message->next;
 }
}
void OptionRecordCommonPut(int frame,int mode)
{
 unsigned int i;Command103 *command;
 Enable(mode+129,1);OCommandMsgSetPos(frame,mode+129,16,20,2);SetMode(frame,mode+129,796);
 for(i=56;i<62;i++){Enable(i+97,1);OCommandMsgSetPos(frame,i+97,record_positions[mode][i-56][0],record_positions[mode][i-56][1],0);}
 command=&ost[4].rows[mode][0];
 OCommandMsgOnOff(frame,ocp->menu,ocp->selected,0,1);
 Enable(command->id+97,1);OCommandMsgSetPos(frame,command->id+97,16,20,2);SetMode(frame,command->id+97,796);SetAlpha(frame,command->id+97,128);
#if DW2_REGION >= DW2_REGION_US
 OptionCsr23FreePut(frame,1,340,24,274);
#else
 OptionCsr23FreePut(frame,1,416,24,184);
#endif
}
