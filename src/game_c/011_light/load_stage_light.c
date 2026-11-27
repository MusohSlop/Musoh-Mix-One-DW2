#include "region.h"
extern void*Stage_lightp,*Now_lightp;
extern void*sec_read(int,int);
extern void set_light_vector(int,void*);
#if DW2_REGION >= DW2_REGION_EU
/* EU: stage light file sectors (SLES_500.57 .rodata 0x3cfb10; US - 1953) */
#define STAGE_LIGHT_SECTORS {{26918,1,0,0},{20242,1,0,0},{37397,1,0,0},{40552,1,0,0},{33028,1,0,0},{23683,1,0,0},{43615,1,0,0},{30165,1,0,0}}
#elif DW2_REGION >= DW2_REGION_US
/* US: stage light file sectors (SLUS_200.79 .rodata 0x3cc210) */
#define STAGE_LIGHT_SECTORS {{28871,1,0,0},{22195,1,0,0},{39350,1,0,0},{42505,1,0,0},{34981,1,0,0},{25636,1,0,0},{45568,1,0,0},{32118,1,0,0}}
#else
#define STAGE_LIGHT_SECTORS {{28873,1,0,0},{22195,1,0,0},{39348,1,0,0},{42503,1,0,0},{34980,1,0,0},{25639,1,0,0},{45565,1,0,0},{32119,1,0,0}}
#endif
void load_stage_light(int stage){
 int records[8][4]=STAGE_LIGHT_SECTORS;
 Now_lightp=Stage_lightp=sec_read(records[stage][0],records[stage][1]);
 set_light_vector(0,Now_lightp);
}
