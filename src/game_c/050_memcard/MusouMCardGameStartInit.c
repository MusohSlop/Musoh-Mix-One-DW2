/* Migrated from legacy slot_C297 (docs/wf/migrate.py) for the US guards: one more save file,
   a 0x2c800-byte work buffer, the KWindowMojiSize pitch (20) and the US window x/width (200/420). */
#include "region.h"
/* EU (SLES_500.57): the default message window sits 20 lines lower. */
#if DW2_REGION >= DW2_REGION_EU
#define MC2_WIN_Y_EU 84
#elif DW2_REGION >= DW2_REGION_US
#define MC2_WIN_Y_EU 64
#else
#define MC2_WIN_Y_EU 64
#endif
#if DW2_REGION >= DW2_REGION_US
#define MC_FILES 6
#define WORK_BYTES 0x2c800
#define WIN_X 200
#define WIN_W 420
#else
#define MC_FILES 5
#define WORK_BYTES 0x6800
#define WIN_X 300
#define WIN_W 320
#endif
extern volatile struct {  /* FAKEMATCH: legacy volatile (migrate.py copy, JP shape kept) */
    int state, pending, retries, command, result, port, slot, type, free_count, formatted, handle, field2c;
    int first[MC_FILES], second[MC_FILES], free_true;
    void *work;
    int fields60[6];
#if DW2_REGION >= DW2_REGION_US
    int enabled,x,pitch,y,width,height,margin,bottom,edge;
#else
    int enabled,x,y,width,height,margin,bottom,edge;
#endif
} Mc2Data;
extern void *memalign(unsigned int,unsigned int);
void MusouMCardGameStartInit(void)
{
    int i;
    if (!Mc2Data.work) Mc2Data.work=memalign(64,WORK_BYTES);
    Mc2Data.state=0;
    Mc2Data.field2c=0;
    for (i=0;i<MC_FILES;i++) {
        Mc2Data.first[i]=0;
        Mc2Data.second[i]=0;
    }
    Mc2Data.free_true=0;
    Mc2Data.enabled=0;
    Mc2Data.x=16;
#if DW2_REGION >= DW2_REGION_US
    Mc2Data.pitch=20;
#endif
    Mc2Data.y=WIN_X;
    Mc2Data.width=MC2_WIN_Y_EU;
    Mc2Data.height=WIN_W;
    Mc2Data.margin=64;
    Mc2Data.bottom=196;
    Mc2Data.edge=236;
}

void MCardInitGame(void)
{
    int i;
    if (!Mc2Data.work) Mc2Data.work=memalign(64,WORK_BYTES);
    Mc2Data.state=0;
    Mc2Data.field2c=0;
    for (i=0;i<MC_FILES;i++) {
        Mc2Data.first[i]=0;
        Mc2Data.second[i]=0;
    }
    Mc2Data.free_true=0;
    Mc2Data.enabled=0;
    Mc2Data.x=16;
#if DW2_REGION >= DW2_REGION_US
    Mc2Data.pitch=20;
#endif
    Mc2Data.y=WIN_X;
    Mc2Data.width=MC2_WIN_Y_EU;
    Mc2Data.height=WIN_W;
    Mc2Data.margin=64;
    Mc2Data.bottom=196;
    Mc2Data.edge=236;
}
