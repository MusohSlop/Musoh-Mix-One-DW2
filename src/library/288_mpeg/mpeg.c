#include "288_mpeg.h"

void sceMpegInit(void)
{
    *(volatile u_int *)0x1000b020 = 0;
    *(volatile u_int *)0x1000b000 &= ~0x100;
    *(volatile u_int *)0x1000b420 = 0;
    *(volatile u_int *)0x1000b400 &= ~0x100;
    sceIpuInit();
}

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

int sceMpegDelete(sceMpeg *mp)
{
    return 1;
}

int sceMpegAddBs(sceMpeg *mp, u_long128 *bs, int bs_size)
{
    bs_size = (bs_size + 19) / 16 * 16;
    _bsDatap = bs;
    _bsDataSize = bs_size;
    _sendDataToIPU(bs, bs_size);
}

int sceMpegGetPicture(sceMpeg *mp, u_long128 *imgdata, int mbcount)
{
    _sceMpegSys *sys = mp->sys;
    sys->ib0 = 1;
    sys->imageBuff = (u_long128 *)(((u_int)imgdata & 0x0fffffff) | 0x20000000);
    sys->ie4 = mbcount;
    sys->ie0 = 0;
    sys->idc = 0;
    return _getpic(mp);
}

int sceMpegGetPictureRAW8(sceMpeg *mp, u_long128 *imgdata, int mbcount)
{
    _sceMpegSys *sys = mp->sys;
    sys->ie4 = mbcount;
    sys->imageBuff = (u_long128 *)(((u_int)imgdata & 0x0fffffff) | 0x20000000);
    sys->ib0 = 0;
    sys->ie0 = 0;
    sys->idc = 0;
    return _getpic(mp);
}

int sceMpegGetPictureRAW8xy(sceMpeg *mp, u_long128 *imgdata, int mbw, int mbh)
{
    _sceMpegSys *sys = mp->sys;
    sys->ie0 = mbh << 4;
    sys->imageBuff = (u_long128 *)(((u_int)imgdata & 0x0fffffff) | 0x20000000);
    sys->ie4 = mbw * mbh;
    sys->idc = mbw << 4;
    sys->ib0 = 0;
    return _getpic(mp);
}

void sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb)
{
    _sceMpegSys *sys = mp->sys;
    sys->decodeModeI = ni;
    sys->decodeModeP = np;
    sys->decodeModeB = nb;
}

void sceMpegGetDecodeMode(sceMpeg *mp, int *ni, int *np, int *nb)
{
    _sceMpegSys *sys = mp->sys;
    *ni = sys->decodeModeI;
    *np = sys->decodeModeP;
    *nb = sys->decodeModeB;
}

int sceMpegIsEnd(sceMpeg *mp)
{
    return mp->sys->isEnd;
}

int sceMpegIsRefBuffEmpty(sceMpeg *mp)
{
    return mp->sys->nDecoded == 0;
}

int sceMpegReset(sceMpeg *mp)
{
    _sceMpegSys *sys = mp->sys;
    sys->isEnd = 0;
    sys->nDecoded = 0;
    sys->isStarted = 0;
    mp->frameCount = 0;
    sys->i80 = -1;
    sys->iac = 0;
    _clearEach();
    _totalFrames = 0;
    _initSeqAgain();
}

int sceMpegClearRefBuff(sceMpeg *mp)
{
    if (_forwFrame) _forwFrame->isValid = 0;
    if (_forwTop) _forwTop->isValid = 0;
    if (_forwBot) _forwBot->isValid = 0;
    if (_backFrame) _backFrame->isValid = 0;
    if (_backTop) _backTop->isValid = 0;
    if (_backBot) _backBot->isValid = 0;
    return 1;
}

sceMpegCallback sceMpegAddCallback(sceMpeg *mp, int type, sceMpegCallback func, void *anyData)
{
    _sceMpegSys *sys = mp->sys;
    sceMpegCallback old;
    sys->cb[type].data = anyData;
    old = sys->cb[type].func;
    sys->cb[type].func = func;
    return old;
}

int _dispatchMpegCallback(sceMpeg *mp, sceMpegCbData *cbdata)
{
    _sceMpegSys *sys;
    sceMpegCallback func;
    int ret = 0;

    if (mp && (sys = mp->sys)) {
        func = sys->cb[cbdata->type].func;
        if (func)
            ret = func(mp, cbdata, sys->cb[cbdata->type].data);
    }
    return ret;
}

int _dispatchMpegCbNodata(sceMpeg *mp)
{
    sceMpegCbData cbdata;
    cbdata.type = 1;
    return _dispatchMpegCallback(mp, &cbdata);
}

void sceMpegSetDefaultPtsGap(sceMpeg *mp, long pts)
{
    _sceMpegSys *sys = mp->sys;
    sys->isPtsGap = 1;
    sys->ptsGap = pts;
}

void sceMpegResetDefaultPtsGap(sceMpeg *mp)
{
    _sceMpegSys *sys = mp->sys;
    sys->isPtsGap = 0;
    sys->ptsGap = 0;
}

void sceMpegSetImageBuff(u_long128 *buff)
{
    _theSceMpeg->sys->imageBuff = buff;
}

int sceMpegDispWidth(sceMpeg *mp)
{
    return mp->sys->dispWidth;
}

