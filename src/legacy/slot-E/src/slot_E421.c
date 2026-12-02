#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned char u8;
typedef struct { unsigned short words[112]; } Sprite;
extern Sprite GdMrPkt[2][3];
extern u8 gVif1Packet[2][32];
extern int gScreenX,GdMrGageLen;
extern void sceVif1PkRef(void *,void *,int,int,int,int);
void GDISP_DrawMorale(void) {
    int buffer=DW2_FRAME_PARITY;
    Sprite *sprites=GdMrPkt[buffer];
    Sprite *s;
    int position=(gScreenX+(GdMrGageLen+472))<<4;
    s=&sprites[1];s->words[88]=position;s->words[104]=position;
    s=&sprites[2];s->words[80]=position;s->words[96]=position;
    sceVif1PkRef(gVif1Packet[buffer],sprites,42,0,0,0);
}
