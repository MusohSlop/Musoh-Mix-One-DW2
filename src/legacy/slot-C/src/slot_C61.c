extern int fadeBgmFlag,fadeBgmNo,fadeBgmLoop,fadeBgmVol,g_iBgmVolume,g_fBgmEnable;
extern struct {unsigned int flags;int number,loop,volume;} gBgmReq;
static __inline__ int SetVolume(int volume) {
 volume&=0x7fff;g_iBgmVolume=volume;
 if(g_fBgmEnable) {gBgmReq.volume=volume;gBgmReq.flags|=8;}
 return 0;
}
static __inline__ int PlayBgm(unsigned int number,int loop) {
 if(number>=19)return -1;
 if(g_fBgmEnable) {gBgmReq.number=number;gBgmReq.loop=loop;gBgmReq.flags=(gBgmReq.flags&~0x36)|1;}
 return 0;
}
void msFadingVolume(void) {
 if(fadeBgmFlag) {
  if(g_iBgmVolume<256) {SetVolume(fadeBgmVol);PlayBgm(fadeBgmNo,fadeBgmLoop);fadeBgmFlag=0;}
  else SetVolume(g_iBgmVolume-256);
 }
}
