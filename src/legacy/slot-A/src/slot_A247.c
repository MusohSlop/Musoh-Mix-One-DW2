extern void*sceDmaGetChan(int);
extern void sceDmaSend(void*,void*),sceGsSyncPath(int,int),stage_mpg_send(void),particle_mpg_send(void),init_vu0_regs(void);
extern char MPG_Start[],VU0_MPG_Start[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* where the battle model program is, for its set-up done without the vector unit (port/src/native_stage.c) */
extern void dw2_native_model_code(const char*),dw2_native_vu0_code(const char*);
void InitVU(void){sceDmaSend(sceDmaGetChan(1),MPG_Start);sceDmaSend(sceDmaGetChan(0),VU0_MPG_Start);sceGsSyncPath(0,0);stage_mpg_send();particle_mpg_send();init_vu0_regs();dw2_native_model_code(MPG_Start);dw2_native_vu0_code(VU0_MPG_Start);}
#else
void InitVU(void){sceDmaSend(sceDmaGetChan(1),MPG_Start);sceDmaSend(sceDmaGetChan(0),VU0_MPG_Start);sceGsSyncPath(0,0);stage_mpg_send();particle_mpg_send();init_vu0_regs();}
#endif
