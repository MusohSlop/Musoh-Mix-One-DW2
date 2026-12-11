#include "287_pack.h"

static __inline__ u_long _pesTimeStamp(u_int hi, u_int mid, u_int lo)
{
    u_long ts = (u_int)((hi << 30) | (mid << 15) | lo);

    return ((u_long)((hi >> 2) & 1) << 32) | ts;
}

int _PES_packet(_sysbit *bp, _PESPacket *pes)
{
    static u_char ES_DSM_trick_mode_add_copy_CRC[16] = {
        0, 16, 8, 24, 8, 24, 16, 32, 24, 40, 32, 48, 32, 48, 40, 56
    };
    u_int ptsdts, escr, flags4, ext;
    int pos, hdrLen, size, n;

    pes->hdrPos = bp->total;
    _sysbitGet(bp, 24);
    pes->id = (u_long)_sysbitGet(bp, 8) << 32;
    pes->len = _sysbitGet(bp, 16);
    pes->dts = -1;
    pes->pts = -1;
    if (pes->id != 0xbc00000000 && pes->id != 0xbe00000000 && pes->id != 0xbf00000000
        && pes->id != 0xf000000000 && pes->id != 0xf100000000 && pes->id != 0xff00000000
        && pes->id != 0xf200000000 && pes->id != 0xf800000000) {
        _sysbitGet(bp, 2);
        pes->i0c = _sysbitGet(bp, 2);
        _sysbitGet(bp, 4);
        ptsdts = _sysbitGet(bp, 2);
        escr = _sysbitGet(bp, 1);
        flags4 = _sysbitGet(bp, 4);
        ext = _sysbitGet(bp, 1);
        hdrLen = _sysbitGet(bp, 8);
        pos = bp->total;
        if (ptsdts & 2) {
            u_int hi, mid, lo;

            _sysbitGet(bp, 4);
            hi = _sysbitGet(bp, 3);
            _sysbitMarker(bp);
            mid = _sysbitGet(bp, 15);
            _sysbitMarker(bp);
            lo = _sysbitGet(bp, 15);
            _sysbitMarker(bp);
            pes->pts = _pesTimeStamp(hi, mid, lo);
        }
        if (ptsdts == 3) {
            u_int hi, mid, lo;

            _sysbitGet(bp, 4);
            hi = _sysbitGet(bp, 3);
            _sysbitMarker(bp);
            mid = _sysbitGet(bp, 15);
            _sysbitMarker(bp);
            lo = _sysbitGet(bp, 15);
            _sysbitMarker(bp);
            pes->dts = _pesTimeStamp(hi, mid, lo);
        }
        if (escr == 1)
            _sysbitGet(bp, 48);
        if (flags4)
            _sysbitGet(bp, ES_DSM_trick_mode_add_copy_CRC[flags4]);
        if (ext == 1) {
            u_int priv, packHdr, seqCnt, pstd, ext2;

            priv = _sysbitGet(bp, 1);
            packHdr = _sysbitGet(bp, 1);
            seqCnt = _sysbitGet(bp, 1);
            pstd = _sysbitGet(bp, 1);
            _sysbitGet(bp, 3);
            ext2 = _sysbitGet(bp, 1);
            if (priv == 1) {
                _sysbitGet(bp, 48);
                _sysbitGet(bp, 48);
                _sysbitGet(bp, 32);
            }
            if (packHdr == 1) {
                _Error("pack_header_field_flag needs to be '0' in PS\n");
                return 0;
            }
            if (seqCnt == 1)
                _sysbitGet(bp, 16);
            if (pstd == 1)
                _sysbitGet(bp, 16);
            if (ext2 == 1) {
                u_int i, len;

                _sysbitMarker(bp);
                len = _sysbitGet(bp, 7);
                for (i = 0; i < len; i++)
                    _sysbitGet(bp, 8);
            }
        }
        {
            int skip = hdrLen - (int)((bp->total - pos) >> 3);

            if (skip)
                _sysbitJump(bp, skip);
        }
        n = pes->len - hdrLen;
        size = n - 3;
        pes->dataLen = size;
        pes->dataPos = bp->total;
        if (pes->id == 0xbd00000000) {
            pes->id |= (u_int)_sysbitGet(bp, 32);
            size = n - 7;
        }
        if (size)
            _sysbitJump(bp, size);
    } else if (pes->id == 0xbc00000000 || pes->id == 0xbf00000000 || pes->id == 0xf000000000
               || pes->id == 0xf100000000 || pes->id == 0xff00000000 || pes->id == 0xf200000000
               || pes->id == 0xf800000000) {
        n = pes->len;
        if (pes->id == 0xbf00000000) {
            pes->id |= (u_int)_sysbitGet(bp, 32);
            n -= 4;
        }
        if (n)
            _sysbitJump(bp, n);
    } else if (pes->id == 0xbe00000000) {
        if (pes->len)
            _sysbitJump(bp, pes->len);
    }
    return 1;
}
