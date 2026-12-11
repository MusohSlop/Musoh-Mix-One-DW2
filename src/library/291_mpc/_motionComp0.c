#include "291_mpc.h"
#include "ee_macros.h"

#define SPRTO_TADR ((volatile u_int *)0x1000d430)

extern u_long *_sprtag;
extern void _getAllRefs(int x, int y, int macroblock_type);

int _motionComp0(int MBA, int MBAinc, int macroblock_type, int motion_type, int PMV[2][2][2],
                 int motion_vertical_field_select[2][2], int dmvector[2])
{
    int x = MBA % _widthMB;
    int y = MBA / _widthMB;
    int intra = macroblock_type & 1;
    int px = x * 16;
    int py = y * 16;
    _RefImage *ref;
    u_long *tag;
    int i;
    int id;
    int nmc;
    u_int r0;

    if (intra) {
        while ((*SPRTO_CHCR >> 8) & 1)
            ;
        _mbcont.e[_mbcont.cur].hasMC = 0;
    } else {
        if ((u_int)(motion_type - 1) >= 3) {
            _Error1("Invalid modion type -- ignored(%d)", motion_type);
            _isError = 1;
            return 0;
        }
        _getAllRefs(px, py, macroblock_type);
        while ((*SPRTO_CHCR >> 8) & 1)
            ;
        tag = (u_long *)(((u_int)_sprtag & 0x0fffffff) | 0x20000000);
        nmc = _mbcont.e[_mbcont.cur].nmc;
        for (i = 0; i < nmc; i++) {
            r0 = _mbcont.e[_mbcont.cur].ref0[i] & 0x0fffffff;
            id = (i == nmc - 1) ? 0 : 3;
            tag[0] = ((u_long)r0 << 32) | 0x30000030;
            tag[2] = ((u_long)(_mbcont.e[_mbcont.cur].ref1[i] & 0x0fffffff) << 32) | ((u_long)id << 28) | 0x30;
            tag += 4;
        }
        EE_SYNC();
        *SPRTO_SADR = (u_int)_mbcont.e[_mbcont.cur].buf;
        *SPRTO_TADR = (u_int)_sprtag;
        *SPRTO_QWC = 0;
        *SPRTO_CHCR = 0x105;
        _mbcont.e[_mbcont.cur].hasMC = 1;
    }
    if (MBAinc == 1 && (macroblock_type & 2))
        _mbcont.e[_mbcont.cur].skipFwd = MBAinc;
    else
        _mbcont.e[_mbcont.cur].skipFwd = 0;
    _mbcont.e[_mbcont.cur].intra = intra;
    if (_picture_structure == 3) {
        _mbcont.e[_mbcont.cur].dst = _curFrame->buf + (x * _curFrame->mbh + y) * 24;
    } else {
        ref = (_picture_structure == 2) ? _curBot : _curTop;
        _mbcont.e[_mbcont.cur].dst = ref->buf + (x * ref->mbh + y) * 24;
    }
    return 1;
}
