#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#include "dw2_draw2d.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
extern char gVif1Packet[2][32],gAimingTarget[2][96];
extern void sceVif1PkRef(void*,void*,int,int,int,int);
void SetAimingTarget(void) {
 int selector=DW2_FRAME_PARITY;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 {   /* the aiming mark as the renderer's draws (InitAimingTarget: CLAMP_2, TEX0_2, PRIM, RGBAQ, UV, XYZ2, UV, XYZ2) */
  const unsigned long long *w=(const unsigned long long *)gAimingTarget[selector]+4;
  d2_open(gAimingTarget[selector],6);
  d2_tag(0,0);
  d2_word(9,w[0]);d2_word(7,w[1]);d2_word(0,w[2]);d2_word(1,w[3]);d2_word(3,w[4]);d2_word(5,w[5]);d2_word(3,w[6]);d2_word(5,w[7]);
  d2_tag_end();
  d2_close(gVif1Packet[selector]);
 }
#else
 sceVif1PkRef(gVif1Packet[selector],gAimingTarget[selector],6,0,0,0);
#endif
}
