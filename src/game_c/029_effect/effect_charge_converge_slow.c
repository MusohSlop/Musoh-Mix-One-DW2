#include "region.h"
/* SLES_500.57 runs at 50 Hz: frame counts 5/6, per-frame steps 6/5 */
#if DW2_REGION >= DW2_REGION_EU
#define HZ(ntsc, pal) (pal)
#else
#define HZ(ntsc, pal) (ntsc)
#endif
typedef unsigned long long u64;
extern u64 PART_BLU,PART_YEL;
extern int check_conv_id(int);
extern void set_conv_goal(int,void*),init_converge_vu1_part(void*,int,u64,int,float,float,float);
void effect_charge_converge_slow(int id,void*pos){if(id<0)return;if(check_conv_id(id))set_conv_goal(id,pos);else init_converge_vu1_part(pos,id,PART_BLU,8,0.4f,2.0f,HZ(3.0f,3.6f));}
void effect_charge_converge_bow(int id,void*pos){if(id<0)return;if(check_conv_id(id))set_conv_goal(id,pos);else init_converge_vu1_part(pos,id,PART_YEL,8,0.18f,1.8f,HZ(5.5f,6.6f));}
