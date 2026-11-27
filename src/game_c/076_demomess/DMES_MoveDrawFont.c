#include "region.h"
#if DW2_REGION == DW2_REGION_FR
#define DMES_N 15
#elif DW2_REGION == DW2_REGION_DE
#define DMES_N 12
#else
#define DMES_N 9
#endif
typedef unsigned long long u64;
extern int gGameMode,DMesTimer;
extern unsigned char DMesPktFont[2][DMES_N*208+16],gVif1Packet[2][32];
extern void sceVif1PkRef(void*,void*,int,int,int,int);
void DMES_MoveDrawFont(void){
 if(gGameMode&8){
  unsigned char *packet=DMesPktFont[*(int*)0x70003ffc];
  int a,i;u64 color;
  DMesTimer=(DMesTimer+1)%128;
  if(DMesTimer>64)a=(128-DMesTimer)*2;else a=DMesTimer*2;
  color=((u64)a<<24)|0x100808080ULL;
  for(i=DMES_N-1;i>=0;i--)*(u64*)(packet+176+i*208)=color;
  sceVif1PkRef(gVif1Packet[*(int*)0x70003ffc],packet,DMES_N*13+1,0,0,0);
 }
}
