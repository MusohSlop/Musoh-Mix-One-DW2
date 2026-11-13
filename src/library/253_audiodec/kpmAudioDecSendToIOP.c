#include "253_audiodec.h"

int kpmAudioDecSendToIOP(AudioDec *ad)
{
    int pos;
    int count;
    int pd;

    if (ad->state == AU_STATE_INIT)
        return 0;
    count = (ad->iopBuffSize - ad->iopLastPos < ad->count) ? ad->iopBuffSize - ad->iopLastPos : ad->count;
    count = count / 16 * 16;
    if (count != 0) {
        koeiAdsHostTransGetBufPos(&pos);
        if (pos == 0)
            return 0;
        pd = (ad->put - ad->count + ad->size) % ad->size;
        sendToIOP(pos + ad->iopLastPos, ad->data + pd, count);
        ad->count -= count;
        ad->totalBytesSent += count;
        ad->iopLastPos += count;
        if (ad->iopLastPos >= ad->iopBuffSize) {
            koeiAdsHostTransNotify(ad->iopBuffSize);
            ad->iopLastPos = 0;
        }
    }
    return count;
}
