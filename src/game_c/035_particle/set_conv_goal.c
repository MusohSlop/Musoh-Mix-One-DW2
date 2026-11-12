#include "ee_macros.h"
typedef unsigned int Quad __attribute__((mode(TI)));
typedef struct ConvPart {
    unsigned char prefix[0xb10];
    Quad goal;
    unsigned char gap[0x24];
    int state;
} ConvPart;
extern ConvPart *part_convP[];
void set_conv_goal(int id, const Quad *goal)
{
    ConvPart *part = part_convP[id];
    part->state = 0;
    ee_copy16(&part->goal, goal);
}
