#include "253_audiodec.h"

void kpmAudioDecEndPut(AudioDec *ad, int size)
{
    int hdr_add;

    if (ad->state == AU_STATE_INIT) {
        hdr_add = (sizeof(SpuStreamHeader) - ad->hdrCount < size) ? sizeof(SpuStreamHeader) - ad->hdrCount : size;
        ad->hdrCount += hdr_add;
        if (ad->hdrCount >= sizeof(SpuStreamHeader)) {
            ad->state = AU_STATE_PRESET;
            koeiAdsHostTransSetInfo((ad->hdr.rate * 5994 + 3000) / 6000, ad->hdr.interSize);
        }
        size -= hdr_add;
    }
    ad->put = (ad->put + size) % ad->size;
    ad->count += size;
    ad->totalBytes += size;
}
