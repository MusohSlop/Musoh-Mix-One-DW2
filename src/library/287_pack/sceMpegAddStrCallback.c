#include "287_pack.h"

sceMpegCallback sceMpegAddStrCallback(sceMpeg *mp, int strType, int ch, sceMpegCallback cb, void *data)
{
    _sceMpegSys *sys = mp->sys;
    _StrEntry *e = (_StrEntry *)sys->wbuf;
    sceMpegCallback old = 0;
    u_long id = _type2id(strType, ch);
    int i;

    for (i = 0; i < sys->i48; i++) {
        if (id == e[i].id) {
            old = e[i].func;
            break;
        }
    }
    if (i < 64) {
        e[i].id = id;
        e[i].mask = _strmap[strType].mask;
        e[i].func = cb;
        e[i].data = data;
        sys->i48++;
    }
    return old;
}
