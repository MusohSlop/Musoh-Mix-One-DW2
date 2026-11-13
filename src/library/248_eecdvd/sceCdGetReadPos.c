#include "248_eecdvd.h"

unsigned int sceCdGetReadPos(void)
{
    if (sceCdCbfunc_num == 1)
        return *(unsigned int *)CD_UNCACHED(_Read_cur_pos);
    return 0;
}
