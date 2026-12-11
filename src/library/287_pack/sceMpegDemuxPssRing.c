#include "287_pack.h"

/* The SDK's libmpeg.h types the callback kind as enum sceMpegCbType, while the shared
   include/288_mpeg.h still declares it int (shared headers go through main). The enum has its
   own alias set, so the scheduler may load pes.hdrPos ahead of the cb.type store, as the
   original does in both callback blocks. */
typedef enum {
    sceMpegCbError,
    sceMpegCbNodata,
    sceMpegCbStopDMA,
    sceMpegCbRestartDMA,
    sceMpegCbBackground,
    sceMpegCbTimeStamp,
    sceMpegCbStr
} sceMpegCbType;

typedef struct {
    sceMpegCbType type;
    u_char *header;
    u_char *data;
    u_int len;
    long pts;
    long dts;
} _CbDataStr;           /* sceMpegCbDataStr with the SDK field type */

int sceMpegDemuxPssRing(sceMpeg *mp, u_char *pss, int size, u_char *buf, int bufsize)
{
    _sysbit sbp;
    struct {
        _PackHeader pack;
        u_long pad10;
        _PESPacket pes;
    } pack, *pk = &pack;
    _sysbit *bp;
    _CbDataStr cb;
    _sceMpegSys *sys = mp->sys;
    void *defData;
    _StrEntry *e;
    sceMpegCallback defFunc;
    int ret;
    int cont;
    int i;

    e = (_StrEntry *)sys->wbuf;
    defFunc = 0;
    defData = 0;
    ret = 0;
    cont = 1;
    _sysbitInit(&sbp, pss, buf, bufsize);
    bp = &sbp;
    for (i = 0; !defFunc && i < sys->i48; i++) {
        if (e[i].id == 0xbdff000000) {
            defFunc = e[i].func;
            defData = e[i].data;
        }
    }
    /* FAKEMATCH: the original has a loop-begin note right before next_pack (its label gets the
       8-byte loop alignment at +0xc8 and the closing goto fills its slot from the target) while
       the exit tests after the block are outside any loop; a one-pass do/while(0) around the
       labelled block reproduces both. A real do/while or for(;;) marks the exits as loop exits. */
    do {
 next_pack:
        if (_sysbitNext(bp, 32) == 0x1ba)
            _pack_header(bp, &pk->pack);
        while (_sysbitNext(bp, 24) == 1 && _sysbitNext(bp, 32) != 0x1ba
               && _sysbitNext(bp, 32) != 0x1b9 && bp->total < size * 8 && cont) {
            _PES_packet(bp, &pk->pes);
            if (bp->total <= size * 8) {
                for (i = 0; i < sys->i48; i++) {
                    if (e[i].id == (pk->pes.id & e[i].mask)) {
                        cb.type = sceMpegCbStr;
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
                    cb.type = sceMpegCbStr;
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
    } while (0);
    if (bp->total <= size * 8 && _sysbitNext(bp, 32) == 0x1ba)
        goto next_pack;
    return ret;
}
