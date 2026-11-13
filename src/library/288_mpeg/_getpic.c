#include "288_mpeg.h"

int _getpic(sceMpeg *mp)
{
    _sceMpegSys *sys = mp->sys;
    int ret = 0;
    int hdr = 1;

    sys->isEnd = 0;
    if ((u_int)sys->imageBuff & 0x3f) {
        _Error1("image buffer needs to be aligned to 64byte boundary(0x%08x)", sys->imageBuff);
        return -1;
    }
    _isOutputPicture = 0;
    do {
        if (ret != -1) {
            do {
                hdr = _nextHeader();
            } while (hdr && _picture_structure != sys->structure);
        }
        switch (hdr) {
        case 0:
            _sceMpegFlush(mp);
            sys->isEnd = 1;
            break;
        case 1:
            sys->countI = sys->countP = sys->countB = 0;
            ret = _decodeOrSkip(mp, sys->countI, sys->decodeModeI);
            sys->countI++;
            break;
        case 2:
            ret = _decodeOrSkip(mp, sys->countP, sys->decodeModeP);
            sys->countP++;
            break;
        case 3:
        case 4:
            ret = _decodeOrSkip(mp, sys->countB, sys->decodeModeB);
            sys->countB++;
            break;
        }
    } while (!_isOutputPicture);
    return 1;
}
