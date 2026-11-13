#include "253_audiodec.h"

int kpmAudioDecReset(AudioDec *ad)
{
    koeiAdsHostTransStop();
    return 1;
}
