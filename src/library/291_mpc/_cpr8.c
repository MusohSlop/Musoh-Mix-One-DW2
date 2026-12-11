#include "291_mpc.h"

void _cpr8(_RefImage *ref)
{
    _sceMpegSys *sys = _theSceMpeg->sys;
    u_int src = (u_int)ref->buf & 0x0fffffff;
    u_int dst = (u_int)sys->imageBuff & 0x0fffffff;
    u_int d;
    int size, stride, nfield, qwc, i, j;

    if (_picture_structure == 3 || sys->ie0 == 0) {
        size = ref->mbh * 384;
        qwc = size >> 4;
        stride = sys->ie0 ? (sys->ie0 >> 4) * 384 : size;
        nfield = 1;
    } else {
        stride = (sys->ie0 >> 4) * 192;
        size = (ref->mbh >> 1) * 384;
        nfield = 2;
        qwc = size >> 4;
    }
    for (i = 0; i < nfield; i++) {
        d = dst;
        for (j = 0; j < ref->mbw; j++) {
            *SPRTO_SADR = 0;
            *SPRTO_MADR = src;
            *SPRTO_QWC = qwc;
            *SPRTO_CHCR = 0x101;
            while (*SPRTO_CHCR & 0x100)
                ;
            *SPRFR_SADR = 0;
            *SPRFR_MADR = d;
            *SPRFR_QWC = qwc;
            *SPRFR_CHCR = 0x100;
            while (*SPRFR_CHCR & 0x100)
                ;
            while (*SPRFR_QWC)
                ;
            d += stride;
            src += size;
        }
        dst += sys->ie4 * 192;
    }
}
