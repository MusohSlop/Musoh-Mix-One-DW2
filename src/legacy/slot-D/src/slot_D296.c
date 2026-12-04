#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
typedef unsigned int U;
struct Disp292{char pad[16];U frame;char tail[20];};
struct DBuff292{struct Disp292 disp[2];char tail[480];};
struct Load292{char bytes[96];} __attribute__((aligned(16)));
extern int _16_GLOBAL_$N$g_pad$g_nScreenHeight;
extern char *_16_GLOBAL_$N$g_pad$g_pDisplayList[2];
extern struct DBuff292 g_gsDBuff;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*memset(void*,int,__SIZE_TYPE__);
#else
extern void*memset(void*,int,unsigned int);
#endif
extern void sceGsSetDefLoadImage(struct Load292*,short,short,short,short,short,short,short);
extern int FlushCache(int),sceGsExecLoadImage(struct Load292*,void*),sceGsSyncPath(int,int);
static inline short Page296(U frame){return (frame&511)<<5;}
void ClearScreen__16_GLOBAL_$N$g_padUc(unsigned char color){
 struct Load292 load;int i;short bp;
 char*p=_16_GLOBAL_$N$g_pad$g_pDisplayList[0];
 memset(p,color,_16_GLOBAL_$N$g_pad$g_nScreenHeight*640*4);
 for(i=0;i<2;i++){
  short bp=Page296(g_gsDBuff.disp[i].frame);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  r_image_load_init(&load,bp,10,0,0,0,640,200);r_image_load(&load,p);r_sync(0);
#else
  sceGsSetDefLoadImage(&load,bp,10,0,0,0,640,200);FlushCache(0);sceGsExecLoadImage(&load,p);sceGsSyncPath(0,0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  r_image_load_init(&load,bp,10,0,0,200,640,_16_GLOBAL_$N$g_pad$g_nScreenHeight-200);r_image_load(&load,p+640*200*4);r_sync(0);
#else
  sceGsSetDefLoadImage(&load,bp,10,0,0,200,640,_16_GLOBAL_$N$g_pad$g_nScreenHeight-200);FlushCache(0);sceGsExecLoadImage(&load,p+640*200*4);sceGsSyncPath(0,0);
#endif
 }
 bp=_16_GLOBAL_$N$g_pad$g_nScreenHeight*30;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 r_image_load_init(&load,bp,10,0,0,0,640,200);r_image_load(&load,p);r_sync(0);
#else
 sceGsSetDefLoadImage(&load,bp,10,0,0,0,640,200);FlushCache(0);sceGsExecLoadImage(&load,p);sceGsSyncPath(0,0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 r_image_load_init(&load,bp,10,0,0,200,640,_16_GLOBAL_$N$g_pad$g_nScreenHeight-200);r_image_load(&load,p+640*200*4);r_sync(0);
#else
 sceGsSetDefLoadImage(&load,bp,10,0,0,200,640,_16_GLOBAL_$N$g_pad$g_nScreenHeight-200);FlushCache(0);sceGsExecLoadImage(&load,p+640*200*4);sceGsSyncPath(0,0);
#endif
}
