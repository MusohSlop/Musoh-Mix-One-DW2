#include "050_memcard.h"

int Mc2Open(int step, const char *path, int mode)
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
            result=sceMcOpen(Mc2Data.port,Mc2Data.slot,path,mode);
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
                if (Mc2GetMcResult()>=0) Mc2Data.handle=Mc2GetMcResult();
                else Mc2Data.handle=-1;
            }
        }
        break;
    case 2: break;
    }
    return result;
}
