#include "250_playmov.h"

void termAll(void)
{
    if (pPlayMovWork) {
        if (pPlayMovWork->initDone) {
            if (pPlayMovWork->thid1 != -1) {
                TerminateThread(pPlayMovWork->thid1);
                DeleteThread(pPlayMovWork->thid1);
            }
            if (pPlayMovWork->thid0 != -1) {
                TerminateThread(pPlayMovWork->thid0);
                DeleteThread(pPlayMovWork->thid0);
            }
            DisableIntc(2);
            if (pPlayMovWork->vblankHid != -1)
                RemoveIntcHandler(2, pPlayMovWork->vblankHid);
            kpmVideoDecDelete(&pPlayMovWork->videoDec);
            kpmAudioDecDelete(&pPlayMovWork->audioDec);
        }
        if (iStrMode)
            sceCdStStop();
        if (pPlayMovWork->iopBuf)
            sceSifFreeIopHeap(pPlayMovWork->iopBuf);
        free(pPlayMovWork);
        pPlayMovWork = 0;
    }
    koeiAdsHostTransTerm();
}
