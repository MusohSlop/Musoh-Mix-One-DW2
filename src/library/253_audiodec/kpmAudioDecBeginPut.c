#include "253_audiodec.h"

void kpmAudioDecBeginPut(AudioDec *ad, unsigned char **ptr0, int *len0, unsigned char **ptr1, int *len1)
{
    int len;

    if (ad->state == AU_STATE_INIT) {
        *ptr0 = (unsigned char *)&ad->hdr + ad->hdrCount;
        *len0 = AU_HDR_SIZE - ad->hdrCount;
        *ptr1 = ad->data;
        *len1 = ad->size;
        return;
    }
    len = ad->size - ad->count;
    if (ad->size - ad->put >= len) {
        *ptr0 = ad->data + ad->put;
        *len0 = len;
        *ptr1 = 0;
        *len1 = 0;
    } else {
        *ptr0 = ad->data + ad->put;
        *len0 = ad->size - ad->put;
        *ptr1 = ad->data;
        *len1 = len - (ad->size - ad->put);
    }
}
