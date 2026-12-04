extern void free(void *);
extern volatile int gbCrtOnFlag;
extern volatile unsigned char gbCrtBCol_R, gbCrtBCol_G, gbCrtBCol_B;
extern volatile int giVSyncCnt;
extern void *Stage_lightp, *KanjiFont, *pAreaSeHead;
extern unsigned char *unit_group;
extern unsigned char gHorseInfo[32768];
extern void *gHorseInfoTop;
extern int Far_plus;
extern void init_stage_fog(void);
void SetCrtOnOff(int flag) { gbCrtOnFlag=flag; gbCrtBCol_R=0;gbCrtBCol_G=0;gbCrtBCol_B=0; }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void dw2_pc_idle(void);
void SyncVSync(void) { int n=giVSyncCnt; while(giVSyncCnt==n) dw2_pc_idle(); }   /* PC: waits as wait_vsync does (lockstep, no busy core) */
#else
void SyncVSync(void) { int n=giVSyncCnt; while(giVSyncCnt==n) {} }
#endif
void release_stage_light(void) {free(Stage_lightp);}
void KPutsExit(void) {free(KanjiFont);}
void InitAreaSe(void) {pAreaSeHead=0;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *get_player_info_adr(void) {return unit_group+(__SIZEOF_POINTER__ == 8 ? 144*0x1730 : 0xbbe00);   /* (the player's group; 64-bit groups 0x1730 bytes) */}
#else
void *get_player_info_adr(void) {return unit_group+0xbbe00;}
#endif
void PopHorseInfo(void) {gHorseInfoTop=gHorseInfo;}
void init_sight_stage_range(void) {Far_plus=0;init_stage_fog();}