int sceMpegDispHeight(sceMpeg *mp)
{
    return mp->sys->dispHeight;
}

int sceMpegDispCenterOffX(sceMpeg *mp)
{
    return (int)mp->sys->centerOff;
}

int sceMpegDispCenterOffY(sceMpeg *mp)
{
    return (int)mp->sys->centerOff;
}

int sceSetBrokenLink(sceMpeg *mp, int flag)
{
    _sceMpegSys *sys = mp->sys;
    int old = sys->brokenLink;
    sys->brokenLink = flag;
    return old;
}

void sceSetPtm(sceMpeg *mp, long ptm)
{
    _sceMpegSys *sys = mp->sys;
    sys->ptm = ptm;
    sys->isPtm = 1;
}

void _alalcInit(_alalc *a, u_char *top, int size)
{
    a->top = top;
    a->size = size;
    a->cur = top;
    a->dyn = top;
}

void _alalcSetDynamic(_alalc *a)
{
    a->dyn = a->cur;
}

void _alalcFree(_alalc *a)
{
    a->cur = a->dyn;
}

u_char *_alalcAlloc(_alalc *a, int size, int align)
{
    u_char *p = (u_char *)(((u_int)a->cur + align - 1) / align * align);
    if (p + size <= a->top + a->size) {
        a->cur = p + size;
        return p;
    }
    _Error("work area size is too small");
    return 0;
}

int _alalcRest(_alalc *a)
{
    return a->top + a->size - a->cur;
}

int _getpic(sceMpeg *mp)
{
    _sceMpegSys *sys = mp->sys;
    int ret = 0;
    int hdr = 1;

    sys->isEnd = 0;
    if ((u_int)sys->imageBuff & 0x3f) {
        _Error1("image buffer needs to be aligned to 64byte boundary(0x%08x)", sys->imageBuff);
        return -1;
    }
    _isOutputPicture = 0;
    do {
        if (ret != -1) {
            do {
                hdr = _nextHeader();
            } while (hdr && _picture_structure != sys->structure);
        }
        switch (hdr) {
        case 0:
            _sceMpegFlush(mp);
            sys->isEnd = 1;
            break;
        case 1:
            sys->countI = sys->countP = sys->countB = 0;
            ret = _decodeOrSkip(mp, sys->countI, sys->decodeModeI);
            sys->countI++;
            break;
        case 2:
            ret = _decodeOrSkip(mp, sys->countP, sys->decodeModeP);
            sys->countP++;
            break;
        case 3:
        case 4:
            ret = _decodeOrSkip(mp, sys->countB, sys->decodeModeB);
            sys->countB++;
            break;
        }
    } while (!_isOutputPicture);
    return 1;
}

int _decodeOrSkipFrame(sceMpeg *mp, int count, int mode)
{
    _sceMpegSys *sys = mp->sys;
    int skipped = 0;
    int ret;

    if (mode == -1 || count < mode) {
        if (!sys->isStarted) {
            mp->frameCount = 0;
            sys->isStarted = 1;
        }
        ret = _updateRefImage(0) && _decPicture(_totalFrames, sys->nDecoded);
    } else {
        skipped = 1;
        ret = _updateRefImage(0);
        _dispatchMpegCbNodata(mp);
    }
    _outputFrame(_totalFrames, sys->nDecoded);
    if (_picture_structure != 3 && !skipped)
        _isSecondField = !_isSecondField;
    mp->frameCount = _totalFrames - sys->iac;
    if (!_isSecondField) {
        _totalFrames++;
        sys->nDecoded++;
    }
    return ret;
}

int _decodeOrSkip(sceMpeg *mp, int count, int mode)
{
    if (_picture_structure != 3)
        return _decodeOrSkipField(mp, count, mode);
    else
        return _decodeOrSkipFrame(mp, count, mode);
}

int _decodeOrSkipField(sceMpeg *mp, int count, int mode)
{
    _sceMpegSys *sys = mp->sys;
    int doDecode = 0;
    int ret;

    _isSecondField = 0;
    if (mode == -1 || count < mode)
        doDecode = 1;
    if (!sys->isStarted) {
        mp->frameCount = 0;
        sys->isStarted = 1;
    }
    if (_updateRefImage(0) && doDecode)
        _decPicture(_totalFrames, sys->nDecoded);
    _isSecondField = 1;
    if (!_nextHeader()) {
        _sceMpegFlush(mp);
        sys->isEnd = 1;
        return 0;
    }
    if (_picture_structure != (sys->structure == 1 ? 2 : 1))
        return -1;
    ret = (_updateRefImage(1) != 0);
    ret = (ret && doDecode) ? (_decPicture(_totalFrames, sys->nDecoded) != 0) : 0;
    _outputFrame(_totalFrames, sys->nDecoded);
    _isSecondField = 0;
    mp->frameCount = _totalFrames - sys->iac;
    _totalFrames++;
    sys->nDecoded++;
    if (!doDecode)
        _dispatchMpegCbNodata(mp);
    return ret;
}

int _sceMpegFlush(sceMpeg *mp)
{
    _sceMpegSys *sys = mp->sys;
    int ret = 0;

    if (sys->nDecoded && sys->isStarted) {
        _lastFrame(_totalFrames);
        ret = 1;
        mp->frameCount = _totalFrames - sys->iac;
        sys->nDecoded = 0;
    }
    return ret;
}
