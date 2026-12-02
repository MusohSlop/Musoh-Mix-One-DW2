#include "frame_parity.h"
/* stopmess.c: SMES_DrawStage */
typedef unsigned long long u64;

#define GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))

typedef struct Vif1Packet {
    unsigned char data[32];
} Vif1Packet;

extern int SMES_StgTime;
extern unsigned char SMStgPkt[2][608];
extern Vif1Packet gVif1Packet[2];
extern void sceVif1PkRef(void *packet, void *data, int qwc, int opt1, int opt2, int irq);

void SMES_DrawStage(void)
{
    int phase;
    int alpha;
    unsigned char *packet;

    SMES_StgTime++;
    phase = SMES_StgTime % 128;
    packet = SMStgPkt[DW2_FRAME_PARITY];
    if (phase < 64) {
        alpha = (64 - phase) * 2;
    } else {
        alpha = (phase - 64) * 2;
    }
    *(u64 *)(packet + 352) = GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 1);
    sceVif1PkRef(&gVif1Packet[DW2_FRAME_PARITY], packet, 38, 0, 0, 0);
}
