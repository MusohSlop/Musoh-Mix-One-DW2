#include "371_filestub.h"
#include "ee_macros.h"

static _sceIob *new_iob(void)
{
    _sceIob *io;

    EE_DI();
    for (io = &_iob[0]; io < &_iob[_NFILE]; io++) {
        if (io->flags == 0) {
            io->flags = _SCE_FS_IOB_ALLOC;
            EE_EI();
            return io;
        }
    }
    EE_EI();
    return 0;
}
