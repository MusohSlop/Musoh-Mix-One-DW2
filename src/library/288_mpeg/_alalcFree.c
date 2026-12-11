#include "288_mpeg.h"

void _alalcFree(_alalc *a)
{
    a->cur = a->dyn;
}
