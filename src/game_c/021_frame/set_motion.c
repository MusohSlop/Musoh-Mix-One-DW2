#include "021_frame.h"
#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
#endif
/* Europe runs at 50 Hz: per-frame speeds, steps and the motion thresholds tied to them are the US value
   times 1.2 (folded in single precision: 14.0f * 1.2f is 16.8f's 0x41866667). */
#ifndef PAL_SCALE
#if DW2_PAL
#define PAL_SCALE(x) ((x) * 1.2f)
#else
#define PAL_SCALE(x) (x)
#endif
#endif

void set_motion(float blend, int motion, Frame *frame)
{
    MotionEntry *motions;
    MotionSet *set;

    if (!(frame->entry->flags & 0x800000))
        frame->motion_flags |= 1;
    motions = frame->motions;
    frame->motion = motion;
    frame->entry = &motions[motion];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC (64-bit): an entry keeps its motion set's offset from itself (init_motion_data2, InitSelectCharaModels) */
    if (!((gGameMode & 6) && !(gGameMode & 0x10)) && !motion)
        frame->motion_set = DW2_FILE_PTR(MotionSet, &motions[frame->alt_motion], motions[frame->alt_motion].param);
    else
        frame->motion_set = DW2_FILE_PTR(MotionSet, frame->entry, frame->entry->param);
#else
    if (!((gGameMode & 6) && !(gGameMode & 0x10)) && !motion)
        frame->motion_set = (MotionSet *)motions[frame->alt_motion].param;
    else
        frame->motion_set = (MotionSet *)frame->entry->param;
#endif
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
