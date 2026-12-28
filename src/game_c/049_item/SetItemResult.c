#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#define OC_REGION_ONLY
#include "047_option.h"   /* OC_MODEL64: the option model's block in 64-bit */
#endif
extern struct {
    int state,pending,field08,command,result;
    unsigned char rest[132];
} Mc2Data;
extern int sceMcSync(int,int *,int *);
extern int Mc2GetMcType(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void OptionPlayStart(int);   /* as defined */
#else
extern void OptionPlayStart(void);
#endif
extern void OptionEnd(void);
extern void OptionInit(int);
extern int StartOpening(int,int);
extern struct { unsigned char prefix[0xec]; int keep_playing; unsigned char rest[0x1eb0]; } gstatus;
extern unsigned char *ocp;
extern void set_coord_matrix(void *);
extern void set_coordinate(void *);
extern void calc_lwm(void *);
extern void InitDrawVU1(void);
extern void draw_model_vu1(void *);
typedef struct { int unknown; int amount; void (*apply)(int,void *); } ItemData;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && DW2_REGION >= DW2_REGION_US
extern ItemData gItemData[25];  /* Entry 24 is the battle save pickup. */
#else
extern ItemData gItemData[24];
#endif
extern void IMES_SetInfo(int,void *);

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void OptionPlayLoop(int frame)   /* PC: the frame its caller passes, which OptionPlayStart reads (the EE left it in $a0) */
#else
void OptionPlayLoop(void)
#endif
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    OptionPlayStart(frame);
#else
    OptionPlayStart();
#endif
    OptionEnd();
    do {
        if (StartOpening(0,7)) break;
    } while (gstatus.keep_playing);
    OptionInit(1);
}
void OModelPut(void)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && defined(OC_MODEL64)
    /* PC, 64-bit: the model's motion and drawing state are in oc_model64, as 047_option/OModelPut.c has them */
    set_coord_matrix((unsigned char *)OC_MOTION64+OC_COORD64);
    set_coordinate(OC_DRAW64);
    calc_lwm(OC_DRAW64);
    InitDrawVU1();
    draw_model_vu1(OC_DRAW64);
#else
    set_coord_matrix(*(unsigned char **)(ocp+0x36ba8)+64);
    set_coordinate(ocp+0x36b90);
    calc_lwm(ocp+0x36b90);
    InitDrawVU1();
    draw_model_vu1(ocp+0x36b90);
#endif
}
void SetItemResult(int item,unsigned char *actor)
{
    ItemData *data = &gItemData[item];
    data->apply(data->amount,actor);
#if DW2_REGION >= DW2_REGION_US
    /* US: item kind 24 (new in the US) shows no item message */
    if (item != 24) IMES_SetInfo(item,actor+0x50);
#else
    IMES_SetInfo(item,actor+0x50);
#endif
}
