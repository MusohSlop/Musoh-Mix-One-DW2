#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
typedef unsigned long long u64;
struct Fade144{unsigned char header[48],sprite[80];u64 vertex[6];};
extern struct Fade144 fade_buff[2];
extern unsigned int fade_data[4];
extern void SetAlphaEnv(void*,int,int,int,int),sceVif1PkRef(void*,void*,int,int,int,int);
static __inline__ u64 *GetVertices(int frame){return fade_buff[frame].vertex;}
void fade_set_alpha(void*vif,int frame){
 unsigned char alpha;
 if(fade_data[2])alpha=255-fade_data[0]*255/fade_data[1];
 else alpha=fade_data[0]*255/fade_data[1];
 if(fade_data[3])SetAlphaEnv(fade_buff[frame].sprite,1,128,128,1);
 else SetAlphaEnv(fade_buff[frame].sprite,3,128,128,1);
 GetVertices(frame)[3]=((u64)alpha<<24)|0x100808080ULL;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 d2s_ref_fade(vif,&fade_buff[frame]);   /* (the fade as the renderer's draws) */
#else
 sceVif1PkRef(vif,&fade_buff[frame],11,0,0,0);
#endif
}
