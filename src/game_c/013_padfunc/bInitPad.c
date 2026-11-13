/* Draft imported from legacy dw2-worktrees/slot-E/src/slot_E249.c (wave 2, n5c). */
typedef unsigned int u32;
typedef struct {unsigned short buttons,trigger,repeat;unsigned char connected,type,flags,extra[8],sticks[4],pressure[12],pad;} Pad;
typedef struct {unsigned char state,tail[31];} Actuator;
typedef struct {unsigned char buffer[256],current[16],previous[16],act[8],oldact[8];Actuator actuator[3];unsigned char changed,tail[31];} Work;
typedef struct {int state,oldstate,error,command,unknown,mode;char tail[52];} Info;
extern Pad g_aPadData[2],*g_pPadData;extern Work g_aPadWorkData[2];extern Info g_aPadInfo[2];
extern u32 g_ui32PadVTimer,g_ui32Repeat1st,g_ui32Repeat2nd;extern int g_bSoftReset;
extern int scePadInit(int),sceGsSyncV(int),scePadInfoMode(int,int,int,int),scePadPortOpen(int,int,void*);
static inline void InitActuators(Work *work){u32 j;for(j=0;j<3;j++)work->actuator[j].state=255;}
static inline void ClearPad(Pad *pad) {int j;pad->buttons=0;pad->trigger=0;pad->repeat=0;pad->connected=0;pad->type=0;pad->flags=0;for(j=0;j<8;j++)pad->extra[j]=0;for(j=0;j<4;j++)pad->sticks[j]=127;for(j=0;j<12;j++)pad->pressure[j]=0;}
static inline void InitWork(Work *work){u32 j;for(j=0;j<16;j++){work->current[j]=0;work->previous[j]=0;}for(j=0;j<8;j++){work->act[j]=0;work->oldact[j]=0;}InitActuators(work);work->changed=255;}
static inline void ResetWork(Work *work){int j;for(j=0;j<16;j++){work->current[j]=0;work->previous[j]=0;}for(j=0;j<8;j++){work->act[j]=0;work->oldact[j]=0;}}
static inline void ClearWork(void) {int i;for(i=0;i<2;i++)ResetWork(&g_aPadWorkData[i]);}
static inline void InitData(void){u32 i;for(i=0;i<2;i++)ClearPad(&g_aPadData[i]);}
static inline void InitWorkData(void){u32 i,j;for(i=0;i<2;i++){Work *work=&g_aPadWorkData[i];for(j=0;j<16;j++){work->current[j]=0;work->previous[j]=0;}for(j=0;j<8;j++){work->act[j]=0;work->oldact[j]=0;}InitActuators(work);work->changed=255;}}
static inline void InitInfo(void){u32 i;Info *info;
 info=g_aPadInfo;for(i=0;i<2;i++,info++){
  u32 mode;
  info->state=1;info->oldstate=1;info->error=0;
  mode=scePadInfoMode(i,0,1,0)<<16;mode|=scePadInfoMode(i,0,2,0);
  info->mode=mode;info->command=0;
 }
}
int bInitPad(u32 repeat1,u32 repeat2) {
 u32 i,j,retry;Info *info;
 g_pPadData=g_aPadData;g_ui32PadVTimer=0;
 retry=0;while(scePadInit(0)!=1&&retry<60){sceGsSyncV(0);retry++;}
 if(retry>=60)return 0;
 InitData();
 g_bSoftReset=0;
 InitWorkData();
 InitInfo();
 g_ui32Repeat1st=repeat1;g_ui32Repeat2nd=repeat2;ClearWork();
 for(i=0;i<2;i++){
  retry=0;while(scePadPortOpen(i,0,&g_aPadWorkData[i])!=1&&retry<60){sceGsSyncV(0);retry++;}
  if(retry>=60)return 0;
 }
 return 1;
}
