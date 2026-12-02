#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
extern void*sceDmaGetChan(int);
extern void sceDmaSend(void*,void*),sceGsSyncPath(int,int),stage_mpg_send(void),particle_mpg_send(void),init_vu0_regs(void);
extern char MPG_Start[],VU0_MPG_Start[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: no program goes to a vector unit through the VIF. VU1's programs are C (port/src/native_stage.c,
   native_model.c); VU0's resident program is put into the VU0 interpreter's program memory by the port until it is
   C too (port/src/vu.c, native plan Step 7), and the port is told where it is (port/src/native_vu0.c). */
extern void dw2_vu0_code_load(const char*),dw2_native_vu0_code(const char*);
void InitVU(void){dw2_vu0_code_load(VU0_MPG_Start);init_vu0_regs();dw2_native_vu0_code(VU0_MPG_Start);}
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void InitVU(void){sceDmaSend(sceDmaGetChan(1),MPG_Start);sceDmaSend(sceDmaGetChan(0),VU0_MPG_Start);r_sync(0);stage_mpg_send();particle_mpg_send();init_vu0_regs();}
#else
void InitVU(void){sceDmaSend(sceDmaGetChan(1),MPG_Start);sceDmaSend(sceDmaGetChan(0),VU0_MPG_Start);sceGsSyncPath(0,0);stage_mpg_send();particle_mpg_send();init_vu0_regs();}
#endif
#endif
