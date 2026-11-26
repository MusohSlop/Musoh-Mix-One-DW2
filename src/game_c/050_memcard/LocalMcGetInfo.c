/* US-only (SLUS_200.79 0x28cfa0): blocking sceMcGetInfo/sceMcSync of port 0 slot 0, 100 tries each. */
#include "050_memcard.h"

#if DW2_REGION >= DW2_REGION_US

int LocalMcGetInfo(void)
{
    int type, free, format, cmd, result;
    int i, r;
    cmd = 0;
    result = -10;
    type = 0;
    free = 0;
    format = 0;
    i = 0;
    do {
        r = sceMcGetInfo(0, 0, &type, &free, &format);
        i++;
    } while (i < 100 && r != 0);
    if (r != 0) return 0;
    i = 0;
    do {
        r = sceMcSync(0, &cmd, &result);
        i++;
    } while (i < 100 && r != 1);
    if (r != 1) return 0;
    if (result <= -11) return 0;
    return r;
}
#endif
