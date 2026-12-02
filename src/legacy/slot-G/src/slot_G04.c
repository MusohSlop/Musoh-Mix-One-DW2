#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#include "dw2_setprim_rec.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned long long u64;
extern int TitleLoadDisp,TitleLoadTimer;
extern unsigned char TitleLoadPkt[2][2304],gVif1Packet[2][32];
extern void sceVif1PkRef(void*,void*,int,int,int,int);
void TITLE_LoadDraw(void){
 if(TitleLoadDisp){
  unsigned char *packet=TitleLoadPkt[DW2_FRAME_PARITY];
  int timer=TitleLoadTimer+160,i,c[3];
  u64 *p=(u64*)(packet+176);
  for(i=0;i<11;i++){
   int phase=timer%160;
   if(phase<8){c[1]=c[0]=128+phase*15;c[2]=128-phase*4;}
   else if(phase<16){phase=16-phase;c[1]=c[0]=128+phase*15;c[2]=128-phase*4;}
   else {c[0]=c[1]=c[2]=128;}
   *p=(u64)c[0]|((u64)c[1]<<8)|((u64)c[2]<<16)|0x80000000ULL|0x100000000ULL;
   timer-=2;p+=26;
  }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  { /* the loading text as the renderer's draws: a sprite a letter (TITLE_Init) */
    d2_open(packet,144);
    for(i=0;i<11;i++)d2s_sprite(packet+16+i*208);
    d2_close(gVif1Packet[DW2_FRAME_PARITY]);
  }
#else
  sceVif1PkRef(gVif1Packet[DW2_FRAME_PARITY],packet,144,0,0,0);
#endif
  TitleLoadTimer++;
 }
}
