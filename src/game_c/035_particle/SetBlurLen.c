#include "035_particle.h"

void SetBlurLen(VuPart *part, float len)
{
    part->speed = len;
    part->life = 1.0f / len;
}
