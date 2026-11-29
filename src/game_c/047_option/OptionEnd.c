#define OC_REGION_ONLY
#include "047_option.h"
extern unsigned char *ocp;
extern int gGameMode;
extern int KPutsLoopChk(void);
extern void KPutsLoopClear(void),KPutsStbSet(int,int),KPutsSeatClearFast(void),KPutsClear(void),KPutsStandard(void),FreeModelData(void*),FreeDispData(void*),InpYnReset(void),kSndWrapBGMstop(void),OBGMTestPlayingKPuts(int),kSndWrapFlush(int),free(void*);
#if DW2_PLATFORM == DW2_PLATFORM_PC
extern void PcOptionLeave(void);   /* port/include/pc_option_rows.h (OptionInit.c): another text language was chosen */
#endif
void OptionEnd(void){
#if DW2_PLATFORM == DW2_PLATFORM_PC
PcOptionLeave();
#endif
if(KPutsLoopChk())KPutsLoopClear();
#if DW2_REGION >= DW2_REGION_US
#else
KPutsStbSet(0,0);   /* JP only: the US build has no KPutsStbSet */
#endif
KPutsSeatClearFast();KPutsClear();KPutsStandard();gGameMode=0;FreeModelData(ocp+OC_OFS(0x36980));FreeDispData(ocp+OC_OFS(0x36b90));InpYnReset();kSndWrapBGMstop();OBGMTestPlayingKPuts(0);kSndWrapFlush(1);*(int*)(ocp+OC_OFS(0x38ee8)+OC_GROW)=0;free(ocp);}
