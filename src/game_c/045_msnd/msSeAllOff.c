#include "045_msnd.h"

void msSeAllOff(void)
{
    unsigned char ch;
    int i;

    if (g_fSeEnable) {
        kesSndHSynChNoteOff(1, 8, 0, 60);
        kesSndHSynAllSoundOff(1, 8);
        for (ch = 0; ch < 8; ch++) {
            QueueSound((ch << 25) | 0x10400000);
        }
    }
    if (uSndBatchCnt != 0) {
        kesSndProcessBatch(1, uSndBatchCnt, uSndBatchBuf);
        uSndBatchCnt = 0;
    }
    for (i = 0; i < 3; i++) {
        msSeIdTable[i] = 0;
    }
}
