#include "003_system.h"

extern volatile u64 pad_old;
extern int bInitPad(int, int);
extern int sceGsSyncV(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int r_vsync(void);
#endif
extern int scePadSetMainMode(int port, int slot, int offs, int lock);
extern int scePadGetReqState(int port, int slot);
extern int scePadGetState(int port, int slot);

void init_pad(void)
{
    int state;
    int count;

    pad_old = 0;
    pad_data = 0;
    pad_tr = 0;
    pad_rp = 0;
    bInitPad(16, 4);
    state = 0;
    count = 60;
    do {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_vsync();                      /* PC: the next vertical blank (port/src/platform.c) */
#else
        sceGsSyncV(0);
#endif
        count--;
        switch (state) {
        case 0:
            if (scePadSetMainMode(0, 0, 1, 2) == 1)
                state = 1;
            break;
        case 1:
            if (scePadGetReqState(0, 0) == 0)
                count = 0;
            break;
        case 2:
            if (!scePadGetState(0, 0))
                count = 0;
            else
                state = 0;
            break;
        }
    } while (count > 0);
}
