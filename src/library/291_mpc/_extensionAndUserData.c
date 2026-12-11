#include "291_mpc.h"

extern void _unknown_extension(void);
extern void _sequenceExtension(void);
extern void _sequenceDisplayExtension(void);
extern void _quantMatrixExtension(void);
extern void _copyrightExtension(void);
extern void _sequenceScalableExtension(void);
extern void _pictureDisplayExtension(void);
extern void _pictureCodingExtension(void);
extern void _pictureSpatialScalableExtension(void);
extern void _pictureTemporalScalableExtension(void);

void _extensionAndUserData(void)
{
    static void (*ext_func[])(void) = {
        _unknown_extension, _sequenceExtension, _sequenceDisplayExtension,
        _quantMatrixExtension, _copyrightExtension, _sequenceScalableExtension,
        _unknown_extension, _pictureDisplayExtension, _pictureCodingExtension,
        _pictureSpatialScalableExtension, _pictureTemporalScalableExtension,
    };
    int code;
    u_int id;

    _nextStartCode();
    while ((code = _peepBit(32)) == 0x1b5 || code == 0x1b2) {
        if (code == 0x1b5) {
            _flushBuf(32);
            id = _nextBit(4);
            id = id > 10 ? 0 : id;
            ext_func[id]();
            _nextStartCode();
        } else {
            _flushBuf(32);
            _nextStartCode();
        }
    }
}
