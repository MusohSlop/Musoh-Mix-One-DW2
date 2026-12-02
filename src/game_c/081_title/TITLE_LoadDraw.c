#include "frame_parity.h"
#include "region.h"
/* SLES_500.58 / SLES_500.59: the loading text has 19 (French) / 17 (German) glyphs, EU 11; each glyph is 13
   quadwords of the load packet, plus one for the tag. */
#if DW2_REGION == DW2_REGION_FR
#define TITLE_LOAD_GLYPHS 19
#elif DW2_REGION == DW2_REGION_DE
#define TITLE_LOAD_GLYPHS 17
#else
#define TITLE_LOAD_GLYPHS 11
#endif
#define TITLE_LOAD_QWC (TITLE_LOAD_GLYPHS * 13 + 1)
typedef unsigned long long u64;
extern int TitleLoadDisp,TitleLoadTimer;
extern unsigned char TitleLoadPkt[2][TITLE_LOAD_QWC * 16],gVif1Packet[2][32];
extern void sceVif1PkRef(void*,void*,int,int,int,int);
void TITLE_LoadDraw(void){
 if(TitleLoadDisp){
  unsigned char *packet=TitleLoadPkt[DW2_FRAME_PARITY];
  int timer=TitleLoadTimer+160,i,c[3];
  u64 *p=(u64*)(packet+176);
  for(i=0;i<TITLE_LOAD_GLYPHS;i++){
   int phase=timer%160;
   if(phase<8){c[1]=c[0]=128+phase*15;c[2]=128-phase*4;}
   else if(phase<16){phase=16-phase;c[1]=c[0]=128+phase*15;c[2]=128-phase*4;}
   else {c[0]=c[1]=c[2]=128;}
   *p=(u64)c[0]|((u64)c[1]<<8)|((u64)c[2]<<16)|0x80000000ULL|0x100000000ULL;
   timer-=2;p+=26;
  }
  sceVif1PkRef(gVif1Packet[DW2_FRAME_PARITY],packet,TITLE_LOAD_QWC,0,0,0);
  TitleLoadTimer++;
 }
}
