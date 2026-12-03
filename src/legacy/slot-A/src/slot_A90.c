#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
extern void*sceVif1PkReserve(void*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_stage_effect_light_for_stage(void*,int),init_env_packet(void*,void*,int,int);   /* (the stage matrix) */
#else
extern void set_stage_effect_light_for_stage(void*,int),init_env_packet(void*,int,int,int);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void*init_draw_env(void*packet,void*arg,void*light,unsigned int flags){int lightmode=(flags&16)>>4;int i=(flags&0xf80)>>7;int mode;void*result;lightmode++;mode=0;if(flags&0x2000){mode=2;lightmode=0;}else if(light)set_stage_effect_light_for_stage(light,i);if(flags&2)mode++;result=d2_reserve(packet,76);init_env_packet(result,arg,mode,lightmode);return result;}
#else
void*init_draw_env(void*packet,int arg,void*light,unsigned int flags){int lightmode=(flags&16)>>4;int i=(flags&0xf80)>>7;int mode;void*result;lightmode++;mode=0;if(flags&0x2000){mode=2;lightmode=0;}else if(light)set_stage_effect_light_for_stage(light,i);if(flags&2)mode++;result=sceVif1PkReserve(packet,76);init_env_packet(result,arg,mode,lightmode);return result;}
#endif
