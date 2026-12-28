/* US-only (SLUS_200.79 0x28cbe8): the second game save written in 4096-byte blocks.  Step 0 seeks to block
   Mc2Data.us_extra[0], waits for the seek and writes the block from Mc2Data.work; step 1 counts the
   block (us_extra[1] += 2 for the progress display), copies the next block of gstatus2 into the
   work buffer and goes back to step 0 until 0x2c800 bytes are written. */
#include "050_memcard.h"

#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_card.h"

int Mc2ExtGameMakeWrite2_2048(int step)
{
    return dw2_card_write_page(step, gstatus2, sizeof gstatus2, MC2_WORK_BYTES);
}
#else
extern char *file2name;
/* 0x25830-byte second save image (US .data, 0x380270). */
typedef struct { unsigned int w[0x25830 / 4]; } GSTATUS2;
extern GSTATUS2 gstatus2;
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

int Mc2ExtGameMakeWrite2_2048(int step)
{
    int result = 0;
    int i;
    int size;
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
        size = (0x2c800 - Mc2Data.us_extra[0] * sizeof(MC_BLOCK2048) < sizeof(MC_BLOCK2048))
            ? 0x2c800 - Mc2Data.us_extra[0] * sizeof(MC_BLOCK2048) : sizeof(MC_BLOCK2048);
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
                Mc2Data.us_extra[0]++;
                Mc2Data.us_extra[1] += 2;
                if (Mc2Data.us_extra[0] * sizeof(MC_BLOCK2048) < 0x2c800) {
                    *(MC_BLOCK2048 *)Mc2Data.work = ((MC_BLOCK2048 *)&gstatus2)[Mc2Data.us_extra[0]];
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
#endif
