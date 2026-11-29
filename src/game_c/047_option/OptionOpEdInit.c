#define OC_REGION_ONLY
#include "047_option.h"
extern int g_bSoftReset;
typedef unsigned long long u64;
typedef struct Msg {int active,style,packet,animation[20];struct Msg*next;} Msg;
typedef struct {int flags;Msg*head;} List;
typedef struct {char header[40];u64 primitive;char tail[96];} Packet;
typedef struct {char prefix[0x140];Packet packets[2][OC_PACKETS];char gap[0x3bf4];int ticks,previous,menu,next,row,history[8];char gap2[0xfc + OC_GROW];int mode,group,selection,position,character,timer,text[2];char gap3[0x24];int abort;List list[OC_LISTS];} Option;
extern Option *ocp;
typedef struct {int unused,id,x,y,width,height;unsigned short type,special;} Command;
typedef struct {Command main,sub[7];} Row;
typedef struct {Command title;Row rows[8];} Menu;
extern Menu ost[8];
typedef struct {char prefix[0x1e1c];int unlocked,opening;char gap[16];int edit[24];} Status;
extern Status gstatus;
extern int oe_scsel_max[12],oped_char2modelno[28],wait_vsync(void);extern void kSndWrapFlush(int);
extern void OptionCsr1Put(int,int),OptionCsr23Put(int,int),OptionAdviceOnOff(int,int,int),OptionSetAnimeCommandFade(int,int,int,int),OCommandMsgSetAnime(int,int,int,int,int,int,int),OptionOpEdInitAnime(int,int,unsigned int,int),OptionAnimeBackElastic(int),OptionAnimeCommandMsg(int),OptionVifTrans(int),KPutsVifTrans(void),OCommandMsgOnOff(int,int,int,int,int),OptionOpEdCommonPut(int);
static inline int Abort(void){if(g_bSoftReset)ocp->abort=1;else if(!ocp->abort)goto z;return 1;z:return 0;}
static inline Command *GetCommand(Menu *menu,int row){return &menu->rows[row].main;}
static inline void Enable(int id,int enabled){if(id>=OC_LISTS)return;if(!gstatus.opening&&id==104){ocp->list[id].flags=0;return;}if(!gstatus.unlocked&&(id==14||id==126)){ocp->list[id].flags=0;return;}ocp->list[id].flags=enabled;}
static inline Packet *GetPacket(int frame,int packet){return (Packet *)((char *)ocp+(frame*OC_FRAME_SIZE+0x140))+packet;}
static inline void SetPrimitive(int frame,int id,int value){if(id<OC_LISTS){Msg *msg=ocp->list[id].head;while(msg){Packet *packet=GetPacket(frame,msg->packet);packet->primitive=value;msg=msg->next;}}}
void OptionOpEdInit(int frame){
 int i,model,first;unsigned int counter,index;Command *command;
 ocp->mode=0;ocp->group=0;ocp->position=oe_scsel_max[0];model=gstatus.edit[ocp->position];
 for(i=0;i<28;i++)if(model==oped_char2modelno[i])break;if(i==28)i=0;
 ocp->text[1]=OC_NO_TEXT;ocp->character=i;ocp->selection=11;ocp->timer=28;ocp->text[0]=OC_NO_TEXT;
 OptionCsr1Put(frame,0);OptionCsr23Put(frame,0);OptionAdviceOnOff(frame,1,4);
 command=GetCommand(&ost[7],0);OptionSetAnimeCommandFade(frame,1,7,command->id+97);OCommandMsgSetAnime(frame,command->id+97,4,48,80,16,20);Enable(command->id+97,1);
 first=0;counter=0;while(counter<OC_FR(18)+1){if(first){frame=wait_vsync();if(Abort())break;}else first=1;
 OptionOpEdInitAnime(frame,0,counter,OC_FR(16));counter++;OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);ocp->ticks++;OptionVifTrans(frame);KPutsVifTrans();kSndWrapFlush(1);}
 OCommandMsgOnOff(frame,ocp->menu,ocp->row,0,1);Enable(command->id+97,1);SetPrimitive(frame,command->id+97,0x31c);
 ocp->list[2].flags=1;
 for(index=44;index<72;index++)Enable(index,1);
 for(index=72;index<96;index++)Enable(index,1);
 Enable(159,1);Enable(170,1);Enable(171,1);Enable(172,1);
 counter=0;while(counter<OC_FR(18)){frame=wait_vsync();if(Abort())break;OptionOpEdCommonPut(frame);OptionOpEdInitAnime(frame,1,counter,OC_FR(16));counter++;OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);ocp->ticks++;OptionVifTrans(frame);KPutsVifTrans();kSndWrapFlush(1);}
}
