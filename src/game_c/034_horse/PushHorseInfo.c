#include "region.h"
/* HORSE_MAX as in include/034_horse.h (that header's HorseInfo clashes with this unit's own). */
#if DW2_REGION >= DW2_REGION_US
#define HORSE_MAX 48
#else
#define HORSE_MAX 64
#endif
typedef struct HorseInfo {unsigned char unknown[0x1f0];void *rider;int active,field_1f8;short field_1fc,field_1fe;} HorseInfo;
extern HorseInfo gHorseInfoBack[HORSE_MAX];
extern HorseInfo *gHorseInfoTop;
extern void init_motion_table(void *,int);
void PushHorseInfo(void){int n;HorseInfo *p;gHorseInfoTop=gHorseInfoBack;p=gHorseInfoTop;for(n=HORSE_MAX-1;n>=0;n--,p++){init_motion_table(p,-1);p->rider=0;p->active=0;p->field_1f8=0;p->field_1fc=0;p->field_1fe=0;}}
