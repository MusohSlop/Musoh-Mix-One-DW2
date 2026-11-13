#include "005_texture.h"

#define GS_SET_ALPHA(a, b, c, d, fix) \
    ((u64)(a) | ((u64)(b) << 2) | ((u64)(c) << 4) | ((u64)(d) << 6) | ((u64)(fix) << 32))
#define GS_SET_TEXA(ta0, aem, ta1) ((u64)(ta0) | ((u64)(aem) << 15) | ((u64)(ta1) << 32))

int SetAlphaEnv(u64 *packet, int mode, unsigned char ta1, unsigned char ta0, int context)
{
    int a, b, c, d;

    switch (mode) {
    case 0:
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        break;
    case 1:
        a = 0;
        b = 2;
        c = 0;
        d = 1;
        break;
    case 2:
        a = 0;
        b = 1;
        c = 0;
        d = 1;
        break;
    case 3:
        a = 2;
        b = 0;
        c = 0;
        d = 1;
        break;
    default:
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        break;
    }
    packet[1] = context == 0 ? 0x42 : 0x43;
    packet[0] = GS_SET_ALPHA(a, b, c, d, 0x80);
    packet[3] = 0x49;
    packet[2] = 0;
    packet[5] = 0x3b;
    packet[4] = GS_SET_TEXA(ta0, 1, ta1);
    packet[7] = context == 0 ? 0x4a : 0x4b;
    packet[6] = 0;
    return 16;
}
