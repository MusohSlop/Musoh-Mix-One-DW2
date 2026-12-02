#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
typedef struct { unsigned char bytes[144]; } FontPacket;
extern void sceVif1PkRef(void *,void *,int,int,int,int);
void g_draw_mode_moji_vifgt(void *vif,FontPacket *packets) {
    int i;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    for(i=0;i<10;++i) d2s_ref_glyph(vif,&packets[i]);  /* (glyphs as the renderer's draws) */
#else
    for(i=0;i<10;++i) sceVif1PkRef(vif,&packets[i],9,0,0,0);
#endif
}
