extern unsigned char Stage_initialize_code[],Stage_Giftag_trans[],Stage_initialize_matrix[];
extern unsigned char Stage_base_code[],Stage_base_code1[],Stage_base_code2[],Stage_base_code3[],Stage_base_code4[];
extern void *sceDmaGetChan(int);
extern void sceGsSyncPath(int,int);
extern void sceDmaSend(void *,void *);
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* where the stage's programs are, for the set-ups done without the vector unit (port/src/native_stage.c) */
        extern void dw2_native_stage_code(const unsigned char *const *);
        static const unsigned char *code[8];
        code[0]=Stage_initialize_code;code[1]=Stage_Giftag_trans;code[2]=Stage_initialize_matrix;code[3]=Stage_base_code;
        code[4]=Stage_base_code1;code[5]=Stage_base_code2;code[6]=Stage_base_code3;code[7]=Stage_base_code4;
        dw2_native_stage_code(code);
    }
#endif
}
