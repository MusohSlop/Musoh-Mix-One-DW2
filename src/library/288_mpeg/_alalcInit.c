#include "288_mpeg.h"

void _alalcInit(_alalc *a, u_char *top, int size)
{
    a->top = top;
    a->size = size;
    a->cur = top;
    a->dyn = top;
}
