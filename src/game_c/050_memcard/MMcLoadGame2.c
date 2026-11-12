#include "050_memcard.h"

static __inline__ int CheckSum16(int mode, unsigned short *begin, unsigned short *end,
                                 unsigned short *sum_out, unsigned short *complement_out)
{
    unsigned short sum = 0;
    unsigned short complement;
    if (begin < end) {
        do {
            sum += *begin++;
        } while (begin < end);
        complement = ~sum;
        switch (mode) {
        case 0:
            if (*sum_out == sum && *complement_out == complement) return 1;
            break;
        case 1:
            *sum_out = sum;
            *complement_out = complement;
            return 1;
        }
    }
    return 0;
}

typedef struct {
    unsigned short data[0xfcc];
    unsigned short sum, complement;
    int tail;
} MUSOU_SAVE_SUM;

static __inline__ int Valid(void)
{
    MUSOU_SAVE_SUM *p = (MUSOU_SAVE_SUM *)musou_loadp;
    return CheckSum16(0, p->data, &p->sum, &p->sum, &p->complement);
}

int MMcLoadGame2(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtGameLoadRead(phase);
    switch (phase) {
    case 0:
    case 1:
        break;
    case 2:
        switch (result) {
        case 0:
            Mc2Data.state++;
            if (PlainResult() >= 0) {
                if (!Valid()) Mc2Data.result = -5;
            }
            return PlainResult();
        case 1:
            MMcOpenSub(2);
            if (PlainResult() >= 0) {
                if (!Valid()) {
                    Mc2Data.result = -5;
                    Mc2Data.message2 = 25;
                    MusouMCardKPuts();
                }
            }
            return PlainResult();
        case 2:
        case 3:
        case 4:
        case 5:
            break;
        }
    }
    return 0;
}
