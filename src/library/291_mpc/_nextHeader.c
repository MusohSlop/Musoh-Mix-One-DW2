#include "291_mpc.h"

extern long _headerPts, _headerDts;
extern void _sequenceHeader(void);
extern void _groupOfPicturesHeader(void);
extern void _pictureHeader(void);

int _nextHeader(void)
{
    sceMpegCbDataTimeStamp cb;

    for (;;) {
        _nextStartCode();
        switch (_nextBit(32)) {
        case 0x1b3:
            _sequenceHeader();
            break;
        case 0x1b8:
            _groupOfPicturesHeader();
            break;
        case 0x100:
            _pictureHeader();
            cb.type = 5;
            cb.pts = -1;
            cb.dts = -1;
            _dispatchMpegCallback(_theSceMpeg, (sceMpegCbData *)&cb);
            _headerPts = cb.pts;
            _headerDts = cb.dts;
            return _picture_coding_type;
        case 0x1b7:
            return 0;
        }
    }
}
