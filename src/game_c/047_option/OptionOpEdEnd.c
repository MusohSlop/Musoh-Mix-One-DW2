#define OC_REGION_ONLY
#include "047_option.h"
struct Message170{int active,style,packet,animation[20];struct Message170*next;};
struct List170{int flags;struct Message170*head;};
struct Option170{char p0[OC_OFS(0x38d70)];int ended;unsigned ticks;char p1[OC_OFS(0x38ee8 + OC_GROW)-OC_OFS(0x38d78)];int abort;struct List170 list[OC_LISTS];char p2[OC_OFS(0x4af14 + OC_GROW)-OC_OFS(0x39454 + OC_GROW)];int effect[24];};
struct Command170{int unused,id,arg,y,xpos,ypos;unsigned short type,special;};
struct Menu170{struct Command170 title,row[8][8];};
extern struct Option170*ocp;extern struct Menu170 ost[8];
extern struct{char p[0x1e1c];int unlocked,opening;}gstatus;
extern int g_bSoftReset,wait_vsync(void),kSndWrapFlush(int);
extern void OptionAdviceOnOff(int,int,int),OptionOpEdCommonPut(int),OptionOpEdInitAnime(int,int,int,int),OptionAnimeBackElastic(int),OptionAnimeCommandMsg(int),OptionVifTrans(int),KPutsVifTrans(void),OptionOpEdKPuts(int),OptionSetAnimeCommandFade(int,int,int,int),OCommandMsgSetAnime(int,int,int,int,int,int,int);
static inline int Abort170(void){if(g_bSoftReset)ocp->abort=1;else if(!ocp->abort)goto z;return 1;z:return 0;}
static inline void Enable170(int id,int on){if(id>=OC_LISTS)return;if(!gstatus.opening&&id==104){ocp->list[id].flags=0;return;}if(!gstatus.unlocked&&(id==14||id==126)){ocp->list[id].flags=0;return;}ocp->list[id].flags=on;}
static inline void Effect170(unsigned id,int on){if(id<24)ocp->effect[id]=on;}
#define Minimum170(a,b) ((a)<(b)?(a):(b))
static inline struct Command170*GetCommand170(struct Menu170*menu,int row){return &menu->row[row][0];}
void OptionOpEdEnd(int frame){
 unsigned i,index;int first;struct Command170*command;
 OptionAdviceOnOff(frame,0,65535);
 for(i=0;i<OC_FR(18);i++){
  frame=wait_vsync();if(Abort170())break;
  OptionOpEdCommonPut(frame);OptionOpEdInitAnime(frame,1,OC_FR(16)-Minimum170(OC_FR(16),i),OC_FR(16));
  OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);ocp->ticks++;OptionVifTrans(frame);KPutsVifTrans();kSndWrapFlush(1);
 }
 OptionOpEdKPuts(0);ocp->list[2].flags=0;
 for(index=44;index<72;index++)Enable170(index,0);
 for(index=72;index<96;index++)Enable170(index,0);
 for(index=62;index<76;index++)Enable170(index+97,0);
 for(index=0;index<16;index++)Effect170(index,0);
 command=GetCommand170(&ost[7],0);
 OptionSetAnimeCommandFade(frame,2,7,command->id+97);
 OCommandMsgSetAnime(frame,command->id+97,3,16,20,48,80);Enable170(command->id+97,1);
 first=0;
 for(i=0;i<OC_FR(18)+1;i++){
  if(first){frame=wait_vsync();if(Abort170())break;}else first=1;
  OptionOpEdInitAnime(frame,0,OC_FR(16)-Minimum170(OC_FR(16),i),OC_FR(16));OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);ocp->ticks++;OptionVifTrans(frame);KPutsVifTrans();kSndWrapFlush(1);
 }
}
