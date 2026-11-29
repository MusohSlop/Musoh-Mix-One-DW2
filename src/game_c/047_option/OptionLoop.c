#define OC_REGION_ONLY
#include "047_option.h"
typedef struct OptionState {
    char pad[OC_OFS(0x38d70)];
    int ended, ticks, pad78, menu, pad80, selection;
    char pad88[0x3c];
    int dirty;
    char padc8[0x120 + OC_GROW];
    int abort;
} OptionState;
extern OptionState *ocp;
extern int g_bSoftReset;
extern int wait_vsync(void);
extern void OptionInit(int),OptionEnd(void);
extern void OCommandMsgOnOff(int,int,int,int,int);
extern void OptionCsr1Put(int,int),OptionCsr23Put(int,int),OptionAdviceOnOff(int,int,int);
extern int OptionCommandChenger(int),OptionMainInput(int);
extern void OptionAnimeBackElastic(int),OptionAnimeCommandMsg(int),OptionVifTrans(int),InpYNVifTrans(int),KPutsVifTrans(void),kSndWrapFlush(int);
#if DW2_PLATFORM == DW2_PLATFORM_PC
extern void PcOptionFrame(int);   /* port/include/pc_option_rows.h (OptionInit.c) */
#endif
static __inline__ int Abort(void)
{
    if (g_bSoftReset)
        ocp->abort = 1;
    else if (!ocp->abort)
        goto z;
    return 1;
z:
    return 0;
}
int OptionLoop(void)
{
    int frame;
    OptionInit(0);
    while (!ocp->ended) {
        frame=wait_vsync();
        if (Abort()) break;
#if DW2_PLATFORM == DW2_PLATFORM_PC
        PcOptionFrame(frame);
#endif
        OCommandMsgOnOff(frame,ocp->menu,ocp->selection,1,!ocp->dirty);
        OptionCsr1Put(frame,!ocp->dirty);
        OptionCsr23Put(frame,!ocp->dirty);
        OptionAdviceOnOff(frame,!ocp->dirty,65535);
        if (!OptionCommandChenger(frame)) {
            if (OptionMainInput(frame)) continue;
        }
        OptionAnimeBackElastic(frame);
        OptionAnimeCommandMsg(frame);
        ocp->ticks++;
        OptionVifTrans(frame);
        InpYNVifTrans(frame);
        KPutsVifTrans();
        kSndWrapFlush(1);
    }
    wait_vsync();wait_vsync();OptionEnd();
    return 0;
}
