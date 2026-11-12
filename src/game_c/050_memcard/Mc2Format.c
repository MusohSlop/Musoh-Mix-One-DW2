#include "050_memcard.h"

int Mc2Format(int step)
{
    int result=0;
    int i;
    switch (step) {
    case 0:
        Mc2Data.pending=0;
        Mc2Data.command=0;
        Mc2Data.result=-10;
        i=0;
        do {
            i++;
            result=sceMcFormat(Mc2Data.port,Mc2Data.slot);
            if (!result) break;
        } while (i<2);
        if (result) {
            Mc2Data.state+=2;
            Mc2Data.result=-11;
        } else Mc2Data.state++;
        break;
    case 1:
        if (SyncMemoryCard()==1) {
            if (Mc2GetMcResult()<0 && Mc2Data.retries<2) {
                Mc2Data.retries++;
                Mc2Data.state--;
            } else {
                Mc2Data.retries=0;
                Mc2Data.state++;
                if (Mc2GetMcResult()==0) Mc2Data.formatted=1;
                else Mc2Data.formatted=0;
            }
        }
        break;
    case 2: break;
    }
    return result;
}
