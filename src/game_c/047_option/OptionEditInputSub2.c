#define OC_REGION_ONLY
#include "047_option.h"
struct Message74{int value,previous,handle;};
struct Option74{unsigned char pad0[OC_OFS(0x38e24 + OC_GROW)];struct Message74 messages[8];unsigned char pad1[16];int selected;};
extern struct Option74 *ocp;
int OptionEditInputSub2(unsigned input){if(input==256){goto L4;}if(input<257){goto end;}if(input==4096){goto L0;}if(input<4097){if(input==1024){goto L5;}if(input<1025){if(input==512){goto L6;}goto end;}if(input==2048){goto L7;}goto end;}if(input==16384){goto L1;}if(input<16385){if(input==8192){goto L3;}goto end;}if(input==32768){goto L2;}goto end;L0:return ocp->messages[0].value;L1:return ocp->messages[1].value;L2:return ocp->messages[2].value;L3:return ocp->messages[3].value;L7:return ocp->messages[7].value;L6:return ocp->messages[6].value;L5:return ocp->messages[5].value;L4:return ocp->messages[4].value;end:return 0;}
