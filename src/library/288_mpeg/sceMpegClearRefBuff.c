#include "288_mpeg.h"

int sceMpegClearRefBuff(sceMpeg *mp)
{
    if (_forwFrame) _forwFrame->isValid = 0;
    if (_forwTop) _forwTop->isValid = 0;
    if (_forwBot) _forwBot->isValid = 0;
    if (_backFrame) _backFrame->isValid = 0;
    if (_backTop) _backTop->isValid = 0;
    if (_backBot) _backBot->isValid = 0;
    return 1;
}
