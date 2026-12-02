typedef unsigned int u128 __attribute__((mode(TI)));
extern u128 GT3_TAG,GT_ST_TAG,GT_TAG,GR_TAG,TL_TAG,SPTEX_TAG;
extern void sceGifPkCnt(void *,int,int,int),sceGifPkAddGsDataN(void *,void *,unsigned int),sceGifPkTerminate(void *),sceGifPkOpenGifTag(void *,u128),sceGifPkCloseGifTag(void *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void open_GifPk_Cnt_gourtex3(void *p,void *data,unsigned int n){(void)p;(void)data;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Cnt_gourtex_st(void *p,void *data,unsigned int n){(void)p;(void)data;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Cnt_gourtex(void *p,void *data,unsigned int n){(void)p;(void)data;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Cnt_gour(void *p,void *data,unsigned int n){(void)p;(void)data;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Cnt_tile(void *p,void *data,unsigned int n){(void)p;(void)data;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Cnt_spritex(void *p,void *data,unsigned int n){(void)p;(void)data;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
#else
void open_GifPk_Cnt_gourtex3(void *p,void *data,unsigned int n){sceGifPkCnt(p,0,0,0);sceGifPkOpenGifTag(p,GT3_TAG);sceGifPkAddGsDataN(p,data,n*14);sceGifPkCloseGifTag(p);sceGifPkTerminate(p);}
void open_GifPk_Cnt_gourtex_st(void *p,void *data,unsigned int n){sceGifPkCnt(p,0,0,0);sceGifPkOpenGifTag(p,GT_ST_TAG);sceGifPkAddGsDataN(p,data,n*14);sceGifPkCloseGifTag(p);sceGifPkTerminate(p);}
void open_GifPk_Cnt_gourtex(void *p,void *data,unsigned int n){sceGifPkCnt(p,0,0,0);sceGifPkOpenGifTag(p,GT_TAG);sceGifPkAddGsDataN(p,data,n*14);sceGifPkCloseGifTag(p);sceGifPkTerminate(p);}
void open_GifPk_Cnt_gour(void *p,void *data,unsigned int n){sceGifPkCnt(p,0,0,0);sceGifPkOpenGifTag(p,GR_TAG);sceGifPkAddGsDataN(p,data,n*10);sceGifPkCloseGifTag(p);sceGifPkTerminate(p);}
void open_GifPk_Cnt_tile(void *p,void *data,unsigned int n){sceGifPkCnt(p,0,0,0);sceGifPkOpenGifTag(p,TL_TAG);sceGifPkAddGsDataN(p,data,n*4);sceGifPkCloseGifTag(p);sceGifPkTerminate(p);}
void open_GifPk_Cnt_spritex(void *p,void *data,unsigned int n){sceGifPkCnt(p,0,0,0);sceGifPkOpenGifTag(p,SPTEX_TAG);sceGifPkAddGsDataN(p,data,n*8);sceGifPkCloseGifTag(p);sceGifPkTerminate(p);}
#endif
