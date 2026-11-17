#include "003_system.h"

enum {
    PAD_SELECT = 0x0001,
    PAD_START = 0x0008,
    PAD_RIGHT = 0x0020,
    PAD_LEFT = 0x0080,
    PAD_CIRCLE = 0x2000,
    STAGE_COUNT = 8
};

typedef struct StageSelectWork {
    char pad[0x2e70];
    int timer, previous, current, direction;
} StageSelectWork;

extern StageSelectWork *ssel_buff;
extern unsigned char can_use_stage[STAGE_COUNT];
extern void msSeOnMenu(unsigned int sound, unsigned char id);

static __inline__ int ResetPressed(void)
{
    return pad_data & PAD_SELECT;
}

int pad_stagesel(void)
{
    int result = 3, index, i;

    if (pad_data & PAD_START) {
        if (ResetPressed()) {
            result = 2;
            goto reset_timer;
        }
    }
    if (ssel_buff->timer > 0)
        return result;
    if (pad_data & PAD_LEFT) {
        msSeOnMenu(0, 112);
        ssel_buff->timer = 10;
        ssel_buff->previous = ssel_buff->current;
        ssel_buff->direction = 1;
        index = ssel_buff->current;
        for (i = 0; i < STAGE_COUNT; i++) {
            int candidate = index - 1;

            index = candidate < 0 ? STAGE_COUNT - 1 : candidate;
            if (can_use_stage[index]) {
                ssel_buff->current = index;
                break;
            }
        }
    } else if (pad_data & PAD_RIGHT) {
        msSeOnMenu(0, 112);
        ssel_buff->direction = 2;
        ssel_buff->timer = 10;
        ssel_buff->previous = ssel_buff->current;
        index = ssel_buff->current;
        for (i = 0; i < STAGE_COUNT; i++) {
            int candidate = index + 1;

            index = candidate % STAGE_COUNT;
            if (can_use_stage[index]) {
                ssel_buff->current = index;
                break;
            }
        }
    } else if (pad_tr & (PAD_CIRCLE | PAD_START)) {
        msSeOnMenu(7, 112);
        result = 0;
reset_timer:
        ssel_buff->timer = 0;
    }
    return result;
}
