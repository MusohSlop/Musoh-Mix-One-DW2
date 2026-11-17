/* Draft imported from legacy dw2-worktrees/slot-D/src/slot_D468.c (wave 2, n5c). */
struct Input463 {unsigned char error,mode;unsigned short buttons;unsigned char analog[4],pressure[12],pad[12];};
struct Work463 {
    unsigned int padArea[64];
    unsigned char digitalCount[16], digitalRepeat[16];
    unsigned char analogCount[8], analogRepeat[8];
    struct Input463 samples[3], latest;
};
struct Output463 {unsigned short held,pressed,repeated;unsigned char analogHeld,analogPressed,analogRepeated,analog[8],sticks[4],pressure[12];};
extern struct Output463 g_aPadData[2];
extern struct Work463 g_aPadWorkData[2];
extern int g_bSoftReset,g_n32VSyncPadCounter;
extern void CheckPadDataSub(struct Input463*,struct Input463*,struct Work463*,struct Output463*);
void CheckPadData(void)
{
 unsigned int port;int j,i,count;
 for(port=0;port<2;port++){
  struct Output463*out=&g_aPadData[port];
  int k;unsigned char *p,*pressure;
  out->held=0;out->pressed=0;out->repeated=0;out->analogHeld=0;out->analogPressed=0;out->analogRepeated=0;
  p=out->analog+7;for(k=7;k>=0;k--,p--)*p=0;
  pressure=out->pressure;
  {
   unsigned char neutral = 127;
   p = out->sticks + 3;
   for(k=3;k>=0;k--,p--)*p=neutral;
  }
  pressure+=11;for(k=11;k>=0;k--,pressure--)*pressure=0;
 }
 count=(g_n32VSyncPadCounter+1)%2;g_bSoftReset=0;
 for(j=0;j<2;j++){
  struct Work463*work=&g_aPadWorkData[j];
  for(i=0;i<=count+1;i++){
   struct Input463*in=&work->samples[i];
   int k;unsigned char *p,*pressure;
   if((in->mode&15)<3){int neutral=127;k=3;p=in->analog+3;for(;k>=0;k--,p--)*p=neutral;}
   if(in->error){int neutral;p=in->analog+3;pressure=in->pressure;in->buttons=65535;neutral=127;for(k=3;k>=0;k--,p--)*p=neutral;p=pressure+11;for(k=11;k>=0;k--,p--)*p=0;}
  }
  for(i=0;i<=count;i++)CheckPadDataSub(&work->samples[i+1],&work->samples[i],work,&g_aPadData[j]);
 }
 g_n32VSyncPadCounter=0;
}
