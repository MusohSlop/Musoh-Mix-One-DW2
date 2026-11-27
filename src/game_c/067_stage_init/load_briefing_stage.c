#include "region.h"
extern void *Stg_brief_objp;
extern unsigned long long Stg_tex0_buff[90];
extern void *sec_read(int,int);
extern void init_free_model_data(void *,unsigned long long *);
extern void init_renew_zbuff_env(void);
void load_briefing_stage(int stage) {
    int files[8][4]={
#if DW2_REGION >= DW2_REGION_EU
        {26940,52,0,0},{20260,85,0,0},{37398,57,0,0},{40554,56,0,0},
        {33033,75,0,0},{23686,66,0,0},{43617,60,0,0},{30166,57,0,0}
#elif DW2_REGION >= DW2_REGION_US
        {28893,52,0,0},{22213,85,0,0},{39351,57,0,0},{42507,56,0,0},
        {34986,75,0,0},{25639,66,0,0},{45570,60,0,0},{32119,57,0,0}
#else
        {28895,52,0,0},{22213,85,0,0},{39349,57,0,0},{42505,56,0,0},
        {34985,75,0,0},{25642,66,0,0},{45567,60,0,0},{32120,57,0,0}
#endif
    };
    Stg_brief_objp=0;
    Stg_brief_objp=sec_read(files[stage][0],files[stage][1]);
    init_free_model_data(Stg_brief_objp,Stg_tex0_buff);
    init_renew_zbuff_env();
}
