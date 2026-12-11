#include "291_mpc.h"

int _mbAddressIncrement(void)
{
    int inc = 0;
    int cont;
    u_int code;
    u_int bits;

    do {
        code = _ipuVdec(0);
        switch (code) {
        case 35:
            cont = 1;
            inc += 33;
            break;
        case 0:
            bits = _peepBit(11);
            if (_isMpeg2 && bits == 15) {
                _flushBuf(11);
                cont = 1;
                break;
            }
            _Error1("Invalid macroblock_address_increment code(0x%08x)", code);
            _isError = 1;
            return 1;
        case 34:
            cont = 1;
            break;
        default:
            inc += code;
            cont = 0;
            break;
        }
    } while (cont);
    return inc;
}
