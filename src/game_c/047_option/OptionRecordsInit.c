#define OC_REGION_ONLY
#include "047_option.h"
#if DW2_REGION >= DW2_REGION_EU
#define OC_ROW_PITCH 32   /* menu row pitch (PAL screen) */
#else
#define OC_ROW_PITCH 28
#endif
#if DW2_REGION >= DW2_REGION_EU
#define OC_SEAT_Y 104   /* records window (PAL screen) */
#define OC_SEAT_H 286
#define OC_SEAT_T 26
#else
#define OC_SEAT_Y 96
#define OC_SEAT_H 264
#define OC_SEAT_T 32
#endif
typedef struct Msg131 {int active,style,packet,animation[20];struct Msg131*next;} Msg131;
typedef struct List131 {int flags;Msg131*head;} List131;
typedef struct Option131 {char pad[OC_OFS(0x38d70)];int ended,ticks;char gap[0x54];int text[OC_TEXT_COUNT],window;char gap2[0xec];int abort;List131 list[OC_LISTS];} Option131;
typedef struct Command131 {int unused,id,x,y,width,height;unsigned short type,special;} Command131;
typedef struct Row131 {Command131 main,sub[7];} Row131;
typedef struct Menu131 {Command131 title;Row131 rows[8];} Menu131;
extern Option131 *ocp;
extern Menu131 ost[8];
extern struct {char header[0x80];unsigned int record[3];} gstatus;
extern char *ostage_name[11];
extern int g_bSoftReset,wait_vsync(void),kSndWrapFlush(int);
extern void OptionCsr1Put(int,int),OptionCsr23Put(int,int),OptionAdviceOnOff(int,int,int);
extern void OptionSetAnimeCommandFade(int,int,int,int),OCommandMsgSetAnime(int,int,int,int,int,int,int);
extern void KPutsPlconClear(int),ORecordKPutsEria(OC_RECORD_PARAMS),ORecordKPuts(OC_RECORD_PARAMS),KPutsPlMozaikuOnOff(int,int),KPutsPlAnimeSet(int,int,int),KWindowBCol(int);
extern int KPuts(const char*),KPutsSeatXYWHT(int,int,int,int,int);
extern void OptionAnimeBackElastic(int),OptionAnimeCommandMsg(int),OptionVifTrans(int),KPutsVifTrans(void);
static __inline__ int Abort(void){if(g_bSoftReset)ocp->abort=1;else if(!ocp->abort)goto z;return 1;z:return 0;}
static __inline__ void ClearText(void){unsigned int i;for(i=0;i<OC_TEXT_COUNT;i++)KPutsPlconClear(ocp->text[i]);}
static __inline__ void PutText(int category,unsigned int record)
{unsigned int i;
#if DW2_REGION >= DW2_REGION_US
 unsigned int j;
 ClearText();ORecordKPutsEria(category,OC_TEXT_STAGE,0);
#else
 ClearText();ORecordKPutsEria(category,OC_TEXT_STAGE);
#endif
 ocp->text[OC_TEXT_STAGE]=KPuts(ostage_name[record]);KPutsPlMozaikuOnOff(ocp->text[OC_TEXT_STAGE],1);
#if DW2_REGION >= DW2_REGION_US
 for(i=0;i<10;i++)for(j=0;j<4;j++){ORecordKPutsEria(category,i,j);ORecordKPuts(category,i,j);}
#else
 for(i=0;i<10;i++){ORecordKPutsEria(category,i);ORecordKPuts(category,i);}
#endif
}
static __inline__ Command131 *GetCommand(Menu131 *menu,int row){return &menu->rows[row].main;}
void OptionRecordsInit(int frame,int category)
{
 unsigned int i=0,record;Command131 *command;int first;
 OptionCsr1Put(frame,0);OptionCsr23Put(frame,0);OptionAdviceOnOff(frame,0,65535);
 command=GetCommand(&ost[4],category);
 OptionSetAnimeCommandFade(frame,1,4,command->id+97);
 OCommandMsgSetAnime(frame,command->id+97,4,48,category*OC_ROW_PITCH+80,16,20);
 for(;i<OC_TEXT_COUNT;i++)ocp->text[i]=OC_NO_TEXT;
 gstatus.record[category]%=11;record=gstatus.record[category];
 PutText(category,record);
 for(i=0;i<OC_TEXT_COUNT;i++)KPutsPlAnimeSet(ocp->text[i],1,i+OC_FR(16));
 KWindowBCol(4);ocp->window=KPutsSeatXYWHT(0,OC_SEAT_Y,640,OC_SEAT_H,OC_SEAT_T);KWindowBCol(0);
 first=0;
 while(ocp->list[command->id+97].head->animation[10]){
  if(first){frame=wait_vsync();if(Abort())break;}else first=1;
  OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);ocp->ticks++;
  OptionVifTrans(frame);KPutsVifTrans();kSndWrapFlush(1);
 }
}
