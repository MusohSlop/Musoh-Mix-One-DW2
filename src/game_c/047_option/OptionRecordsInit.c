typedef struct Msg131 {int active,style,packet,animation[20];struct Msg131*next;} Msg131;
typedef struct List131 {int flags;Msg131*head;} List131;
typedef struct Option131 {char pad[0x38d70];int ended,ticks;char gap[0x54];int text[11],window;char gap2[0xec];int abort;List131 list[173];} Option131;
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
extern void KPutsPlconClear(int),ORecordKPutsEria(int,int),ORecordKPuts(int,int),KPutsPlMozaikuOnOff(int,int),KPutsPlAnimeSet(int,int,int),KWindowBCol(int);
extern int KPuts(const char*),KPutsSeatXYWHT(int,int,int,int,int);
extern void OptionAnimeBackElastic(int),OptionAnimeCommandMsg(int),OptionVifTrans(int),KPutsVifTrans(void);
static __inline__ int Abort(void){if(g_bSoftReset)ocp->abort=1;else if(!ocp->abort)goto z;return 1;z:return 0;}
static __inline__ void ClearText(void){unsigned int i;for(i=0;i<11;i++)KPutsPlconClear(ocp->text[i]);}
static __inline__ void PutText(int category,unsigned int record)
{unsigned int i;
 ClearText();ORecordKPutsEria(category,10);
 ocp->text[10]=KPuts(ostage_name[record]);KPutsPlMozaikuOnOff(ocp->text[10],1);
 for(i=0;i<10;i++){ORecordKPutsEria(category,i);ORecordKPuts(category,i);}
}
static __inline__ Command131 *GetCommand(Menu131 *menu,int row){return &menu->rows[row].main;}
void OptionRecordsInit(int frame,int category)
{
 unsigned int i=0,record;Command131 *command;int first;
 OptionCsr1Put(frame,0);OptionCsr23Put(frame,0);OptionAdviceOnOff(frame,0,65535);
 command=GetCommand(&ost[4],category);
 OptionSetAnimeCommandFade(frame,1,4,command->id+97);
 OCommandMsgSetAnime(frame,command->id+97,4,48,category*28+80,16,20);
 for(;i<11;i++)ocp->text[i]=256;
 gstatus.record[category]%=11;record=gstatus.record[category];
 PutText(category,record);
 for(i=0;i<11;i++)KPutsPlAnimeSet(ocp->text[i],1,i+16);
 KWindowBCol(4);ocp->window=KPutsSeatXYWHT(0,96,640,264,32);KWindowBCol(0);
 first=0;
 while(ocp->list[command->id+97].head->animation[10]){
  if(first){frame=wait_vsync();if(Abort())break;}else first=1;
  OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);ocp->ticks++;
  OptionVifTrans(frame);KPutsVifTrans();kSndWrapFlush(1);
 }
}
