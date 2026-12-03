extern void *SheetObjStack,*TopOfSheetObj,*EndOfSheetObj,*EffectObjStack,*TopOfEffectObj,*EndOfEffectObj,*EffLightObjStack,*TopOfEffLightObj,*EndOfEffLightObj,*Vu1PartObjStack,*TopOfVu1PartObj,*EndOfVu1PartObj,*ContObjStack,*TopOfContObj,*EndOfContObj,*EvrobObjStack,*TopOfEvrobObj,*EndOfEvrobObj,*EvContObjStack,*TopOfEvContObj,*EndOfEvContObj;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_listobj.h"
/* PC (64-bit): each pool as many elements as on the PS2, an element as large as on x86-64 (include/dw2_listobj.h);
   the z-sort list is 800 pointers (draw_List_control), the event robots' table 50 */
extern unsigned char ZsortEffectObj[800*sizeof(void *)],EvrobLiveID[50*sizeof(void *)];
extern void*memset(void*,int,__SIZE_TYPE__);
extern void setup_set_REG(void),clear_part_convP(void);
void clearList(void){memset(SheetObjStack,0,30*DW2_LIST_SHEET_BYTES);TopOfSheetObj=0;EndOfSheetObj=0;memset(EffectObjStack,0,800*DW2_LIST_SHEET_BYTES);TopOfEffectObj=0;EndOfEffectObj=0;memset(ZsortEffectObj,0,sizeof(ZsortEffectObj));memset(Vu1PartObjStack,0,30*DW2_LIST_VU1_BYTES);TopOfVu1PartObj=0;EndOfVu1PartObj=0;memset(ContObjStack,0,20*DW2_LIST_CONT_BYTES);TopOfContObj=0;EndOfContObj=0;memset(EvrobObjStack,0,50*DW2_LIST_EVROB_BYTES);TopOfEvrobObj=0;EndOfEvrobObj=0;memset(EvrobLiveID,0,sizeof(EvrobLiveID));memset(EvContObjStack,0,10*DW2_LIST_CONT_BYTES);TopOfEvContObj=0;EndOfEvContObj=0;memset(EffLightObjStack,0,200*DW2_LIST_SHEET_BYTES);TopOfEffLightObj=0;EndOfEffLightObj=0;setup_set_REG();clear_part_convP();}
#else
extern unsigned char ZsortEffectObj[3200],EvrobLiveID[200];
extern void*memset(void*,int,unsigned int);
extern void setup_set_REG(void),clear_part_convP(void);
void clearList(void){memset(SheetObjStack,0,0x4920);TopOfSheetObj=0;EndOfSheetObj=0;memset(EffectObjStack,0,0x79e00);TopOfEffectObj=0;EndOfEffectObj=0;memset(ZsortEffectObj,0,0xc80);memset(Vu1PartObjStack,0,0x15540);TopOfVu1PartObj=0;EndOfVu1PartObj=0;memset(ContObjStack,0,0x8c0);TopOfContObj=0;EndOfContObj=0;memset(EvrobObjStack,0,0x8020);TopOfEvrobObj=0;EndOfEvrobObj=0;memset(EvrobLiveID,0,200);memset(EvContObjStack,0,0x460);TopOfEvContObj=0;EndOfEvContObj=0;memset(EffLightObjStack,0,0x1e780);TopOfEffLightObj=0;EndOfEffLightObj=0;setup_set_REG();clear_part_convP();}
#endif
