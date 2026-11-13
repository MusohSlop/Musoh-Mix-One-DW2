#include "253_audiodec.h"

int kpmAudioDecStart(AudioDec *ad)
{
    koeiAdsHostTransStart();
    ad->state = AU_STATE_PLAY;
    return 1;
}
