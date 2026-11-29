#include "platform.h"
#include "003_system.h"
#include "region.h"

#if DW2_REGION == DW2_REGION_FR
#define SSEL_CURRENT_OFS 13912
#elif DW2_REGION == DW2_REGION_DE
#define SSEL_CURRENT_OFS 13624
#else
#define SSEL_CURRENT_OFS 11896           /* as 054_charsel.h */
#endif

enum {
    PAD_SELECT = 0x0001,
    PAD_START = 0x0008,
    PAD_RIGHT = 0x0020,
    PAD_LEFT = 0x0080,
#if DW2_REGION >= DW2_REGION_US
    PAD_CIRCLE = 0x4000,                /* the US decides with cross */
#else
    PAD_CIRCLE = 0x2000,
#endif
    PAD_STAGE_CONFIRM = PAD_CIRCLE | PAD_START
};

enum {
    STAGE_CONFIRMED = 0,
    STAGE_SOFT_RESET = 2,
    STAGE_SELECTING = 3
};

enum {
    STAGE_COUNT = 8,
    TRANSITION_FRAMES = 10,
    STAGE_MOVE_LEFT = 1,
    STAGE_MOVE_RIGHT = 2
};

typedef struct StageSelectWork {
    unsigned char pad[SSEL_CURRENT_OFS-8];
    int transition_frames;
    int previous_stage;
    int current_stage;
    int direction;
} StageSelectWork;

extern StageSelectWork *ssel_buff;
/* init_stagesel fills these bytes from the saved stage progress. */
extern unsigned char can_use_stage[STAGE_COUNT];
extern void msSeOnMenu(unsigned int sound, unsigned char id);

static __inline__ int SelectHeld(void)
{
    return pad_data & PAD_SELECT;
}

#if DW2_PLATFORM == DW2_PLATFORM_PC
/* (PC) the cancel button leaves the stage select for the mode menu. The screen closes as it does for a stage
   chosen (stagesel_main_loop fades it out); charsel_main sees this and goes back in place of on. */
int dw2_pc_ssel_cancel;
#endif

int pad_stagesel(void)
{
    int result = STAGE_SELECTING, index, attempt;

    /* VBlank publishes held buttons in pad_data and new presses in pad_tr. */
    if (pad_data & PAD_START) {
        if (SelectHeld()) {
            result = STAGE_SOFT_RESET;
            ssel_buff->transition_frames = 0;
            goto done;
        }
    }
    if (ssel_buff->transition_frames > 0)
        return result;
#if DW2_PLATFORM == DW2_PLATFORM_PC
    if (pad_tr & (0x6000 ^ PAD_CIRCLE)) {       /* of circle and cross, the one that does not decide */
        msSeOnMenu(4, 112);
        dw2_pc_ssel_cancel = 1;
        ssel_buff->transition_frames = 0;
        return STAGE_CONFIRMED;
    }
#endif
    if (pad_data & PAD_LEFT) {
        msSeOnMenu(0, 112);
        ssel_buff->direction = STAGE_MOVE_LEFT;
        ssel_buff->transition_frames = TRANSITION_FRAMES;
        ssel_buff->previous_stage = ssel_buff->current_stage;
        index = ssel_buff->current_stage - 1;
        for (attempt = 0; attempt < STAGE_COUNT; attempt++, index--) {
            if (index < 0) index = STAGE_COUNT - 1;
            if (can_use_stage[index]) {
                ssel_buff->current_stage = index;
                break;
            }
        }
    } else if (pad_data & PAD_RIGHT) {
        msSeOnMenu(0, 112);
        ssel_buff->direction = STAGE_MOVE_RIGHT;
        ssel_buff->transition_frames = TRANSITION_FRAMES;
        ssel_buff->previous_stage = ssel_buff->current_stage;
        index = ssel_buff->current_stage + 1;
        for (attempt = 0; attempt < STAGE_COUNT; attempt++, index++) {
            index %= STAGE_COUNT;
            if (can_use_stage[index]) {
                ssel_buff->current_stage = index;
                break;
            }
        }
    } else if (pad_tr & PAD_STAGE_CONFIRM) {
        msSeOnMenu(7, 112);
        result = STAGE_CONFIRMED;
        ssel_buff->transition_frames = 0;
    }
done:
    return result;
}
