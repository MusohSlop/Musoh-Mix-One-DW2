extern char gPacket[32],gVif1Packet[64];
extern volatile int gbMainRun;
extern void flush_dprint(void*),sceGifPkEnd(void*,int,int,int),sceGifPkTerminate(void*),sceVif1PkEnd(void*,int),sceVif1PkTerminate(void*),FlushCache(int),ResetActuator(void),SectorReadListCallback(void);
int wait_vsync(void){volatile int*active=(volatile int*)0x70003ffc;flush_dprint(gPacket+*active*16);sceGifPkEnd(gPacket+*active*16,0,0,0);sceGifPkTerminate(gPacket+*active*16);sceVif1PkEnd(gVif1Packet+*active*32,0);sceVif1PkTerminate(gVif1Packet+*active*32);FlushCache(0);gbMainRun=0;while(!gbMainRun){}ResetActuator();SectorReadListCallback();return *active;}
