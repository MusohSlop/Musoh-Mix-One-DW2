#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
typedef struct { unsigned char bytes[0xa0]; } DialogHeader;
typedef struct { unsigned char bytes[0x90]; } DialogPacket;
typedef struct {
    DialogHeader first,last;
    DialogPacket packets[2][14];
    int active;
    unsigned char gap1104[0x588];
    int visible[14];
    unsigned char tail[12];
} Dialog;
extern Dialog *iyncp;
extern unsigned char gVif1Packet[2][32];
extern void InpYNInput(int);
extern void InpYNPut(int);
extern void sceVif1PkRef(void*,void*,int,int,int,int);
void InpYNVifTrans(int frame)
{
    unsigned int i;
    void *packet,*last;
    InpYNInput(frame);
    InpYNPut(frame);
    if ((unsigned int)(iyncp->active-1)<3) {
        packet=gVif1Packet[frame];
        last=&iyncp->last;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        d2s_ref_env(packet, &iyncp->first, 8);
        for (i=0;i<14;i++) {
            if (iyncp->visible[i]) d2s_ref_glyph(packet, &iyncp->packets[frame][i]);
        }
        d2s_ref_env(packet, last, 8);
#else
        sceVif1PkRef(packet,&iyncp->first,10,0,0,0);
        for (i=0;i<14;i++) {
            if (iyncp->visible[i]) sceVif1PkRef(packet,&iyncp->packets[frame][i],9,0,0,0);
        }
        sceVif1PkRef(packet,last,10,0,0,0);
#endif
    }
}
