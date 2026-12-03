extern unsigned char kc[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the header is the font packet's kind, an int (KPutsInitSub; the callers pass 0 and 7) */
extern void wait_vsync(void),KPutsInitSub(void *,int);
void KPutsHdSet(int header){wait_vsync();wait_vsync();KPutsInitSub(kc+0xbe0,header);}
#else
extern void wait_vsync(void),KPutsInitSub(void *,void *);
void KPutsHdSet(void *header){wait_vsync();wait_vsync();KPutsInitSub(kc+0xbe0,header);}
#endif
