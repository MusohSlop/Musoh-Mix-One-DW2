#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
typedef unsigned long long u64;
typedef struct {char pad[40];u64 color;char tail[32];} FogPacket;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a sheet-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned at
   0x20 on x86-64 */
typedef struct {char pad[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_pad10[486];unsigned short alpha;char pad2[10];unsigned short mode;} Effect;
#else
typedef struct {char pad[502];unsigned short alpha;char pad2[10];unsigned short mode;} Effect;
#endif
typedef struct {char pad[24];float intensity;char pad2[16];int kind,timer;char tail[12];} Thunder;
typedef struct {char data[32];} VifPacket;
extern FogPacket _arsStgEfctFog[2];
extern Thunder _sThunderInfo[8];
extern VifPacket gVif1Packet[2];
extern char _sThunderAlpha[],SheetAlphaADD2[],TestReg[],EffDimxRegD[],Tex1RegOn[],ClampRegOff[];
extern int fptosi(float);
extern void sceVif1PkCnt(VifPacket*,int),sceVif1PkAlign(VifPacket*,int,int),sceVif1PkOpenDirectCode(VifPacket*,int),sceVif1PkAddDirectDataN(VifPacket*,void*,int),sceVif1PkCloseDirectCode(VifPacket*),sceVif1PkTerminate(VifPacket*);
void _DrawStgEfctFog(Effect *effect,int frame) {
 FogPacket *fog=&_arsStgEfctFog[frame];
 int rain=0,flash=0,i;
 VifPacket *packet;
 fog->color=((u64)effect->alpha<<24)|0x3f80000000808080ULL;
 if(effect->mode==3) {
  Thunder *thunder=_sThunderInfo;
  for(i=0;i<8;i++,thunder++)if(thunder->kind!=255 && thunder->timer<15) {
   flash|=thunder->kind==2;
   rain|=thunder->kind==0||thunder->kind==3;
   break;
  }
  fog->color=flash?0x3f80000080bfbfbfULL:
    rain?((u64)fptosi(thunder->intensity*64.0f)<<24)|0x3f80000000efffffULL:
    ((u64)effect->alpha<<24)|0x3f80000000808080ULL;
 }
 packet=&gVif1Packet[frame];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 d2_open_inline();   /* (the block the frame held: the blend, test, dither, filter and clamp words, then the fog tile) */
 d2s_env_words(flash?_sThunderAlpha:SheetAlphaADD2,4);
 d2s_env_words(TestReg,1);
 d2s_env_words(EffDimxRegD,1);
 d2s_env_words(Tex1RegOn,1);
 d2s_env_words(ClampRegOff,1);
 {const u64 *w=(const u64 *)fog+4;int k;d2_tag(0,0);d2_word(0,w[0]);d2_word(1,w[1]);for(k=0;k<4;k++)d2_word(5,w[2+k]);d2_tag_end();}
 d2_close(packet);
#else
 sceVif1PkCnt(packet,0);sceVif1PkAlign(packet,2,0);sceVif1PkAlign(packet,2,3);sceVif1PkOpenDirectCode(packet,0);
 sceVif1PkAddDirectDataN(packet,flash?_sThunderAlpha+16:SheetAlphaADD2+16,5);
 sceVif1PkAddDirectDataN(packet,TestReg+16,2);
 sceVif1PkAddDirectDataN(packet,EffDimxRegD+16,2);
 sceVif1PkAddDirectDataN(packet,Tex1RegOn+16,2);
 sceVif1PkAddDirectDataN(packet,ClampRegOff+16,2);
 sceVif1PkAddDirectDataN(packet,(char*)fog+16,4);
 sceVif1PkCloseDirectCode(packet);sceVif1PkTerminate(packet);
#endif
}
