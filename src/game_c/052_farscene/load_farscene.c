#include "region.h"
typedef unsigned long long u64;
extern u64 Fscene_tex0[4],Stage_last_tex0add;
extern void *sec_read(int,int);
extern u64 load_tis_file_main(u64,u64 *,void *,int,int,int);
extern void free(void *);
void load_farscene(int stage) {
    int files[8][4]={
#if DW2_REGION >= DW2_REGION_EU
        /* EU: the far-scene files sit at different sectors on the EU disc */
        {26885,33,0,0},{20208,34,0,0},{37363,34,0,0},{40518,34,0,0},
        {32994,34,0,0},{23648,34,0,0},{43563,52,0,0},{30145,19,0,0}
#elif DW2_REGION >= DW2_REGION_US
        /* US: the far-scene files sit at different sectors on the US disc */
        {28838,33,0,0},{22161,34,0,0},{39316,34,0,0},{42471,34,0,0},
        {34947,34,0,0},{25601,34,0,0},{45516,52,0,0},{32098,19,0,0}
#else
        {28840,33,0,0},{22161,34,0,0},{39314,34,0,0},{42469,34,0,0},
        {34946,34,0,0},{25604,34,0,0},{45513,52,0,0},{32099,19,0,0}
#endif
    };
    int count=stage==6?4:2;
    void *data=sec_read(files[stage][0],files[stage][1]);
    load_tis_file_main(Stage_last_tex0add,Fscene_tex0,data,31,68-count,count);
    free(data);
}
