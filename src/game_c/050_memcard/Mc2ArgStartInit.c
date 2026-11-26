#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define ARG_FILES 6
#else
#define ARG_FILES 5
#endif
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

static __inline__ void clear_args(int*first,int*second){int i;for(i=0;i<ARG_FILES;i++){first[i]=0;second[i]=0;}}
void Mc2ArgStartInit(void)
{
    int i;
    Mc2Data.state = 0;
    Mc2Data.field2c = 0;
    clear_args(Mc2Data.first,Mc2Data.second);
    Mc2Data.free_true = 0;
}
