#include "050_memcard.h"

static __inline__ void ResetProcess(void)
{
    int i;
    Mc2Data.state = 0;
    Mc2Data.add_directory = 0;
    for (i = 0; i < 5; i++) {
        Mc2Data.first[i] = 0;
        Mc2Data.second[i] = 0;
    }
    Mc2Data.free_true = 0;
}

int MusouMCardGameStartKakunin(void)
{
    char buffer[256];
    unsigned int i = 0;
    int text, result, active, frame, status;
    KPutsClear();
    KPutsStandard();
    KWindowSize(420, 112);
    KWindowPos(110, 124);
    KWindowFCol(1);
    sprintf(buffer, "\203\201\203\202\203\212\201\133\203\112\201\133\203\150\201\151\202\157\202\162\202\121\201\152\202\314\213\363\202\253\227\145\227\312\202\252\225\163\221\253\202\265\202\304\202\242\202\334\202\267\201\102\012\220\136\201\105\216\117\232\240\226\263\221\157\202\314\203\146\201\133\203\136\202\360\203\132\201\133\203\165\202\267\202\351\202\311\202\315\045\144\202\152\202\141\210\310\217\343\225\113\227\166\202\305\202\267\201\102", 128);
    text = KPuts(buffer);
    InpYnReset();
    InpYN2Wait("\202\261\202\314\202\334\202\334\202\305\212\112\216\156\202\265\202\334\202\267\202\251\201\110",
               Mc2Data.inputx, Mc2Data.inputy, 2);
    KPutsFade(text, 0, 16);
    for (i = 0; i < 18; i++) {
        frame = wait_vsync();
        InpYNVifTrans(frame);
        KPutsVifTrans();
    }
    KPutsCaution(text, 1);
    result = 0;
    active = 1;
    ResetProcess();
    while (active) {
        frame = wait_vsync();
        Mc2GetInfo(Mc2Data.state % 3);
        if (Mc2Data.state == 2) {
            status = McResult();
            if (status < 0) {
                if (status >= -2) {
                    result = 0;
                    InpYNClose();
                    active = 0;
                    continue;
                }
            }
            Mc2Data.state = 0;
            switch (InpYNRet()) {
            case 1:
                result = 1;
                InpYNClose();
                active = 0;
                break;
            case 2:
                result = 0;
                InpYNClose();
                active = 0;
                break;
            }
        }
        InpYNVifTrans(frame);
        KPutsVifTrans();
    }
    KPutsCaution(text, 0);
    KPutsFade(text, 1, 16);
    for (i = 0; i < 18; i++) {
        frame = wait_vsync();
        InpYNVifTrans(frame);
        KPutsVifTrans();
    }
    wait_vsync();
    wait_vsync();
    InpYnReset();
    KPutsClear();
    return result;
}
