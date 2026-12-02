#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
extern char gVif1Packet[2][32],gAimingTarget[2][96];
extern void sceVif1PkRef(void*,void*,int,int,int,int);
void SetAimingTarget(void) {
 int selector=DW2_FRAME_PARITY;
 sceVif1PkRef(gVif1Packet[selector],gAimingTarget[selector],6,0,0,0);
}
