#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Info216{unsigned reset,pad[2],modePending;unsigned char tail[__SIZEOF_POINTER__ == 8 ? 72 : 60];};   /* (64-bit: 0x58 a port) */
#else
struct Info216{unsigned reset,pad[2],modePending;unsigned char tail[60];};
#endif
struct Work216{unsigned pad[76];unsigned char prev[32],read[2][32],latest[32];};
extern struct Info216 g_aPadInfo[2];
extern struct Work216 g_aPadWorkData[2];
extern unsigned g_ui32PadVTimer;
extern int g_n32VSyncPadCounter;
extern int scePadGetState(int,int),scePadRead(int,int,void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*memcpy(void*,const void*,__SIZE_TYPE__);
#else
extern void*memcpy(void*,const void*,unsigned);
#endif
void CheckPadVSyncCallBack(void){
 unsigned i;
 g_ui32PadVTimer++;
 for(i=0;i<2;i++){
  struct Info216*info=&g_aPadInfo[i];struct Work216*work=&g_aPadWorkData[i];int state=scePadGetState(i,0);unsigned char*p;
  if(state==0)info->reset=1;
  else if(state==5)info->modePending=1;
  if(g_n32VSyncPadCounter==0)memcpy(work->prev,work->latest,32);
  p=work->read[g_n32VSyncPadCounter];
  if(!scePadRead(i,0,p))p[0]=255;
  memcpy(work->latest,p,32);
 }
 g_n32VSyncPadCounter=(g_n32VSyncPadCounter+1)%2;
}
