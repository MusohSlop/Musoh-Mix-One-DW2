#include "frame_parity.h"
#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
/* Germany: the two mode buffers at the start are 1728 bytes each (1440 elsewhere), so every member after them is 576 B further on. */
#if DW2_REGION == DW2_REGION_DE
#define STG_MODE_N 1728
#else
#define STG_MODE_N 1440
#endif
#define STG_AFTER_MODES(o) ((o) + 2 * (STG_MODE_N - 1440))
typedef unsigned char u8;
typedef struct { u8 data[32]; } VifPacket;
extern VifPacket gVif1Packet[2];
extern u8 *cl3buf;
extern void sceVif1PkRef(void *,void *,int,int,int,int);
extern void g_draw_briefing_back(void *,void *);
extern void g_draw_mode_moji_vifgt(void *,void *);
void stgclear3_draw(void) {
    int *index=(int *)DW2_FRAME_PARITY_ADDR;
    VifPacket *packet=&gVif1Packet[*index];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2s_ref_env(packet,cl3buf+STG_AFTER_MODES(2880)+*index*144,7);
    g_draw_briefing_back(packet,cl3buf+STG_AFTER_MODES(3552)+*index*112);
    d2s_ref_gours(packet,cl3buf+STG_AFTER_MODES(3168)+*index*192,2);
    g_draw_mode_moji_vifgt(packet,cl3buf+*index*STG_MODE_N);
#else
    sceVif1PkRef(packet,cl3buf+STG_AFTER_MODES(2880)+*index*144,9,0,0,0);
    g_draw_briefing_back(packet,cl3buf+STG_AFTER_MODES(3552)+*index*112);
    sceVif1PkRef(packet,cl3buf+STG_AFTER_MODES(3168)+*index*192,12,0,0,0);
    g_draw_mode_moji_vifgt(packet,cl3buf+*index*STG_MODE_N);
#endif
}
