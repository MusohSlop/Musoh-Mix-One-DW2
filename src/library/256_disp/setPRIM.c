#include "256_disp.h"

QWORD *setPRIM(QWORD *p, unsigned int prim, unsigned int iip, unsigned int tme, unsigned int fge,
               unsigned int abe, unsigned int aa1, unsigned int fst, unsigned int ctxt, unsigned int fix)
{
    return setGIFad(p, 0x00, (unsigned long)prim | (unsigned long)iip << 3 | (unsigned long)tme << 4 | (unsigned long)fge << 5
                    | (unsigned long)abe << 6 | (unsigned long)aa1 << 7 | (unsigned long)fst << 8 | (unsigned long)ctxt << 9
                    | (unsigned long)fix << 10);
}
