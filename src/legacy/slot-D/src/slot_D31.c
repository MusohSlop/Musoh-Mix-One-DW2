#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the event robot is its list node and the battle unit at 0x10 (0x20 on x86-64; unit_algo_one.c's
   Unit): the pointers before the unit's display model (its 0x84) named */
struct Rob31 {unsigned char pad[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_pad10[0x70];void *dw2_p80[5];unsigned char *model;};
#else
struct Rob31 {unsigned char pad[0x94];unsigned char *model;};
#endif
extern struct Rob31 *EvrobLiveID[50];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void SetMotionFace(void*,int,int,int);   /* as defined */
#define SetMotionFace(m,a,b,c) (SetMotionFace)(m,(unsigned char)(a),(unsigned char)(b),c)   /* the caller passes bytes */
#else
extern void SetMotionFace(void*,unsigned char,unsigned char,int);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the display model's face motions are at 0x2180 on x86-64 (include/008_mdlview.h's layout) */
void set_face_anim(unsigned char id,unsigned char a,unsigned char b){struct Rob31 *p=EvrobLiveID[id];if(p&&p->model)SetMotionFace(p->model+(__SIZEOF_POINTER__ == 8 ? 0x2180 : 0x2140),a,b,10);}
#else
void set_face_anim(unsigned char id,unsigned char a,unsigned char b){struct Rob31 *p=EvrobLiveID[id];if(p&&p->model)SetMotionFace(p->model+0x2140,a,b,10);}
#endif
struct Font31 {int handles[50];int active[50];};
extern void KPutsPlconClear(int),KPutsSeatClear(void),KPutsClear(void),KPutsStandard(void),FlushCache(int),KPutsPlAlphaSet(int,int,int);
void g_clear_font_moji(struct Font31 *font,unsigned index){if(index<50&&font->active[index]>0){KPutsPlconClear(font->handles[index]);font->active[index]=0;}}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1   /* PC: no data cache to write back */
void g_all_clear_font_moji(struct Font31 *font){int i;for(i=0;i<50;i++){if((unsigned)i<50&&font->active[i]>0){KPutsPlconClear(font->handles[i]);font->active[i]=0;}}}
#else
void g_all_clear_font_moji(struct Font31 *font){int i;for(i=0;i<50;i++){if((unsigned)i<50&&font->active[i]>0){KPutsPlconClear(font->handles[i]);font->active[i]=0;}}FlushCache(0);}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1   /* PC: no data cache to write back */
void g_exit_font_moji(struct Font31 *font,int flag){g_all_clear_font_moji(font);if(flag){KPutsSeatClear();KPutsClear();}KPutsStandard();}
#else
void g_exit_font_moji(struct Font31 *font,int flag){g_all_clear_font_moji(font);if(flag){KPutsSeatClear();KPutsClear();}KPutsStandard();FlushCache(0);}
#endif
void g_init_font_moji(struct Font31 *font){int i;KPutsStandard();for(i=49;i>=0;i--)font->active[i]=0;}
void g_set_all_font_moji_alpha(struct Font31 *font,int alpha){int i;int *p=font->handles;for(i=49;i>=0;i--,p++){if(p[50]>0)KPutsPlAlphaSet(*p,1,alpha);}}
extern unsigned char fragRockTableState[],fragPotTableState[],fragBoxTableState[];
void SetTableState(unsigned char type,int index){switch(type){case 0:fragBoxTableState[index]++;break;case 1:fragPotTableState[index]++;break;case 2:fragRockTableState[index]++;break;}}
