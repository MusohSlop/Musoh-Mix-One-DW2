#include "254_videodec.h"

void proceedAudio(void)
{
    kpmAudioDecSendToIOP(&pPlayMovWork->audioDec);
}
