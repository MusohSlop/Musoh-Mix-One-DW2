extern unsigned char *ocp;
extern int gGameMode;
extern int KPutsLoopChk(void);
extern void KPutsLoopClear(void),KPutsStbSet(int,int),KPutsSeatClearFast(void),KPutsClear(void),KPutsStandard(void),FreeModelData(void*),FreeDispData(void*),InpYnReset(void),kSndWrapBGMstop(void),OBGMTestPlayingKPuts(int),kSndWrapFlush(int),free(void*);
void OptionEnd(void){if(KPutsLoopChk())KPutsLoopClear();KPutsStbSet(0,0);KPutsSeatClearFast();KPutsClear();KPutsStandard();gGameMode=0;FreeModelData(ocp+0x36980);FreeDispData(ocp+0x36b90);InpYnReset();kSndWrapBGMstop();OBGMTestPlayingKPuts(0);kSndWrapFlush(1);*(int*)(ocp+0x38ee8)=0;free(ocp);}
