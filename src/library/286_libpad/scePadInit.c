#include "286_libpad.h"

int scePadInit(int mode)
{
    int i;

    if (isInit) {
        printf("WARRNING : Already Initialize\n");
        return 1;
    }
    isInit = 1;
    sceSifInitRpc(0);
    while (1) {
        sceSifBindRpc(&padsif[0], 0x8000010f, 0);
        if (padsif[0].serve != 0)
            break;
        i = 0x10000;
        while (i--)
            ;
    }
    while (1) {
        sceSifBindRpc(&padsif[1], 0x8000011f, 0);
        if (padsif[1].serve != 0)
            break;
        i = 0x10000;
        while (i--)
            ;
    }
    return scePadInit2(mode);
}
