#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned char u8;
typedef struct { u8 data[32]; } VifPacket;
extern VifPacket gVif1Packet[2];
extern u8 *cl1buf;
extern void sceVif1PkRef(void *,void *,int,int,int,int);
extern void g_draw_briefing_back(void *,void *);
extern void g_draw_mode_moji_vifgt(void *,void *);
void stgclear1_draw(void) {
    int *index=(int *)DW2_FRAME_PARITY_ADDR;
    VifPacket *packet=&gVif1Packet[*index];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2s_ref_env(packet,cl1buf+2880+*index*144,7);
    g_draw_briefing_back(packet,cl1buf+3712+*index*112);
    d2s_ref_gours(packet,cl1buf+3168+*index*272,3);
    g_draw_mode_moji_vifgt(packet,cl1buf+*index*1440);
#else
    sceVif1PkRef(packet,cl1buf+2880+*index*144,9,0,0,0);
    g_draw_briefing_back(packet,cl1buf+3712+*index*112);
    sceVif1PkRef(packet,cl1buf+3168+*index*272,17,0,0,0);
    g_draw_mode_moji_vifgt(packet,cl1buf+*index*1440);
#endif
}
