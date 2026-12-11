#include "291_mpc.h"

void _doMC(int n)
{
    int i;

    if (_mbcont.e[n].hasMC) {
        for (i = 0; i < _mbcont.e[n].nmc; i++) {
            _mbcont.e[n].mc0[i](&_mbcont.e[n].arg0[i]);
            _mbcont.e[n].mc1[i](&_mbcont.e[n].arg1[i]);
        }
    }
    if (_mbcont.e[n].intra && _mbcont.e[n].isSkipped)
        _Error("intra && skip MB");
    if (_mbcont.e[n].intra)
        _copyRefImage(_mbcont.e[n].dst, _mbcont.e[n].dct);
    else if (_mbcont.e[n].isSkipped)
        _copyRefImage(_mbcont.e[n].dst, _refBlockp);
    else
        _copyAddRefImage(_mbcont.e[n].dst, _refBlockp, _mbcont.e[n].dct);
}
