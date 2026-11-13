#include "253_audiodec.h"

int kpmAudioDecIsPreset(AudioDec *ad)
{
    return ad->totalBytesSent >= ad->iopBuffSize;
}
