#include "region.h"
/* EU (SLES_500.57): 50 Hz, the 2D effect alpha falls 5 a frame (US/JP 4). */
#if DW2_REGION >= DW2_REGION_EU
#define EFFECT2D_ALPHA_STEP 5
#elif DW2_REGION >= DW2_REGION_US
#define EFFECT2D_ALPHA_STEP 4
#else
#define EFFECT2D_ALPHA_STEP 4
#endif
struct Effect {char p[116];int tick;char p1[7];unsigned char alpha;int p2;int count,kind;};
void Update__9CEffect2D(struct Effect *s){if(s->alpha)s->alpha-=EFFECT2D_ALPHA_STEP;if(s->count>0){switch(s->kind){case 0:case 2:s->count-=1;break;case 1:case 3:s->count-=2;break;case 4:s->count-=5;break;}}s->tick++;}
