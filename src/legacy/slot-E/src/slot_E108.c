#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
extern unsigned char Stage_initialize_code[],Stage_Giftag_trans[],Stage_initialize_matrix[];
extern unsigned char Stage_base_code[],Stage_base_code1[],Stage_base_code2[],Stage_base_code3[],Stage_base_code4[];
extern void *sceDmaGetChan(int);
extern void sceGsSyncPath(int,int);
extern void sceDmaSend(void *,void *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the stage's programs are C (port/src/native_stage.c): nothing to upload */
void stage_mpg_send(void) { }
#else
void stage_mpg_send(void) {
    void *channel=sceDmaGetChan(1);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_sync(0);sceDmaSend(channel,Stage_initialize_code);
#else
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_initialize_code);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_sync(0);sceDmaSend(channel,Stage_Giftag_trans);
#else
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_Giftag_trans);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_sync(0);sceDmaSend(channel,Stage_initialize_matrix);
#else
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_initialize_matrix);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_sync(0);sceDmaSend(channel,Stage_base_code1);
#else
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_base_code1);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_sync(0);sceDmaSend(channel,Stage_base_code2);
#else
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_base_code2);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_sync(0);sceDmaSend(channel,Stage_base_code3);
#else
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_base_code3);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_sync(0);sceDmaSend(channel,Stage_base_code4);
#else
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_base_code4);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_sync(0);sceDmaSend(channel,Stage_base_code);
#else
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_base_code);
#endif
}
#endif
