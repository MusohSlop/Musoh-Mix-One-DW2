#include "022_object.h"

void SetVibration(int port, int big, int small)
{
    if (gstatus.vibration == 1 && !(gGameMode & 8)) {
        gActuatorData[port].small = small;
        gActuatorData[port].big = big;
        gActuatorData[port].pad = 0;
        SetActuator(0, port, &gActuatorData[port]);
    }
}
