typedef unsigned char u8;
typedef unsigned long long u64;
extern int g_bSoftReset,gSecReadListCnt,gSecReadListNow,gGameMode,Sp_cnt;
extern u8 maindata[];
extern void wait_vsync(void),kSndWrapFlush(int),StopSectorReadList(void);
extern int sceCdSeek(int),sceCdSync(int),sceCdGetError(void);
extern void load_briefing_stage(int),read_stage_model(int,int),read_stage_motion(int,int,int),load_stage_graph_data(int);
extern u64 *Cbp;
extern void AddTest(void *),AddAlphaBlendingOff(void *),open_GifPk_Ref_spritex(void *,void *,int);
extern void *sec_read(int,int);
extern void InitWeaponModel(void),InitHorseModel(void);
typedef struct {unsigned short count,state;void *data;int a,b;} Motion;
extern Motion gCommonMotion;
extern void release_briefing_object(void),release_disp_model(void),InpYNExit(void),KPutsExit(void),McExit(void),g_CloseEventCommonData(void),g_CloseEventMessageData(void),FreeListBuff(void);
static inline int read_complete(void){return gSecReadListCnt<=gSecReadListNow;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* (PC: the count not added to the sprites' GIF tag: open_GifPk_Ref_spritex, legacy slot_B_gifrefs, takes it as its
   argument) */
void flush_dprint(void*p){if(Sp_cnt){AddTest(p);AddAlphaBlendingOff(p);open_GifPk_Ref_spritex(p,Cbp,Sp_cnt);}}
#else
void flush_dprint(void*p){if(Sp_cnt){AddTest(p);AddAlphaBlendingOff(p);*Cbp+=Sp_cnt;open_GifPk_Ref_spritex(p,Cbp,Sp_cnt);}}
#endif
static inline void init_motion_record(Motion*m,void*p){m->data=p;m->count=*(unsigned short*)p;m->state=1;m->a=0;m->b=0;}
void exitProgram(void){release_briefing_object();release_disp_model();InpYNExit();KPutsExit();McExit();g_CloseEventCommonData();g_CloseEventMessageData();FreeListBuff();}
