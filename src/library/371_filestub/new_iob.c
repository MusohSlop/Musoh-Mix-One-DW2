#include "371_filestub.h"
#include "ee_macros.h"

static _sceFsIob *new_iob(void)
{
    _sceFsIob *io;

    EE_DI();
    for (io = &_iob[0]; io < &_iob[_NFILE]; io++) {
        if (io->i_flag == 0) {
            io->i_flag = _SCE_FS_IOB_ALLOC;
            EE_EI();
            return io;
        }
    }
    EE_EI();
    return 0;
}
