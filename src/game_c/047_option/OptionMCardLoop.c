#define OC_REGION_ONLY
#include "047_option.h"
extern unsigned char *ocp;
extern void Mc2InitWorkBuffer(void);
extern void Mc2ArgStartInit(void);
extern void MusouMCardKPutsEria(OC_MC_ERIA_PARAMS);
extern int wait_vsync(void);
extern void OptionMCardCommonPut(int);
extern int MemoryCardProcess(int);
extern void OptionAnimeBackElastic(int);
extern void OptionAnimeCommandMsg(int);
extern void OptionVifTrans(int);
extern void InpYNVifTrans(int);
extern void KPutsVifTrans(void);
extern void kSndWrapFlush(int);
extern void OptionMCardEnd(int,int);
void OptionMCardLoop(int frame,int mode)
{
    int done;
    int card_mode=mode;
    int first;
    Mc2InitWorkBuffer();
    Mc2ArgStartInit();
    MusouMCardKPutsEria(OC_MC_ERIA_ARGS);
    first=0;
    do {
        if (first) frame=wait_vsync();
        else first=1;
        OptionMCardCommonPut(frame);
        done=MemoryCardProcess(card_mode);
        OptionAnimeBackElastic(frame);
        OptionAnimeCommandMsg(frame);
        (*(int *)(ocp+OC_OFS(0x38d74)))++;
        OptionVifTrans(frame);
        InpYNVifTrans(frame);
        KPutsVifTrans();
        kSndWrapFlush(1);
    } while (!done);
    OptionMCardEnd(frame,card_mode);
}
