#include "021_frame.h"

void set_next_motion(int motion, Frame *frame, float end)
{
    frame->next_motion = motion;
    if ((float)frame->motion_set->frames < end)
        end = frame->motion_set->frames;
    frame->end = end;
}
