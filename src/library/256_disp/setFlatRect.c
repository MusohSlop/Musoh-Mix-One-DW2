#include "256_disp.h"

QWORD *setFlatRect(QWORD *p, int *rect, unsigned int rgba)
{
    p = setPRIM(p, 6, 0, 0, 0, 0, 0, 1, 0, 0);
    p = setXYZ2(p, rect[0], rect[1], 0);
    p = setRGBAQ(p, rgba & 0xff, (rgba >> 8) & 0xff, (rgba >> 16) & 0xff, rgba >> 24, 0);
    p = setXYZ2(p, rect[0] + rect[2], rect[1] + rect[3], 0);
    return p;
}
