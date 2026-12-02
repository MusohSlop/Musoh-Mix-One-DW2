#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
extern void*sceDmaGetChan(int);
extern void sceDmaSend(void*,void*),sceGsSyncPath(int,int),stage_mpg_send(void),particle_mpg_send(void),init_vu0_regs(void);
extern char MPG_Start[],VU0_MPG_Start[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: no program goes to a vector unit. VU1's programs are C (port/src/native_stage.c, native_model.c), and so are
   the routines of VU0's resident program (port/src/native_vu0.c, native plan Step 7), whose constants init_vu0_regs
   hands over. */
void InitVU(void){init_vu0_regs();}
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void InitVU(void){sceDmaSend(sceDmaGetChan(1),MPG_Start);sceDmaSend(sceDmaGetChan(0),VU0_MPG_Start);r_sync(0);stage_mpg_send();particle_mpg_send();init_vu0_regs();}
#else
void InitVU(void){sceDmaSend(sceDmaGetChan(1),MPG_Start);sceDmaSend(sceDmaGetChan(0),VU0_MPG_Start);sceGsSyncPath(0,0);stage_mpg_send();particle_mpg_send();init_vu0_regs();}
#endif
#endif
