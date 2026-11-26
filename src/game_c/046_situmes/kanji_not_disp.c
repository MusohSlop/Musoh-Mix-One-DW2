#include "046_situmes.h"
extern int KPutsR2LChk(int);
extern void KPutsSeatFlagChg(int, int);
extern void KPutsFade(int, int, int);
extern void KPutsSeatFade(int, int, int);

void kanji_not_disp(int flag)
{
    int ret;

    if (situation_data.interval != SITU_NO_WINDOW) {
        ret = KPutsR2LChk(situation_data.interval);
        if (ret == 0 || ret == 3) {
            KPutsSeatFlagChg(situation_data.interval >> 16, flag);
        } else {
            KPutsFade(situation_data.interval & 0xffff, flag, 1);
            KPutsSeatFade(situation_data.interval >> 16, flag, 1);
        }
    }
}
