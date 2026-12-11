#include "291_mpc.h"

void _updateTempTackData(void)
{
    static int tempRefWrap = 0;
    static int tempRefOld = 0;

    if (_picture_coding_type != 3 && _temporal_reference != tempRefOld) {
        if (tempRefWrap) {
            tempRefWrap = 0;
            _tmpRefBase += 1024;
        }
        if (_temporal_reference < tempRefOld && !_tmpRefGOPreset)
            tempRefWrap = 1;
        tempRefOld = _temporal_reference;
        _tmpRefGOPreset = 0;
    }
    _trFrameNumber = _tmpRefBase + _temporal_reference;
    if (tempRefWrap && !(tempRefOld < _temporal_reference))
        _trFrameNumber += 1024;
    _trFrameNumberA = (_trFrameNumberA < _trFrameNumber) ? _trFrameNumber : _trFrameNumberA;
}
