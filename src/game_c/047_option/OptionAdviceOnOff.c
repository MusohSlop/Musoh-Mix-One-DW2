#include "047_option.h"

#define OC_PAGE       0x38d7c
#define OC_TIP        0x38d84
#define OC_PREV_PAGE  0x38da8
#define OC_PREV_TIP   0x38dac

extern char *advice_msg[9][8];
extern int KPutsLoopChk(void);
extern void KPutsLoopClear(void);
extern void KPutsLoop(char *);
extern void OptionAdviceStandard(void);

void OptionAdviceOnOff(int frame, int enabled, u32 tip)
{
    if (enabled) {
        if (tip == 0xffff) {
            if (KPutsLoopChk() && OC(int, OC_PAGE) == OC(int, OC_PREV_PAGE) && OC(int, OC_TIP) == OC(int, OC_PREV_TIP))
                return;
            OptionAdviceStandard();
            KPutsLoop(advice_msg[OC(int, OC_PAGE)][OC(int, OC_TIP)]);
            OC(int, OC_PREV_PAGE) = OC(int, OC_PAGE);
            OC(int, OC_PREV_TIP) = OC(int, OC_TIP);
        } else {
            if (KPutsLoopChk() && OC(int, OC_PREV_PAGE) == 8 && OC(u32, OC_PREV_TIP) == tip)
                return;
            OptionAdviceStandard();
            KPutsLoop(advice_msg[8][tip]);
            OC(u32, OC_PREV_TIP) = tip;
            OC(int, OC_PREV_PAGE) = 8;
        }
    } else if (KPutsLoopChk()) {
        KPutsLoopClear();
        OC(int, OC_PREV_PAGE) = 8;
        OC(int, OC_PREV_TIP) = 8;
    }
}
