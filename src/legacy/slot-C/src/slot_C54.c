extern struct {unsigned int flags;int number,loop,volume;} gBgmReq;
extern int g_fMonoral,g_bgmLocation,msBgmFile[19];
extern int koeiAdsGetRemoteStatus(void);
extern void koeiAdsSetVolume(int,int),koeiAdsStop(int),koeiAdsPlay(int,int,int,int,int),koeiAdsSetLoop(int,int),koeiAdsLock(int),koeiAdsUnlock(int);
void FlushBgmReq(int async) {
 if(!gBgmReq.flags)return;
 if(!async)while(koeiAdsGetRemoteStatus()==-1) {}
 if(gBgmReq.flags&8) {
  if(g_fMonoral)gBgmReq.volume|=0x8000;
  koeiAdsSetVolume(1,gBgmReq.volume);gBgmReq.flags&=~8u;
 }
 if(gBgmReq.flags&2) {koeiAdsStop(async);gBgmReq.flags&=~7u;if(!async)return;}
 if(gBgmReq.flags&1) {koeiAdsPlay(async,0,gBgmReq.loop,g_bgmLocation,msBgmFile[gBgmReq.number]);gBgmReq.flags&=~5u;if(!async)return;}
 if(gBgmReq.flags&4) {koeiAdsSetLoop(1,gBgmReq.loop);gBgmReq.flags&=~4u;}
 if(gBgmReq.flags&16) {koeiAdsLock(async);gBgmReq.flags&=~16u;if(!async)return;}
 if(gBgmReq.flags&32) {koeiAdsUnlock(async);gBgmReq.flags&=~32u;}
}
