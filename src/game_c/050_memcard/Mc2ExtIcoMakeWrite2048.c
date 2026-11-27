/* US-only (SLUS_200.79 0x28a058): the icon file written in 4096-byte blocks.  Step 0 seeks to block
   Mc2Data.us_extra[0], waits for the seek and writes the block from Mc2Data.work; step 1 counts the
   block (us_extra[1] += 2 for the progress display), reads the next two sectors of the icon into the
   work buffer and goes back to step 0 until 0x1838c bytes are written. */
#include "050_memcard.h"
#include "region.h"
/* EU (SLES_500.57): the icon file written is 4 bytes shorter. */
#if DW2_REGION >= DW2_REGION_EU
#define MC2_ICO_WRITE_SIZE 0x18388
#elif DW2_REGION >= DW2_REGION_US
#define MC2_ICO_WRITE_SIZE 0x1838c
#else
#define MC2_ICO_WRITE_SIZE 0x1838c
#endif

#if DW2_REGION >= DW2_REGION_US
typedef struct { unsigned int w[4096 / 4]; } MC_BLOCK2048;

/* Mc2GetMcResult body with one result per case label, as in CalcMcSize: the case 0/2 arms and the default
   arm compute &Mc2Data differently and jump2 merges them into one unsplit la (see the sidecar). */
static __inline__ int CaseResult(void)
{
    int result;
    switch (Mc2GetMcType()) {
    case 0:
        result = Mc2Data.result;
        break;
    case 1:
        result = -11;
        break;
    case 2:
        result = Mc2Data.result;
        break;
    case 3:
        result = -11;
        break;
    default:
        result = Mc2Data.result;
        break;
    }
    return result;
}

int Mc2ExtIcoMakeWrite2048(int step)
{
    int result = 0;
    int i;
    int size;
    MUSOU_SAVE *save;
    switch (step) {
    case 0:
        Mc2Data.pending = 0;
        Mc2Data.command = 0;
        Mc2Data.result = -10;
        i = 0;
        do {
            i++;
            result = sceMcSeek(Mc2Data.handle, Mc2Data.us_extra[0] * sizeof(MC_BLOCK2048), 0);
            if (!result) break;
        } while (i < 2);
        if (result) {
            Mc2Data.state += 2;
            Mc2Data.result = -11;
            return result;
        }
        sceMcSync(0, &Mc2Data.command, &Mc2Data.result);
        if (CaseResult() < 0) {
            Mc2Data.state += 2;
            return 1;
        }
        Mc2Data.pending = 0;
        Mc2Data.command = 0;
        Mc2Data.result = -10;
        size = (MC2_ICO_WRITE_SIZE - Mc2Data.us_extra[0] * 4096 < 4096)
            ? MC2_ICO_WRITE_SIZE - Mc2Data.us_extra[0] * 4096 : 4096;
        i = 0;
        do {
            i++;
            result = sceMcWrite(Mc2Data.handle, Mc2Data.work, size);
            if (!result) break;
        } while (i < 2);
        if (result) {
            Mc2Data.state += 2;
            Mc2Data.result = -11;
        } else {
            Mc2Data.state++;
        }
        break;
    case 1:
        if (SyncMemoryCard() == 1) {
            if (PlainResult() < 0 && Mc2Data.retries < 2) {
                Mc2Data.retries++;
                Mc2Data.state--;
            } else {
                save = musou_loadp;
                Mc2Data.us_extra[0]++;
                Mc2Data.us_extra[1] += 2;
                if (Mc2Data.us_extra[0] * 4096 < MC2_ICO_WRITE_SIZE) {
                    if (Mc2Data.work) {
                        free(Mc2Data.work);
                        Mc2Data.work = 0;
                    }
                    Mc2Data.work = sec_read(lkpos[save->flags & 3][0] + Mc2Data.us_extra[0] * 2, 2);
                    Mc2Data.retries = 0;
                    Mc2Data.state--;
                } else {
                    Mc2Data.retries = 0;
                    Mc2Data.state++;
                }
            }
        }
        break;
    case 2:
        break;
    }
    return result;
}
#endif
