extern void InitFilePosInfo(void),init_fade(void),load_font_file(void),init_briefing_object(void),KPutsInit(void),InpYNInit(void),init_disp_model(void),InitVU(void),InitSound(int,int,int),LoadBankSet(int),FlushCache(int),g_ReadEventMessageData(void),g_ReadEventCommonData(void),AllocListBuff(void),init_can_cheat(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1   /* PC: no data cache to write back */
void init_main(void){InitFilePosInfo();init_fade();load_font_file();init_briefing_object();KPutsInit();InpYNInit();init_disp_model();InitVU();InitSound(0,0,0);LoadBankSet(0);g_ReadEventMessageData();g_ReadEventCommonData();AllocListBuff();init_can_cheat();}
#else
void init_main(void){InitFilePosInfo();init_fade();load_font_file();init_briefing_object();KPutsInit();InpYNInit();init_disp_model();InitVU();InitSound(0,0,0);LoadBankSet(0);FlushCache(0);g_ReadEventMessageData();g_ReadEventCommonData();AllocListBuff();init_can_cheat();}
#endif
