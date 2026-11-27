#include "253_audiodec.h"
#include "region.h"

void kpmAudioDecEndPut(AudioDec *ad, int size)
{
    int hdr_add;

    if (ad->state == AU_STATE_INIT) {
        hdr_add = (sizeof(SpuStreamHeader) - ad->hdrCount < size) ? sizeof(SpuStreamHeader) - ad->hdrCount : size;
        ad->hdrCount += hdr_add;
        if (ad->hdrCount >= sizeof(SpuStreamHeader)) {
            ad->state = AU_STATE_PRESET;
#if DW2_REGION >= DW2_REGION_EU
            /* EU (PAL): no 59.94/60 rate scaling */
            koeiAdsHostTransSetInfo(ad->hdr.rate, ad->hdr.interSize);
#else
            koeiAdsHostTransSetInfo((ad->hdr.rate * 5994 + 3000) / 6000, ad->hdr.interSize);
#endif
        }
        size -= hdr_add;
    }
    ad->put = (ad->put + size) % ad->size;
    ad->count += size;
    ad->totalBytes += size;
}
