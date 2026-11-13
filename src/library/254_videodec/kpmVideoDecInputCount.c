#include "254_videodec.h"

int kpmVideoDecInputCount(VideoDec *vd)
{
    return kpmViBufCount(&vd->vibuf);
}
