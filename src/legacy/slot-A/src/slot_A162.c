#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
typedef unsigned long long u64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the box as draw_general_object_one and init_object_shadows have it in 64-bit too (0x380 bytes, the Shadow at 16:
   the model pointer and 8 bytes before it); its model's position (GobjBody pos) at 0x30 in 64-bit. The 64-bit program
   read the Shadow 4 bytes late in boxes 0x388 apart: the stage's box and pot shadows were drawn as one point */
typedef struct {void*data;char pad[16-sizeof(void*)];float pos[4];char tail[864];} Box;
#define DW2_BOX_POS (__SIZEOF_POINTER__ == 8 ? 0x30 : 32)
#else
typedef struct {void*data;char pad[12];float pos[4];char tail[864];} Box;
#endif
extern Box Object_shadow[32];
extern int Boxpot_cnt;
extern void sceVif1PkCnt(void*,int),sceVif1PkAlign(void*,int,int),sceVif1PkAddCode(void*,int),sceVif1PkOpenDirectCode(void*,int),sceVif1PkAddDirectDataN(void*,void*,int),sceVif1PkCloseDirectCode(void*),DispShadow(void*,float*,float,float);
extern void*sceVif1PkTerminate(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void disp_boxpot_shadow(void*p){u64 tag[2] __attribute__((aligned(16)));int i;Box*b;(void)tag;d2_open_inline();d2_tag(0,0);d2_ad(67,68);d2_ad(72,0x51ff9);d2_tag_end();d2_close(p);for(i=0,b=Object_shadow;i<Boxpot_cnt;i++,b++)DispShadow((char*)b->data+DW2_BOX_POS,b->pos,0.0f,0.0f);}
#else
void disp_boxpot_shadow(void*p){u64 tag[2] __attribute__((aligned(16)));int i;Box*b;sceVif1PkCnt(p,0);sceVif1PkAlign(p,2,0);sceVif1PkAddCode(p,0x11000000);sceVif1PkAlign(p,2,3);sceVif1PkOpenDirectCode(p,0);tag[0]=0x1000000000008002ULL;tag[1]=14;sceVif1PkAddDirectDataN(p,tag,1);tag[0]=68;tag[1]=67;sceVif1PkAddDirectDataN(p,tag,1);tag[0]=0x51ff9;tag[1]=72;sceVif1PkAddDirectDataN(p,tag,1);sceVif1PkCloseDirectCode(p);sceVif1PkTerminate(p);for(i=0,b=Object_shadow;i<Boxpot_cnt;i++,b++)DispShadow((char*)b->data+32,b->pos,0.0f,0.0f);}
#endif
