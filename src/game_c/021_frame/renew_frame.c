#include "021_frame.h"
#include "region.h"
/* Europe runs at 50 Hz: per-frame speeds, steps and the motion thresholds tied to them are the US value
   times 1.2 (folded in single precision: 14.0f * 1.2f is 16.8f's 0x41866667). */
#ifndef PAL_SCALE
#if DW2_REGION >= DW2_REGION_EU
#define PAL_SCALE(x) ((x) * 1.2f)
#else
#define PAL_SCALE(x) (x)
#endif
#endif

#if DW2_REGION >= DW2_REGION_EU
#define TURN_STEP 0.10471976f   /* Europe: 6 degrees a frame (US 5) */
#else
#define TURN_STEP 0.087266468f
#endif

void renew_frame(FrameUnit *unit)
{
    Frame *frame = &unit->frame;
    int done;
    Frame *rider;

    if (frame->input.bits & 0xffffffff00000000ULL) {
        float y = (float)frame->input.axes.y;
        float x = (float)frame->input.axes.x;
        frame->input_direction = ee_vu0_atan2(y, x);
    } else
        frame->input_direction = 6.2831853f;
    if (frame->entry->flags < 0 && !(frame->controls & 0x4000) && !(frame->entry->flags & 0x100))
        bow_action(frame);
    rider = frame->rider;
    if (rider && (frame->entry->flags & 0x08000000)) {
        if (frame->entry->flags & 0x20000000) {
            unsigned short y = frame->input.axes.y;
            unsigned int controls = frame->controls;
            rider->input.axes.y = y;
            rider->controls = controls;
            rider->input.axes.x = frame->input.axes.x;
        } else {
            rider->input.axes.y = 0;
            rider->input.axes.x = 0;
            rider->controls = 0;
        }
    }
    done = frame->current >= frame->end;
    if (!done) {
        if (!(gGameMode & 16)) {
            done = attack_action(unit);
            if (done)
                frame->step = 0.0f;
        }
        if (!done)
            normal_action(unit);
    }
    if (frame->motion >= 128 && CheckOfViewEmergency()) {
        if (frame->current <= (float)frame->animation->first_frame) {
            if (!(frame->animation->flags & 8) && frame->distance < 250.0f)
                frame->direction = frame->target_direction;
            else
                frame->direction = frame->input_direction;
            if (frame->direction == 6.2831853f)
                frame->step = 0.0f;
            else
                frame->step = ee_div_s(ee_fabs_mask(frame->direction), TURN_STEP) + 1.0f;
        } else
            frame->step = 0.0f;
    }
    run_frame(frame);
    set_motion_effect(unit);
    if (!unit->bytes[28] && (unit->frame.entry->flags & 0x2014))
        unit->bytes[47] = 0;
    if (!unit->bytes[23] && (unsigned)((unsigned short)frame->motion - 123) >= 2)
        msSeOffId(0, 1);
    if (unit->bytes[28] && !frame->active && (unsigned)((unsigned short)frame->motion - 47) < 2) {
        unit->bytes[29] = 0;
        if (unit->bytes[21] == 1)
            AppearUnitItem(unit);
    }
    check_status(unit);
}
