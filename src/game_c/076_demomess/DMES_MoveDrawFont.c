#include "frame_parity.h"
#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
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
  unsigned char *packet=DMesPktFont[DW2_FRAME_PARITY];
  int a,i;u64 color;
  DMesTimer=(DMesTimer+1)%128;
  if(DMesTimer>64)a=(128-DMesTimer)*2;else a=DMesTimer*2;
  color=((u64)a<<24)|0x100808080ULL;
  for(i=DMES_N-1;i>=0;i--)*(u64*)(packet+176+i*208)=color;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  { /* "DEMO" as the renderer's draws: DMES_N sprites */
    d2_open(packet,DMES_N*13+1);
    for(i=0;i<DMES_N;i++)d2s_sprite(((packet+16+i*208));
    d2_close(gVif1Packet[DW2_FRAME_PARITY]);
  }
#else
  sceVif1PkRef(gVif1Packet[DW2_FRAME_PARITY],packet,DMES_N*13+1,0,0,0);
#endif
 }
}
