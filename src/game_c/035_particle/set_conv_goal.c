#include "ee_macros.h"
typedef unsigned int Quad __attribute__((mode(TI)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a vu1-part object (035_particle.h VuPart): its goal at 0xb20 and state at 0xb54 on x86-64 */
typedef struct ConvPart {
    unsigned char prefix[__SIZEOF_POINTER__ == 8 ? 0xb20 : 0xb10];
    Quad goal;
    unsigned char gap[0x24];
    int state;
} ConvPart;
#else
typedef struct ConvPart {
    unsigned char prefix[0xb10];
    Quad goal;
    unsigned char gap[0x24];
    int state;
} ConvPart;
#endif
extern ConvPart *part_convP[];
void set_conv_goal(int id, const Quad *goal)
{
    ConvPart *part = part_convP[id];
    part->state = 0;
    ee_copy16(&part->goal, goal);
}
