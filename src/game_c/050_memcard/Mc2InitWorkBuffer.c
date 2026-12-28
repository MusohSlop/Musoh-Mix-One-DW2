#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define WORK_BYTES 0x2c800
#else
#define WORK_BYTES 26624
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "050_memcard.h"
#else
extern struct {
    int state;
    int field04,field08,field0c,field10,field14,field18;
    int type,free,field24,field28,field2c;
#if DW2_REGION >= DW2_REGION_US
    int first[6];
    int second[6];
#else
    int first[5];
    int second[5];
#endif
    int free_true;
    void *work;
    int field60;
    int message;
    int rest[12];
} Mc2Data;
extern void *memalign(unsigned int,unsigned int);
extern void MusouMCardKPuts(void);
#endif

void Mc2InitWorkBuffer(void)
{
    if (!Mc2Data.work) Mc2Data.work = memalign(64,WORK_BYTES);
}
