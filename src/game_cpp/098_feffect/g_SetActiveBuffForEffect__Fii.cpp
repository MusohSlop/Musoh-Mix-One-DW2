#include "098_feffect.h"

void g_SetActiveBuffForEffect(int half, int buff)
{
    _nHalfOffset = half ? 0 : 8;
    _nActiveBuff = buff ? 0 : 0x8c000;
}
