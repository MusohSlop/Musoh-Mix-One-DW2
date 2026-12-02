#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
extern void sceGifPkRef(void *,void *,unsigned int,int,int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void open_GifPk_Ref_gourtex3(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Ref_gourtex3_tag(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Ref_gourtex_st(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Ref_gourtex_st_tag(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Ref_gourtex(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Ref_gourtex_tag(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Ref_gour(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Ref_gour_tag(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Ref_flat3(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Ref_flat3_tag(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Ref_square(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Ref_square_tag(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Ref_tile(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Ref_tile_tag(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
void open_GifPk_Ref_spritex(void *p,void *ref,unsigned int n){unsigned int k;const d2_u64 *w=(const d2_u64 *)ref+2;d2_open(ref,(n*64+16)>>4);d2_tag(0,0);for(k=0;k<n;k++,w+=8)d2s_sprite_words_tex(w,6);d2_tag_end();d2_close_gif(p);}   /* (the debug printer's sprites: init_spritex_with_tag mode 0, TEX0_1) */
void open_GifPk_Ref_spritex_tag(void *p,void *ref,unsigned int n){(void)p;(void)ref;(void)n;}   /* (PC: no caller in the game; nothing is drawn) */
#else
void open_GifPk_Ref_gourtex3(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*96+16)>>4,0,0,0);}
void open_GifPk_Ref_gourtex3_tag(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*112)>>4,0,0,0);}
void open_GifPk_Ref_gourtex_st(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*112+16)>>4,0,0,0);}
void open_GifPk_Ref_gourtex_st_tag(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*128)>>4,0,0,0);}
void open_GifPk_Ref_gourtex(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*112+16)>>4,0,0,0);}
void open_GifPk_Ref_gourtex_tag(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*128)>>4,0,0,0);}
void open_GifPk_Ref_gour(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*80+16)>>4,0,0,0);}
void open_GifPk_Ref_gour_tag(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*96)>>4,0,0,0);}
void open_GifPk_Ref_flat3(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*64+16)>>4,0,0,0);}
void open_GifPk_Ref_flat3_tag(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*80)>>4,0,0,0);}
void open_GifPk_Ref_square(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*96+16)>>4,0,0,0);}
void open_GifPk_Ref_square_tag(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*112)>>4,0,0,0);}
void open_GifPk_Ref_tile(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*32+16)>>4,0,0,0);}
void open_GifPk_Ref_tile_tag(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*48)>>4,0,0,0);}
void open_GifPk_Ref_spritex(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*64+16)>>4,0,0,0);}
void open_GifPk_Ref_spritex_tag(void *p,void *ref,unsigned int n){sceGifPkRef(p,ref,(n*80)>>4,0,0,0);}
#endif
