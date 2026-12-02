#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
typedef unsigned long long u64;
struct Fade143{unsigned char header[48],sprite[128];};
extern struct Fade143 fade_buff_NoPri[2];
extern void SetAlphaEnv(void*,int,int,int,int),sceVif1PkRef(void*,void*,int,int,int,int);
void fade_set_alpha_fixed(void*vif,int frame,int alpha){
 SetAlphaEnv(fade_buff_NoPri[frame].sprite,3,128,128,1);
 *(u64*)(fade_buff_NoPri[frame].sprite+104)=((u64)alpha<<24)|0x100808080ULL;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 d2s_ref_fade(vif,&fade_buff_NoPri[frame]);   /* (the fade as the renderer's draws) */
#else
 sceVif1PkRef(vif,&fade_buff_NoPri[frame],11,0,0,0);
#endif
}
