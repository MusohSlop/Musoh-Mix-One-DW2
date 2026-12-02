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
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_initialize_code);
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_Giftag_trans);
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_initialize_matrix);
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_base_code1);
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_base_code2);
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_base_code3);
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_base_code4);
    sceGsSyncPath(0,0);sceDmaSend(channel,Stage_base_code);
}
#endif
