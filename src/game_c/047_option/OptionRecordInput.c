#define OC_REGION_ONLY
#include "047_option.h"
typedef unsigned long long u64;
extern volatile u64 pad_tr,pad_rp;
extern u64 opad[14];
struct Option48 { unsigned char prefix[OC_OFS(0x38dc4)];int changed;unsigned char gap[0x110 + OC_GROW];u64 pressed,repeated;};
extern struct Option48 *ocp;
extern struct { unsigned char prefix[0x80];unsigned int record[3]; } gstatus;
extern void OSeBatsu(void),OSeMove(void);
int OptionRecordInput(int frame,int category){unsigned i;ocp->pressed=pad_tr;ocp->repeated=pad_rp;for(i=0;i<14;i++){u64 pressed=ocp->pressed&opad[i];if(pressed==0x400)goto repeat;if(pressed<0x401)goto repeat;
#if DW2_REGION >= DW2_REGION_US
if(pressed!=0x2000)goto repeat;   /* US: 0x2000 cancels */
#else
if(pressed==0x2000)goto repeat;if(pressed<0x2001)goto repeat;if(pressed!=0x4000)goto repeat;
#endif
OSeBatsu();return 1;repeat:pressed=ocp->repeated&opad[i];if(pressed==0x20)goto next;if(pressed<0x21)continue;if(pressed==0x40)continue;if(pressed!=0x80)continue;OSeMove();gstatus.record[category]=gstatus.record[category]?gstatus.record[category]-1:10;ocp->changed=1;return 0;next:OSeMove();gstatus.record[category]=(gstatus.record[category]+1)%11;ocp->changed=1;return 0;}return 0;}