#include "287_pack.h"

int _system_header(_sysbit *bp, _PackHeader *ph)
{
    _sysbitGet(bp, 56);
    _sysbitGet(bp, 40);
    while (_sysbitNext(bp, 1) == 1)
        _sysbitGet(bp, 24);
    return 1;
}
