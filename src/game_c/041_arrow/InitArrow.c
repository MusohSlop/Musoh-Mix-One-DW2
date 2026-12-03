#include "041_arrow.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
#endif

typedef unsigned long long u64;

/* VIF/GIF packet templates for the arrow models and their two draw lists. */
typedef struct ArrowModelPacket {
    unsigned int vif[4];        /* 0x000 */
    u64 tag[210];               /* 0x010 */
    u64 tag2[6];                /* 0x6a0 */
} ArrowModelPacket;

typedef struct ArrowListPacket {
    unsigned int head[8];       /* 0x000 */
    unsigned int body[1000];
    unsigned int tail[4];       /* 0xfc0 */
} ArrowListPacket;

extern ArrowModelPacket gArrowModel;
extern ArrowListPacket gArrowLW[2];
extern u64 gWeaponTex0, gLocusTex0;
extern int gArrowNowNum;

void InitArrow(void)
{
    int i;
    Arrow *arrow = gArrowBuf;

    for (i = 0; i < ARROW_MAX; i++, arrow++) {
        arrow->active = 0;
        arrow->pad3e = 0;
        arrow->frame = 0;
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* (PC: the model's and the lists' VIF quadwords not written: port/src/native_stage.c draw_arrow lays out the model
       from its quadword 1 and the list from its quadword 1, and the lists' MSCAL is the job's) */
#else
    gArrowModel.vif[0] = 0x11000000;
    gArrowModel.vif[1] = 0;
    gArrowModel.vif[2] = 0;
    gArrowModel.vif[3] = 0x6c8401a8;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: in the GIF tags' places the runs they began, by name (port/include/dw2_native.h), which DRAW_ARROW copies
       into what it draws (port/src/native_stage.c draw_arrow): the texture's pair, then the arrow's 51 vertices of
       PRIM 0x23b (a triangle strip, Gouraud, textured, fogged, the second set-up); the locus's pair (the list's) and
       its 12 vertices of PRIM 0x27b (the same, blended), the last run of the arrow's draw */
    gArrowModel.tag[0] = DW2_RUN_LO(1, DW2_RUN_PAIRS);
    gArrowModel.tag[1] = DW2_RUN_HI(0, 0);
    gArrowModel.tag[2] = gWeaponTex0;
    gArrowModel.tag[3] = 7;
    gArrowModel.tag[4] = DW2_RUN_LO(51, DW2_RUN_VERTICES_PRIM);
    gArrowModel.tag[5] = DW2_RUN_HI(0x23b, 0);
    gArrowModel.tag2[0] = DW2_RUN_LO(1, DW2_RUN_PAIRS);
    gArrowModel.tag2[1] = DW2_RUN_HI(0, 0);
    gArrowModel.tag2[2] = gLocusTex0;
    gArrowModel.tag2[3] = 7;
    gArrowModel.tag2[4] = DW2_RUN_LO(12, DW2_RUN_VERTICES_PRIM);
    gArrowModel.tag2[5] = DW2_RUN_HI(0x27b, 1);
#else
    gArrowModel.tag[0] = 0x1000000000000001ULL;
    gArrowModel.tag[1] = 0xe;
    gArrowModel.tag[2] = gWeaponTex0;
    gArrowModel.tag[3] = 7;
    gArrowModel.tag[4] = 0x311dc00000000033ULL;
    gArrowModel.tag[5] = 0x412;
    gArrowModel.tag2[0] = 0x1000000000000001ULL;
    gArrowModel.tag2[1] = 0xe;
    gArrowModel.tag2[2] = gLocusTex0;
    gArrowModel.tag2[3] = 7;
    gArrowModel.tag2[4] = 0x313dc0000000800cULL;
    gArrowModel.tag2[5] = 0x412;
#endif
    for (i = 0; i < 2; i++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        gArrowLW[i].head[4] = ARROW_MAX;
        gArrowLW[i].head[5] = 0;
        gArrowLW[i].head[6] = 0;
        gArrowLW[i].head[7] = 0;
#else
        gArrowLW[i].head[0] = 0x11000000;
        gArrowLW[i].head[1] = 0;
        gArrowLW[i].head[2] = 0;
        gArrowLW[i].head[3] = 0x6cfb000d;
        gArrowLW[i].head[4] = ARROW_MAX;
        gArrowLW[i].head[5] = 0;
        gArrowLW[i].head[6] = 0;
        gArrowLW[i].head[7] = 0;
        gArrowLW[i].tail[0] = 0x14000004;
        gArrowLW[i].tail[1] = 0;
        gArrowLW[i].tail[2] = 0;
        gArrowLW[i].tail[3] = 0;
#endif
    }
    gArrowNowNum = 0;
}
