extern void sceGifPkCnt(void *,int,int,int),sceGifPkAddGsDataN(void *,void *,unsigned int),sceGifPkTerminate(void *);
void open_GifPk_Cnt_gourtex3_tag(void *p,void *data,unsigned int n){sceGifPkCnt(p,0,0,0);sceGifPkAddGsDataN(p,data,n*16);sceGifPkTerminate(p);}
void open_GifPk_Cnt_gourtex_st_tag(void *p,void *data,unsigned int n){sceGifPkCnt(p,0,0,0);sceGifPkAddGsDataN(p,data,n*16);sceGifPkTerminate(p);}
void open_GifPk_Cnt_gourtex_tag(void *p,void *data,unsigned int n){sceGifPkCnt(p,0,0,0);sceGifPkAddGsDataN(p,data,n*16);sceGifPkTerminate(p);}
void open_GifPk_Cnt_gour_tag(void *p,void *data,unsigned int n){sceGifPkCnt(p,0,0,0);sceGifPkAddGsDataN(p,data,n*12);sceGifPkTerminate(p);}
void open_GifPk_Cnt_tile_tag(void *p,void *data,unsigned int n){sceGifPkCnt(p,0,0,0);sceGifPkAddGsDataN(p,data,n*6);sceGifPkTerminate(p);}
void open_GifPk_Cnt_spritex_tag(void *p,void *data,unsigned int n){sceGifPkCnt(p,0,0,0);sceGifPkAddGsDataN(p,data,n*10);sceGifPkTerminate(p);}
