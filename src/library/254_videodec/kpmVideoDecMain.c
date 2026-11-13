#include "254_videodec.h"

void kpmVideoDecMain(VideoDec *vd)
{
    kpmViBufReset(&vd->vibuf);
    kpmVoBufReset(&pPlayMovWork->voBuf);
    decBs0(vd);
    while (pPlayMovWork->voBuf.count)
        ;
    kpmVideoDecSetState(vd, 3);
}
