extern void *SheetObjStack,*EffectObjStack,*EffLightObjStack,*Vu1PartObjStack,*ContObjStack,*EvContObjStack,*EvrobObjStack;
extern void free(void *);
extern void *memalign(unsigned int,unsigned int);
void FreeListBuff(void){free(SheetObjStack);free(EffectObjStack);free(EffLightObjStack);free(Vu1PartObjStack);free(ContObjStack);free(EvContObjStack);free(EvrobObjStack);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_listobj.h"
/* PC (64-bit): each pool as many elements as on the PS2, an element as large as on x86-64 (include/dw2_listobj.h) */
void AllocListBuff(void){SheetObjStack=memalign(16,30*DW2_LIST_SHEET_BYTES);EffectObjStack=memalign(16,800*DW2_LIST_SHEET_BYTES);EffLightObjStack=memalign(16,200*DW2_LIST_SHEET_BYTES);Vu1PartObjStack=memalign(16,30*DW2_LIST_VU1_BYTES);ContObjStack=memalign(16,20*DW2_LIST_CONT_BYTES);EvContObjStack=memalign(16,10*DW2_LIST_CONT_BYTES);EvrobObjStack=memalign(16,50*DW2_LIST_EVROB_BYTES);}
#else
void AllocListBuff(void){SheetObjStack=memalign(16,0x4920);EffectObjStack=memalign(16,0x79e00);EffLightObjStack=memalign(16,0x1e780);Vu1PartObjStack=memalign(16,0x15540);ContObjStack=memalign(16,0x8c0);EvContObjStack=memalign(16,0x460);EvrobObjStack=memalign(16,0x8020);}
#endif
