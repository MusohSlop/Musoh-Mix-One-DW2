#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_display_layout.h"
typedef struct Display {
    unsigned long long active;
    void *owner, *coord, *packet[2], *motion, *model;
    unsigned char pad20[4];
    unsigned short flags;
    unsigned char flag, pad1[3];
    signed char id1, id2;
    unsigned short state1, state2;
    unsigned char pad2[0x3b0 - 0x30] DW2_DISPLAY_ALIGN;

    /* InitDispBuffer passes the two trail addresses directly to InitLocusData. */
    unsigned char dw2_a3b0[0xeb0] DW2_DISPLAY_ALIGN;
    void *range1, *weapon1;
    unsigned char pad3[8];
    unsigned char dw2_a1270[0xeb0] DW2_DISPLAY_ALIGN;
    void *range2, *weapon2;
    unsigned char pad4[8];

    float alpha DW2_DISPLAY_ALIGN;
    unsigned int unknown;
    unsigned char pad2138[8];
    Dw2DisplayFaces faces;
    unsigned char pad21c4[12];
    float scale;
    unsigned int pad6, kind, state;
} Display;
DW2_DISPLAY_STRIDE(Display, Display);
DW2_DISPLAY_CHECK(DisplayPad2, DW2_DISPLAY_AT(Display, pad2, 0x30, 0x50));
DW2_DISPLAY_CHECK(FirstLocus, DW2_DISPLAY_AT(Display, dw2_a3b0, 0x3b0, 0x3d0));
DW2_DISPLAY_CHECK(DisplayWeapon1, DW2_DISPLAY_AT(Display, weapon1, 0x1264, 0x1288));
DW2_DISPLAY_CHECK(SecondLocus, DW2_DISPLAY_AT(Display, dw2_a1270, 0x1270, 0x12a0));
DW2_DISPLAY_CHECK(DisplayWeapon2, DW2_DISPLAY_AT(Display, weapon2, 0x2124, 0x2158));
DW2_DISPLAY_CHECK(DisplayAlpha, DW2_DISPLAY_AT(Display, alpha, 0x2130, 0x2170));
DW2_DISPLAY_CHECK(DisplayScale, DW2_DISPLAY_AT(Display, scale, 0x21d0, 0x2234));
DW2_DISPLAY_CHECK(DisplayState, DW2_DISPLAY_AT(Display, state, 0x21dc, 0x2240));
#else
typedef struct Display{unsigned long long active;unsigned char pad0[0x1c];unsigned short flags;unsigned char flag,pad1[3];signed char id1,id2;unsigned short state1,state2;unsigned char pad2[0x1234];unsigned int weapon1;unsigned char pad3[0xebc];unsigned int weapon2;unsigned char pad4[8];float alpha;unsigned int unknown;unsigned char pad5[0x98];float scale;unsigned int pad6,kind,state;}Display;
#endif
extern Display*gDData;
extern unsigned char gModelHorse[];
extern void*pMemAlign(int,unsigned int);
extern void init_draw_model(Display*,void*),InitShadow(void*,float),InitLocusData(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the shadow (0x40) and the two weapon loci (0x3b0, 0x1270) by the view's members, at their x86-64
   offsets. EVERY UNIT DRAWN: DISP_UNITS slots of each kind, their memory as dw2_disp_open chose (disp_slots.h). */
#include "disp_slots.h"
void InitDispBuffer(void*model){Display*p;int i;dw2_disp_open();gDData=pMemAlign(16,DISP_SLOTS*sizeof(Display));p=gDData;for(i=0;i<DISP_UNITS;i++,p++){p->active=0;p->flag=0;p->weapon1=0;p->weapon2=0;p->kind=0;init_draw_model(p,model);InitShadow((unsigned char*)p->pad2+0x10,60.0f);InitLocusData((unsigned char*)p->dw2_a3b0);InitLocusData((unsigned char*)p->dw2_a1270);p->flags=0;p->state1=0;p->state2=0;p->id1=-1;p->id2=-1;p->alpha=128.0f;p->unknown=0;p->scale=1.0f;p->state=0;}p=gDData+DISP_UNITS;for(i=0;i<DISP_UNITS;i++,p++){p->active=0;p->flag=0;p->weapon1=0;p->weapon2=0;p->kind=1;init_draw_model(p,gModelHorse);InitShadow((unsigned char*)p->pad2+0x10,50.0f);p->flags=0;p->state1=0;p->scale=1.0f;p->state=0;}dw2_disp_made();}
#else
void InitDispBuffer(void*model){Display*p;int i;gDData=pMemAlign(16,56*sizeof(Display));p=gDData;for(i=0;i<28;i++,p++){p->active=0;p->flag=0;p->weapon1=0;p->weapon2=0;p->kind=0;init_draw_model(p,model);InitShadow((unsigned char*)p+0x40,60.0f);InitLocusData((unsigned char*)p+0x3b0);InitLocusData((unsigned char*)p+0x1270);p->flags=0;p->state1=0;p->state2=0;p->id1=-1;p->id2=-1;p->alpha=128.0f;p->unknown=0;p->scale=1.0f;p->state=0;}p=gDData+28;for(i=0;i<28;i++,p++){p->active=0;p->flag=0;p->weapon1=0;p->weapon2=0;p->kind=1;init_draw_model(p,gModelHorse);InitShadow((unsigned char*)p+0x40,50.0f);p->flags=0;p->state1=0;p->scale=1.0f;p->state=0;}}
#endif
