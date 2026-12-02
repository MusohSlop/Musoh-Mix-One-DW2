#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#include "dw2_setprim_rec.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned long long u64;
extern int gGameMode,DMesTimer;
extern unsigned char DMesPktFont[2][1888],gVif1Packet[2][32];
extern void sceVif1PkRef(void*,void*,int,int,int,int);
void DMES_MoveDrawFont(void){
 if(gGameMode&8){
  unsigned char *packet=DMesPktFont[DW2_FRAME_PARITY];
  int a,i;u64 color;
  DMesTimer=(DMesTimer+1)%128;
  if(DMesTimer>64)a=(128-DMesTimer)*2;else a=DMesTimer*2;
  color=((u64)a<<24)|0x100808080ULL;
  for(i=8;i>=0;i--)*(u64*)(packet+176+i*208)=color;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  { /* "DEMO" as the renderer's draws: nine sprites */
    d2_open(packet,118);
    for(i=0;i<9;i++)d2s_sprite(packet+16+i*208);
    d2_close(gVif1Packet[DW2_FRAME_PARITY]);
  }
#else
  sceVif1PkRef(gVif1Packet[DW2_FRAME_PARITY],packet,118,0,0,0);
#endif
 }
}
