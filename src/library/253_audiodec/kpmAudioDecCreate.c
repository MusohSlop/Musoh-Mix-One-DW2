#include "253_audiodec.h"

int kpmAudioDecCreate(AudioDec *ad, unsigned char *buff, int buffSize, int iopBuffSize)
{
    ad->state = AU_STATE_INIT;
    ad->hdrCount = 0;
    ad->put = 0;
    ad->count = 0;
    ad->totalBytes = 0;
    ad->totalBytesSent = 0;
    ad->iopLastPos = 0;
    ad->data = buff;
    ad->size = buffSize;
    ad->iopBuffSize = iopBuffSize;
    koeiAdsHostTransGetBufPos(&ad->iopBuff);
    return ad->iopBuff != 0;
}
