#include "003_system.h"

enum {
    PAD_SELECT = 0x0001,
    PAD_START = 0x0008,
    PAD_RIGHT = 0x0020,
    PAD_LEFT = 0x0080,
    PAD_CIRCLE = 0x2000,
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
    unsigned char pad[0x2e70];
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
    if (pad_data & PAD_LEFT) {
        msSeOnMenu(0, 112);
        ssel_buff->direction = STAGE_MOVE_LEFT;
        ssel_buff->transition_frames = TRANSITION_FRAMES;
        ssel_buff->previous_stage = ssel_buff->current_stage;
        index = ssel_buff->current_stage;
        for (attempt = 0; attempt < STAGE_COUNT; attempt++) {
            int candidate = index - 1;

            index = candidate < 0 ? STAGE_COUNT - 1 : candidate;
            if (can_use_stage[index]) {
                ssel_buff->current_stage = index;
                break;
            }
        }
    } else if (pad_data & PAD_RIGHT) {
        msSeOnMenu(0, 112);
        ssel_buff->direction = STAGE_MOVE_RIGHT;
        ssel_buff->transition_frames = TRANSITION_FRAMES;
        index = ssel_buff->current_stage;
        ssel_buff->previous_stage = index;
        for (attempt = 0; attempt < STAGE_COUNT; attempt++) {
            int candidate = index + 1;

            index = candidate % STAGE_COUNT;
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
