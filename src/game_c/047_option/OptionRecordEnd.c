#define OC_REGION_ONLY
#include "047_option.h"
typedef struct Msg131 {int active,style,packet,animation[20];struct Msg131*next;} Msg131;
typedef struct List131 {int flags;Msg131*head;} List131;
typedef struct Option131 {char pad[OC_OFS(0x38d70)];int ended,ticks;char gap[0x54];int text[OC_TEXT_COUNT],window;char gap2[0xec];int abort;List131 list[OC_LISTS];} Option131;
typedef struct Command131 {int unused,id,x,y,width,height;unsigned short type,special;} Command131;
typedef struct Row131 {Command131 main,sub[7];} Row131;
typedef struct Menu131 {Command131 title;Row131 rows[8];} Menu131;
extern Option131 *ocp;
extern Menu131 ost[8];
extern struct {char header[0x1e1c];int unlocked,opening;} gstatus;
extern char *ostage_name[11];
extern int g_bSoftReset,wait_vsync(void),kSndWrapFlush(int);
extern void OptionCsr1Put(int,int),OptionCsr23Put(int,int),OptionAdviceOnOff(int,int,int);
extern void OptionSetAnimeCommandFade(int,int,int,int),OCommandMsgSetAnime(int,int,int,int,int,int,int);
extern void KPutsPlconClear(int),ORecordKPutsEria(OC_RECORD_PARAMS),ORecordKPuts(OC_RECORD_PARAMS),KPutsPlMozaikuOnOff(int,int),KPutsPlAnimeSet(int,int,int),KWindowBCol(int);
extern int KPuts(const char*),KPutsSeatXYWHT(int,int,int,int,int);
extern void OptionAnimeBackElastic(int),OptionAnimeCommandMsg(int),OptionVifTrans(int),KPutsVifTrans(void);
static __inline__ int Abort(void){if(g_bSoftReset)ocp->abort=1;else if(!ocp->abort)goto z;return 1;z:return 0;}
extern void OptionCsr23FreePut(int,int,int,int,int),KPutsSeatNoClear(int),KPutsClear(void),KPutsStandard(void);
static __inline__ Command131 *GetCommand(Menu131 *menu,int row){return &menu->rows[row].main;}
static __inline__ void Enable(int id,int enabled){
 if(id>=OC_LISTS)return;
 if(!gstatus.opening&&id==104){ocp->list[id].flags=0;return;}
 if(!gstatus.unlocked&&(id==14||id==126)){ocp->list[id].flags=0;return;}
 ocp->list[id].flags=enabled;
}
void OptionRecordEnd(int frame,int category)
{
 unsigned int i;int first;Command131 *command;
 OptionCsr23FreePut(frame,0,416,24,184);OptionAdviceOnOff(frame,0,65535);
 for(i=56;i<62;i++)Enable(i+97,0);
 for(i=0;i<OC_TEXT_STAGE;i++){
  KPutsPlAnimeSet(ocp->text[i],2,i+OC_FR(16));KPutsPlAnimeSet(ocp->text[i],3,i+OC_FR(16));ocp->text[i]=OC_NO_TEXT;
 }
 KPutsPlconClear(ocp->text[OC_TEXT_STAGE]);ocp->text[OC_TEXT_STAGE]=OC_NO_TEXT;
 KPutsSeatNoClear(ocp->window);ocp->window=4;
 command=GetCommand(&ost[4],category);
 OptionSetAnimeCommandFade(frame,2,4,command->id+97);
 OCommandMsgSetAnime(frame,command->id+97,3,16,20,command->width-1,command->height-1);
 first=0;
 while(ocp->list[command->id+97].head->animation[10]){
  if(first){frame=wait_vsync();if(Abort())break;}else first=1;
  OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);ocp->ticks++;
  OptionVifTrans(frame);KPutsVifTrans();kSndWrapFlush(1);
 }
 KPutsClear();KPutsStandard();
}
