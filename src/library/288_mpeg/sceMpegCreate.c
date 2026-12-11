#include "288_mpeg.h"

int sceMpegCreate(sceMpeg *mp, u_char *work_area, int work_area_size)
{
    _sceMpegSys *sys = (_sceMpegSys *)(((u_int)work_area + 3) / 4 * 4);

    work_area_size -= (u_char *)sys - work_area;
    if (work_area_size < sizeof(_sceMpegSys)) {
        _Error("The size of work area is too small");
        return 0;
    }
    mp->sys = sys;
    _alalcInit(&sys->alalc, (u_char *)(sys + 1), work_area_size - sizeof(_sceMpegSys));
    mp->width = 0;
    mp->height = 0;
    mp->frameCount = 0;
    mp->pts = -1;
    mp->dts = -1;
    mp->flags = 0;
    mp->pts2nd = -1;
    mp->dts2nd = -1;
    mp->flags2nd = 0;
    sys->centerOff[0] = 0;
    sys->centerOff[1] = 0;
    sys->ibc = 0;
    sys->ic0 = 0;
    sys->ic4 = 0;
    sys->ic8 = 0;
    sys->dispWidth = 0;
    sys->dispHeight = 0;
    sys->structure = 0;
    sys->imageBuff = 0;
    sys->idc = 0;
    sys->ie0 = 0;
    sys->ie4 = 0;
    sys->brokenLink = 0;
    sys->isPtm = 0;
    sys->ptm = -1;
    sys->cb[0].func = 0;
    sys->cb[1].func = 0;
    sys->cb[2].func = _defStopDMA;
    sys->cb[3].func = _defRestartDMA;
    sys->cb[4].func = 0;
    sys->cb[5].func = 0;
    sys->cb[6].func = 0;
    sys->wbuf = _alalcAlloc(&sys->alalc, 1536, 8);
    sys->i48 = 0;
    sys->refBuf[0] = 0;
    sys->refBuf[1] = 0;
    sys->refBuf[2] = 0;
    sys->isPtsGap = 0;
    sys->ptsGap = 0;
    sys->l88 = 0;
    sys->i90 = 0;
    sys->iac = 0;
    sys->ib0 = 1;
    sys->i80 = -1;
    sys->decodeModeI = -1;
    sys->decodeModeP = -1;
    sys->decodeModeB = -1;
    _theSceMpeg = mp;
    _clearOnce();
    sceMpegReset(mp);
    sceMpegClearRefBuff(mp);
    _forwFrame = &_refFrame0;
    _backFrame = &_refFrame1;
    _zFrame = &_refFrame2;
    _forwTop = &_refTop0;
    _backTop = &_refTop1;
    _zTop = &_refTop2;
    _forwBot = &_refBot0;
    _backBot = &_refBot1;
    _zBot = &_refBot2;
    _alalcSetDynamic(&sys->alalc);
}
