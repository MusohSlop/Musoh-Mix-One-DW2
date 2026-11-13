#include "013_padfunc.h"

void StartActuator(unsigned int port, unsigned int index, unsigned char level)
{
    static unsigned char aui8OneShot[2] = {0, 0};
    PadInfo *pad;
    PadActuator *act;

    if (port < 2) {
        pad = &g_aPadInfo[port];
        if (pad->initialized && index < pad->count) {
            pad->direct[index] = level;
            act = &pad->act[index];
            aui8OneShot[0] = level;
            act->active = 1;
            act->data = aui8OneShot;
            act->duration = 0x7fffffff;
            act->start = g_ui32PadVTimer;
            scePadSetActDirect(port, 0, pad->direct);
        }
    }
}
