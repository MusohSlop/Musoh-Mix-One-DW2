struct Font32 {int handles[50];int active[50];};
extern void g_all_clear_font_moji(struct Font32*),KPutsSeatClear(void),KPutsClear(void),KPutsStandard(void),FlushCache(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1   /* PC: no data cache to write back */
void g_exit_font_moji(struct Font32 *font,int flag){g_all_clear_font_moji(font);if(flag){KPutsSeatClear();KPutsClear();}KPutsStandard();}
#else
void g_exit_font_moji(struct Font32 *font,int flag){g_all_clear_font_moji(font);if(flag){KPutsSeatClear();KPutsClear();}KPutsStandard();FlushCache(0);}
#endif
