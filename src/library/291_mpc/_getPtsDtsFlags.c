#include "291_mpc.h"

void _getPtsDtsFlags(_RefImage *ref, long *pts, long *dts, u_long *flags)
{
    _sceMpegSys *sys = _theSceMpeg->sys;

    if (sys->isPtsGap && ref->pts < 0 && sys->i80 >= 0) {
        int cnt = sys->l88;
        int odd = cnt & 1;
        int adj = odd * (sys->ptsGap & 1) * (sys->i90 & 1);

        *pts = sys->i80 + ((int)((sys->ptsGap * cnt) >> 1) + adj);
        if (odd * (sys->ptsGap & 1))
            sys->i90++;
    } else {
        *pts = ref->pts;
    }
    if (sys->isPtm == 2 && sys->ptm >= 0) {
        *pts = sys->ptm;
        sys->isPtm = 0;
        sys->ptm = -1;
    }
    *dts = ref->dts;
    *flags = ((u_long)ref->flag[2] << 8) | ((u_long)ref->flag[3] << 7) | ((u_long)ref->flag[4] << 6) | ((u_long)ref->flag[5] << 5) | ((u_long)ref->flag[1] << 3) | (u_long)ref->flag[0];
}
