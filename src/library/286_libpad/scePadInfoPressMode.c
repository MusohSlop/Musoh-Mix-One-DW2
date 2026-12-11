#include "286_libpad.h"

int scePadInfoPressMode(int port, int slot)
{
    return scePadGetButtonMask(port, slot) == 0x3ffff;
}
