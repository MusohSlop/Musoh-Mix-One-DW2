extern void *SheetObjStack,*EffectObjStack,*EffLightObjStack,*Vu1PartObjStack,*ContObjStack,*EvContObjStack,*EvrobObjStack;
extern void free(void *);
extern void *memalign(unsigned int,unsigned int);
void FreeListBuff(void){free(SheetObjStack);free(EffectObjStack);free(EffLightObjStack);free(Vu1PartObjStack);free(ContObjStack);free(EvContObjStack);free(EvrobObjStack);}
void AllocListBuff(void){SheetObjStack=memalign(16,0x4920);EffectObjStack=memalign(16,0x79e00);EffLightObjStack=memalign(16,0x1e780);Vu1PartObjStack=memalign(16,0x15540);ContObjStack=memalign(16,0x8c0);EvContObjStack=memalign(16,0x460);EvrobObjStack=memalign(16,0x8020);}
