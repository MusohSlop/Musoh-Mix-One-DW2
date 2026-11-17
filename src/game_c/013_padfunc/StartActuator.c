#include "013_padfunc.h"

enum {
    PAD_PORTS = sizeof(g_aPadInfo) / sizeof(g_aPadInfo[0]),
    PAD_PRIMARY_SLOT = 0,
    ONE_SHOT_DURATION = 0x7fffffff
};

typedef struct {
    unsigned char level;
    unsigned char stop;
} OneShotScript;

void StartActuator(unsigned int port, unsigned int index, unsigned char level)
{
    static OneShotScript aui8OneShot = {0, 0};
    PadInfo *pad;
    PadActuator *act;

    if (port < PAD_PORTS) {
        pad = &g_aPadInfo[port];
        if (pad->initialized && index < pad->count) {
            aui8OneShot.level = level;
            pad->direct[index] = aui8OneShot.level;
            act = &pad->act[index];
            act->active = 1;
            act->start = g_ui32PadVTimer;
            act->duration = ONE_SHOT_DURATION;
            act->data = (unsigned char *)&aui8OneShot;
            scePadSetActDirect(port, PAD_PRIMARY_SLOT, pad->direct);
        }
    }
}
