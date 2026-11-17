#include "003_system.h"
#include "042_maindata.h"
#include "054_charsel.h"

enum {
    PAD_SELECT = 0x0001,
    PAD_START = 0x0008,
    PAD_RIGHT = 0x0020,
    PAD_LEFT = 0x0080,
    PAD_CIRCLE = 0x2000,
    PAD_CROSS = 0x4000,
    ROSTER_SIZE = 28
};

typedef struct CselRosterEntry {
    unsigned char character, weapon;
} CselRosterEntry;

extern CselBuff *csel_buff;
extern int play_side_select;
extern unsigned char can_use_char[ROSTER_SIZE];
extern CselRosterEntry g_csel_char_table[ROSTER_SIZE];
extern void msSeOnMenu(unsigned int sound, unsigned char id);

int pad_charsel(void)
{
    int result = 3, i, next;

    if ((pad_data & PAD_START) && (int)(pad_data & PAD_SELECT)) {
        result = 2;
        goto reset;
    }
    if (!csel_buff->selecting_side) {
        if (maindata.stage == 6 && (pad_tr & PAD_CROSS)) {
            msSeOnMenu(4, 112);
            result = 1;
            goto reset;
        }
        if (csel_buff->timer > 0)
            return result;
        if (pad_data & PAD_LEFT) {
            int i;
            float previous_target;

            msSeOnMenu(1, 112);
            next = csel_buff->selected;
            previous_target = csel_buff->target;
            csel_buff->direction = 1;
            csel_buff->timer = 10;
            csel_buff->previous = previous_target;
            for (i = 0; i < ROSTER_SIZE; i++) {
                int candidate = next - 1;

                if (candidate < 0)
                    candidate = ROSTER_SIZE - 1;
                next = candidate;
                if (can_use_char[g_csel_char_table[next].character]) {
                    csel_buff->selected = next;
                    break;
                }
            }
            csel_buff->slot--;
            if (csel_buff->slot < 0)
                csel_buff->slot = csel_buff->count - 1;
        } else if (pad_data & PAD_RIGHT) {
            float previous_target;

            msSeOnMenu(1, 112);
            next = csel_buff->selected;
            previous_target = csel_buff->target;
            csel_buff->direction = 2;
            csel_buff->timer = 10;
            csel_buff->previous = previous_target;
            for (i = 0; i < ROSTER_SIZE; i++) {
                int candidate = next + 1;

                next = candidate % ROSTER_SIZE;
                if (can_use_char[g_csel_char_table[next].character]) {
                    csel_buff->selected = next;
                    break;
                }
            }
            csel_buff->slot = (csel_buff->slot + 1) % csel_buff->count;
        } else {
            goto confirm;
        }
    } else {
        if ((pad_tr & PAD_LEFT) && csel_buff->side == 1) {
            msSeOnMenu(0, 112);
            csel_buff->side = 0;
        } else if ((pad_tr & PAD_RIGHT) && csel_buff->side == 0) {
            msSeOnMenu(0, 112);
            csel_buff->side = 1;
        } else if (pad_tr & PAD_CROSS) {
            msSeOnMenu(4, 112);
            result = 1;
            csel_buff->timer = 0;
            play_side_select = 0;
        } else {
            goto confirm;
        }
    }
    goto done;

confirm:
    if (!(pad_tr & (PAD_CIRCLE | PAD_START)))
        goto done;
    msSeOnMenu(7, 112);
    result = 0;
reset:
    csel_buff->timer = 0;
done:
    return result;
}
