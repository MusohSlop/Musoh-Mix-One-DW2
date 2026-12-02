#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
extern float Fog_inf[6];
static __inline__ void fog(void){float a=Fog_inf[0],b=Fog_inf[1],c=Fog_inf[3],d=Fog_inf[2];Fog_inf[4]=((a-b)*(c+d)/(c-d)+(a+b))*0.5f;Fog_inf[5]=(c*d)*(b-a)/(c-d);}
void calc_fog_fab(void){fog();}
extern int Boxpot_cnt;
extern char gVif1Packet[64];
extern void set_stage_draw_env(void*,int),stage_clip_and_draw(void*);
void draw_stage(void*p){fog();Boxpot_cnt=0;set_stage_draw_env(gVif1Packet+DW2_FRAME_PARITY*32,1);stage_clip_and_draw(p);}
