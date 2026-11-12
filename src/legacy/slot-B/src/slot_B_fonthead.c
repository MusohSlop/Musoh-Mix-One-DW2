extern unsigned char kc[];
extern void wait_vsync(void),KPutsInitSub(void *,void *);
void KPutsHdSet(void *header){wait_vsync();wait_vsync();KPutsInitSub(kc+0xbe0,header);}
