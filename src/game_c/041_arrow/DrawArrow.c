#include "frame_parity.h"
#include "041_arrow.h"
#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif

/* Europe (PAL, 50 Hz): frame counts are x5/6. */
#if DW2_PAL
#define FR(n) ((n) * 5 / 6)
#else
#define FR(n) (n)
#endif
typedef unsigned long long U64;
typedef struct {float prefix[23];float visibility;} ArrowDrawRecord;
extern unsigned char gArrowLW[],gArrowModel[],gVif1Packet[];
extern int bInViewVolume(float *);
extern void sceVif1PkCnt(void *,int);
extern void sceVif1PkAlign(void *,int,int);
extern void sceVif1PkAddCode(void *,int);
extern void sceVif1PkOpenDirectCode(void *,int);
extern void sceVif1PkAddDirectDataN(void *,void *,int);
extern void sceVif1PkCloseDirectCode(void *);
extern void sceVif1PkTerminate(void *);
extern void sceVif1PkRef(void *,void *,int,int,int,int);
static __inline__ ArrowDrawRecord *arrow_record(int index)
{
    int offset=index<<6;
    int bank=DW2_FRAME_PARITY;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    return (ArrowDrawRecord *)(offset+bank*0xfd0+(__UINTPTR_TYPE__)gArrowLW);
#else
    return (ArrowDrawRecord *)(offset+bank*0xfd0+(unsigned int)gArrowLW);
#endif
}
void DrawArrow(void)
{
    U64 tag[2];
    Arrow *arrow=gArrowBuf;
    void *packet;
    int i;
    for(i=0;i<50;i++,arrow++) {
        if(!arrow->active) {
            arrow_record(i)->visibility=0.0f;
            continue;
        }
        if(arrow->frame>=FR(300)) {
            arrow->active=0;
            arrow->pad3e=0;
            arrow_record(i)->visibility=0.0f;
            continue;
        }
        if(bInViewVolume(arrow->pos)) {
            arrow->pad3e=1;
            arrow_record(i)->visibility=1.0f;
        } else {
            arrow->pad3e=0;
            arrow_record(i)->visibility=0.0f;
        }
    }
    packet=(DW2_FRAME_PARITY<<5)+gVif1Packet;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2_open_inline();                   /* (the block the frame held: CLAMP_2, ALPHA_2, TEST_2) */
    d2_tag(0, 0);
    d2_ad(9, 5);
    d2_ad(0x43, 0x48);
    d2_ad(0x48, 0x51ff9);
    d2_tag_end();
    d2_close(packet);
    {   /* the model and this frame's list handed to the natives in place of their upload and DRAW_ARROW's start
           (port/src/native_stage.c) */
        extern int dw2_native_arrows_job(void *, const void *, const void *);
        dw2_native_arrows_job(packet, gArrowModel, (DW2_FRAME_PARITY*0xfd0)+gArrowLW);
    }
#else
    sceVif1PkCnt(packet,0);
    sceVif1PkAlign(packet,2,0);
    sceVif1PkAddCode(packet,0x11000000);
    sceVif1PkAlign(packet,2,3);
    sceVif1PkOpenDirectCode(packet,0);
    tag[0]=0x1000000000008003ULL;
    tag[1]=14;
    sceVif1PkAddDirectDataN(packet,tag,1);
    tag[0]=5;tag[1]=9;
    sceVif1PkAddDirectDataN(packet,tag,1);
    tag[0]=0x48;tag[1]=0x43;
    sceVif1PkAddDirectDataN(packet,tag,1);
    tag[0]=0x51ff9;tag[1]=0x48;
    sceVif1PkAddDirectDataN(packet,tag,1);
    sceVif1PkCloseDirectCode(packet);
    sceVif1PkTerminate(packet);
    sceVif1PkRef(packet,gArrowModel,0x85,0,0,0);
    sceVif1PkRef(packet,(DW2_FRAME_PARITY*0xfd0)+gArrowLW,0xfd,0,0,0);
#endif
}
