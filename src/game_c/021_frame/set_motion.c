#include "021_frame.h"

void set_motion(float blend, int motion, Frame *frame)
{
    MotionEntry *motions;
    MotionSet *set;

    if (!(frame->entry->flags & 0x800000))
        frame->motion_flags |= 1;
    motions = frame->motions;
    frame->motion = motion;
    frame->entry = &motions[motion];
    if (!((gGameMode & 6) && !(gGameMode & 0x10)) && !motion)
        frame->motion_set = (MotionSet *)motions[frame->alt_motion].param;
    else
        frame->motion_set = (MotionSet *)frame->entry->param;
    if ((float)frame->motion_set->frames <= blend)
        blend = (float)frame->motion_set->frames - PAL_SCALE(1.0f);
    set = frame->motion_set;
    frame->next_motion = 511;
    frame->current = blend;
    frame->motion_flags |= 2;
    if ((!(gGameMode & 6) || (gGameMode & 0x10)) && motion == 76)
        frame->speed = 2.5f;
    else
        frame->speed = PAL_SCALE(1.0f);
    frame->end = (float)set->frames;
    frame->animation = motion < 128 ? frame->animations : frame->animations + motion - 128;
    frame->input.half[0] &= ~2;
}
