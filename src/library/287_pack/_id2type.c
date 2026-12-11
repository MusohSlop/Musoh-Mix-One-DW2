#include "287_pack.h"

int _id2type(int *type, int *ch, u_long id)
{
    u_int i;
    int found = 0;
    u_long x;
    u_long sid;
    u_long chmask;

    for (i = 0; i < 10 && !found; i++) {
        switch (_strmap[i].mask) {
        case 0xffffffffff:
            x = id & 0xffffff0000;
            if (x == _strmap[i].id) {
                *type = i;
                *ch = id & 0xffff;
                found = 1;
            }
            break;
        case 0xffff000000:
            sid = _strmap[i].id;
            switch (sid) {
            case 0xbd20000000:
                x = id & 0xffe0000000;
                chmask = 31;
                break;
            case 0xbd80000000:
            case 0xbd88000000:
            case 0xbd90000000:
            case 0xbda0000000:
                x = id & 0xfff8000000;
                chmask = 7;
                break;
            default:
                x = id & 0xffff000000;
                chmask = 0;
                break;
            }
            if (x == sid) {
                *type = i;
                *ch = (id >> 24) & chmask;
                found = 1;
            }
            break;
        case 0xff00000000:
            sid = _strmap[i].id;
            if (sid == 0xe000000000) {
                x = id & 0xf000000000;
                chmask = 15;
            } else if (sid == 0xc000000000) {
                x = id & 0xe000000000;
                chmask = 31;
            } else {
                x = id & _strmap[i].mask;
                chmask = 0;
            }
            if (x == sid) {
                *type = i;
                *ch = (id >> 32) & chmask;
                found = 1;
            }
            break;
        }
    }
    return found;
}
