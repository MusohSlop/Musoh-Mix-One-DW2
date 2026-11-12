extern void*sceDmaGetChan(int);
extern void sceDmaSend(void*,void*),sceGsSyncPath(int,int),stage_mpg_send(void),particle_mpg_send(void),init_vu0_regs(void);
extern char MPG_Start[],VU0_MPG_Start[];
void InitVU(void){sceDmaSend(sceDmaGetChan(1),MPG_Start);sceDmaSend(sceDmaGetChan(0),VU0_MPG_Start);sceGsSyncPath(0,0);stage_mpg_send();particle_mpg_send();init_vu0_regs();}
