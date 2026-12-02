#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
/* Germany: the mode name line has 12 glyph packets (10 elsewhere). */
#if DW2_REGION == DW2_REGION_DE
#define MODE_MOJI_N 12
#else
#define MODE_MOJI_N 10
#endif
typedef struct { unsigned char bytes[144]; } FontPacket;
extern void sceVif1PkRef(void *,void *,int,int,int,int);
void g_draw_mode_moji_vifgt(void *vif,FontPacket *packets) {
    int i;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    for(i=0;i<MODE_MOJI_N;++i) d2s_ref_glyph(vif,&packets[i]);  /* (glyphs as the renderer's draws) */
#else
    for(i=0;i<MODE_MOJI_N;++i) sceVif1PkRef(vif,&packets[i],9,0,0,0);
#endif
}
