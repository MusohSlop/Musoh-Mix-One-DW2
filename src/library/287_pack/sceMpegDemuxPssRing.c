#include "287_pack.h"

int sceMpegDemuxPssRing(sceMpeg *mp, u_char *pss, int size, u_char *buf, int bufsize)
{
    _sysbit sbp;
    struct {
        _PackHeader pack;
        u_long pad10;
        _PESPacket pes;
    } pack, *pk = &pack;
    _sysbit *bp = &sbp;
    sceMpegCbDataStr cb;
    _sceMpegSys *sys = mp->sys;
    void *defData = 0;
    _StrEntry *e = (_StrEntry *)sys->wbuf;
    sceMpegCallback defFunc = 0;
    int ret = 0;
    int cont = 1;
    int i;
    int limit;

    _sysbitInit(bp, pss, buf, bufsize);
    for (i = 0; !defFunc && i < sys->i48; i++) {
        if (e[i].id == 0xbdff000000) {
            defFunc = e[i].func;
            defData = e[i].data;
        }
    }
    limit = size * 8;
next_pack:
    {
        if (_sysbitNext(bp, 32) == 0x1ba)
            _pack_header(bp, &pk->pack);
        while (_sysbitNext(bp, 24) == 1 && _sysbitNext(bp, 32) != 0x1ba
               && _sysbitNext(bp, 32) != 0x1b9 && bp->total < limit && cont) {
            _PES_packet(bp, &pk->pes);
            if (bp->total <= limit) {
                for (i = 0; i < sys->i48; i++) {
                    if ((pk->pes.id & e[i].mask) == e[i].id) {
                        cb.type = 6;
                        cb.header = _sysbitPtr(bp, pk->pes.hdrPos);
                        cb.data = _sysbitPtr(bp, pk->pes.dataPos);
                        cb.len = pk->pes.dataLen;
                        cb.pts = pk->pes.pts;
                        cb.dts = pk->pes.dts;
                        cont = e[i].func(mp, (sceMpegCbData *)&cb, e[i].data);
                        break;
                    }
                }
                if (i == sys->i48 && defFunc) {
                    cb.type = 6;
                    cb.header = _sysbitPtr(bp, pk->pes.hdrPos);
                    cb.data = _sysbitPtr(bp, pk->pes.dataPos);
                    cb.len = pk->pes.dataLen;
                    cb.pts = pk->pes.pts;
                    cb.dts = pk->pes.dts;
                    cont = defFunc(mp, (sceMpegCbData *)&cb, defData);
                }
                if (cont)
                    ret = bp->total / 8;
            }
        }
    }
    if (bp->total <= limit && _sysbitNext(bp, 32) == 0x1ba)
        goto next_pack;
    return ret;
}
