#include "region.h"
#if DW2_REGION >= DW2_REGION_US
/* US: one ASCII byte per digit. */
int _luspr(unsigned char **out, long long value)
{
    int n;
    unsigned int character;
    if (value < 10) {
        character = (int)value + '0';
        *(*out)++ = character;
        return 1;
    }
    n = _luspr(out, value / 10);
    _luspr(out, value % 10);
    return n + 1;
}
#else
int _luspr(unsigned char **out, long long value)
{
    int n;
    unsigned int character;
    if (value < 10) {
        character = (int)value + 0x824f;
        *(*out)++ = character >> 8;
        *(*out)++ = character;
        return 2;
    }
    n = _luspr(out, value / 10);
    _luspr(out, value % 10);
    return n + 2;
}
#endif
