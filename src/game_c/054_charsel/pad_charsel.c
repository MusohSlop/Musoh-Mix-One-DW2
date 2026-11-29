#include "platform.h"
#include "003_system.h"
#include "042_maindata.h"
#include "054_charsel.h"

enum {
    PAD_SELECT = 0x0001,
    PAD_START = 0x0008,
    PAD_RIGHT = 0x0020,
    PAD_LEFT = 0x0080,
    PAD_CIRCLE = CSEL_PAD_DECIDE,
    PAD_CROSS = CSEL_PAD_CANCEL,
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
        csel_buff->timer = 0;
        result = 2;
        goto done;
    }
    if (!csel_buff->selecting_side) {
        if (maindata.stage == CSEL_STAGE_FREE && (pad_tr & PAD_CROSS)) {
            msSeOnMenu(4, 112);
            result = 1;
            goto reset;
        }
#if DW2_PLATFORM == DW2_PLATFORM_PC
        /* (PC) the cancel button leaves the character select in the other modes too: back to the mode menu
           (charsel_main). The PS2 game has no way back there but the reset of START and SELECT. */
        if (maindata.stage != CSEL_STAGE_FREE && (pad_tr & PAD_CROSS)) {
            msSeOnMenu(4, 112);
            result = 1;
            goto reset;
        }
#endif
        if (csel_buff->timer > 0)
            return result;
        if (pad_data & PAD_LEFT) {
            float previous_target;

            msSeOnMenu(1, 112);
            previous_target = csel_buff->target;
            csel_buff->direction = 1;
            csel_buff->timer = 10;
            csel_buff->previous = previous_target;
            next = csel_buff->selected - 1;
            for (i = 0; i < ROSTER_SIZE; i++, next--) {
                if (next < 0)
                    next = ROSTER_SIZE - 1;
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
            previous_target = csel_buff->target;
            csel_buff->direction = 2;
            csel_buff->timer = 10;
            csel_buff->previous = previous_target;
            next = csel_buff->selected + 1;
            for (i = 0; i < ROSTER_SIZE; i++, next++) {
                next %= ROSTER_SIZE;
                if (can_use_char[g_csel_char_table[next].character]) {
                    csel_buff->selected = next;
                    break;
                }
            }
            csel_buff->slot = (csel_buff->slot + 1) % csel_buff->count;
        } else if (pad_tr & (PAD_CIRCLE | PAD_START)) {
            msSeOnMenu(7, 112);
            result = 0;
            csel_buff->timer = 0;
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
        } else if (pad_tr & (PAD_CIRCLE | PAD_START)) {
            msSeOnMenu(7, 112);
            result = 0;
            csel_buff->timer = 0;
        }
    }
    goto done;

reset:
    csel_buff->timer = 0;
done:
    return result;
}
