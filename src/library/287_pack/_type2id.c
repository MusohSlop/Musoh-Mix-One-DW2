#include "287_pack.h"

u_long _type2id(int type, int ch)
{
    u_long ret = 0;
    int sh = 0;

    if (type >= 0 && type < 10) {
        switch (_strmap[type].mask) {
        case 0xffffffffff:
            sh = 0;
            break;
        case 0xffff000000:
            sh = 24;
            break;
        case 0xff00000000:
            sh = 32;
            break;
        }
        ret = _strmap[type].id | ((u_long)ch << sh);
    }
    return ret;
}
