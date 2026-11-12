struct Pad153{unsigned char pad0[256],counter[16],state[16],analogCounter[8],analogState[8],tail[128];};
extern struct Pad153 g_aPadWorkData[2];
extern unsigned g_ui32Repeat1st,g_ui32Repeat2nd;
void SetPadRepeatVCount(unsigned first,unsigned second){
 int i,j;
 g_ui32Repeat1st=first;g_ui32Repeat2nd=second;
 for(i=0;i<2;i++){
  struct Pad153*p=&g_aPadWorkData[i];
  for(j=0;j<16;j++){p->counter[j]=0;p->state[j]=0;}
  for(j=0;j<8;j++){p->analogCounter[j]=0;p->analogState[j]=0;}
 }
}
