extern void (*NowLoadDispFunc)(void);
extern unsigned int gNLcnt;
extern char gPacket[2][16],gVif1Packet[2][32];
extern int fade_proc(void*,int);
extern void sceGifPkEnd(void*,int,int,int),sceGifPkTerminate(void*),sceVif1PkEnd(void*,int),sceVif1PkTerminate(void*),iFlushCache(int),SetSwap(int);
void NowLoading(void) {
    NowLoadDispFunc();
    if(gNLcnt<16) {fade_proc(gVif1Packet[*(int*)0x70003ffc],*(int*)0x70003ffc);gNLcnt++;}
    sceGifPkEnd(gPacket[*(int*)0x70003ffc],0,0,0);
    sceGifPkTerminate(gPacket[*(int*)0x70003ffc]);
    sceVif1PkEnd(gVif1Packet[*(int*)0x70003ffc],0);
    sceVif1PkTerminate(gVif1Packet[*(int*)0x70003ffc]);
    iFlushCache(0);SetSwap(1);
}
