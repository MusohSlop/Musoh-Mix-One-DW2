#define OC_REGION_ONLY
#include "047_option.h"
#if DW2_REGION == DW2_REGION_FR
#define SA_TITLE_X 164   /* FR: title moves to x 164 */
#elif DW2_REGION == DW2_REGION_DE
#define SA_TITLE_X 200
#else
#define SA_TITLE_X 112
#endif
typedef struct Msg {int active,style,packet,animation[20];struct Msg*next;} Msg;
typedef struct {int flags;Msg*head;} List;
typedef struct {char prefix[OC_OFS(0x38d74)];int ticks,previous,menu,next,row,history[8];char gap[0xf4 + OC_GROW];int text[2],seat;char gap2[64];int abort;List list[OC_LISTS];char gap3[OC_OFS(0x39454 + OC_GROW + 0xed4)-OC_OFS(0x39454 + OC_GROW)];int busy;} Option;
extern Option *ocp;
typedef struct {int unused,id,x,y,width,height;unsigned short type,special;} Command;
typedef struct {Command main,sub[7];} Row;
typedef struct {Command title;Row rows[8];} Menu;
extern Menu ost[8];
typedef struct {char pad[12];int x0,y0;char tail[24];} Image;extern Image oid[96];
extern int wait_vsync(void);extern void kSndWrapFlush(int);extern int g_bSoftReset;
extern void KPutsPlconClear(int),KPutsSeatFlagChg(int,int),OptionAdviceOnOff(int,int,int),OCommandMsgSetAnime(int,int,int,int,int,int,int),OptionSetAnimeCommandFade(int,int,int,int),OptionAnimeBackElastic(int),OptionAnimeCommandMsg(int),OptionVifTrans(int),KPutsVifTrans(void);
static inline int Abort(void){if(g_bSoftReset)ocp->abort=1;else if(!ocp->abort)goto z;return 1;z:return 0;}
static inline Command *GetCommand(Menu *menu,int row){return &menu->rows[row].main;}
void OptionScreenAdjustEnd(int frame){
 int i,first;Command *command;List *list;
 KPutsPlconClear(ocp->text[0]);KPutsPlconClear(ocp->text[1]);KPutsSeatFlagChg(ocp->seat,0);
 ocp->text[0]=ocp->text[1]=OC_NO_TEXT;ocp->seat=4;OptionAdviceOnOff(frame,0,65535);
 for(i=15;i<39;i++)OCommandMsgSetAnime(frame,i,1,65535,0,0,0);
 for(i=39;i<44;i++)OCommandMsgSetAnime(frame,i,5,oid[i].x0,oid[i].y0,oid[i].x0+640,oid[i].y0);
 first=0;
 while(ocp->busy){
  if(first){frame=wait_vsync();if(Abort())break;}else first=1;
  OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);ocp->ticks++;OptionVifTrans(frame);KPutsVifTrans();kSndWrapFlush(1);
 }
 list=&ocp->list[15];for(i=23;i>=0;i--,list++)list->flags=0;
 list=&ocp->list[39];for(i=4;i>=0;i--,list++)list->flags=0;
 {unsigned int index;for(index=0;index<8&&(command=GetCommand(&ost[6],index))->id!=76;index++)ocp->list[command->id+97].flags=0;}
 command=GetCommand(&ost[0],5);
 OptionSetAnimeCommandFade(frame,2,0,command->id+97);
 OCommandMsgSetAnime(frame,command->id+97,3,SA_TITLE_X,48,command->width-1,command->height-1);
 while(ocp->list[command->id+97].head->animation[10]){
  frame=wait_vsync();if(Abort())break;
  OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);ocp->ticks++;OptionVifTrans(frame);KPutsVifTrans();kSndWrapFlush(1);
 }
 ocp->previous=0;ocp->row=ocp->history[0];ocp->menu=0;ocp->next=0;
}
