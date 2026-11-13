#include "059_evefunc.h"

static __inline__ short *EventSearchCommand(short *cmd, int *codes, int count, int *found)
{
    int i;

    for (;;) {
        for (i = 0; i < count; i++) {
            if (codes[i] == *cmd) {
                *found = codes[i];
                return cmd;
            }
        }
        cmd += 16;
    }
}

short *g_EventSetElse(short *cmd)
{
    int codes[2];
    int found;
    int depth;

    if (_sMotEveData.else_flag[_sMotEveData.nest - 1]) {
        _sMotEveData.else_flag[_sMotEveData.nest - 1] = 0;
        codes[0] = 0x20;
        codes[1] = 0x22;
        depth = 0;
        do {
            cmd = EventSearchCommand(cmd, codes, 2, &found);
            if (found == 0x20)
                depth++;
            else
                depth--;
            cmd += 16;
        } while (depth >= 0);
        cmd -= 32;
    }
    return cmd;
}
