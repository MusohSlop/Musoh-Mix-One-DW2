#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
typedef unsigned long long u64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the weather sheet, a sheet-list object (include/dw2_listobj.h): the list node's pointers named, its data 16-aligned at 0x20 on x86-64 */
typedef struct {char pad[8];void *dw2_p8[2];char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_pad10[0x1f0];unsigned short state,type;char pad1[76];float amount;} Environment;
#else
typedef struct {char pad[512];unsigned short state,type;char pad1[76];float amount;} Environment;
#endif
typedef struct {char header[64];u64 tag[2];char particles[1024][32];} Buffer;
typedef struct {char data[32];} VifPacket;
extern int g_bEventNow,_isEventDynamic;
extern Buffer _arsStgEfctBuff[2];extern VifPacket gVif1Packet[2];
extern char SheetAlphaADD1[],TestReg[],EffDimxReg[],Tex1RegOn[],ClampRegOff[];
extern int _SetDispPosAll(Buffer*,float),_SetDispPosAll2(Buffer*,int);
extern void sceVif1PkCnt(VifPacket*,int),sceVif1PkAlign(VifPacket*,int,int),sceVif1PkOpenDirectCode(VifPacket*,int),sceVif1PkAddDirectDataN(VifPacket*,void*,int),sceVif1PkCloseDirectCode(VifPacket*),sceVif1PkTerminate(VifPacket*),_DrawStgEfctFog(Environment*,int);
static inline int set_rain(Buffer *data,Environment *env) {return _SetDispPosAll2(data,env->type);}
void DrawAllStgEfctObj(Environment *env,int buffer) {
 Buffer *data;VifPacket *packet;int count;
 if(g_bEventNow&&!_isEventDynamic)return;
 if(!env->state)return;
 data=&_arsStgEfctBuff[buffer];
 switch(env->type) {
 case 0:case 1:count=_SetDispPosAll(data,env->amount);break;
 case 2:case 3:count=set_rain(data,env);break;
 case 4:case 5:return;
 default:return;
 }
 packet=&gVif1Packet[buffer];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 d2_open_inline();   /* (the block the frame held: the state words, then the snow or rain: PRIM, RGBAQ (and TEX0_2), then UV and XYZ2 or XYZ2 a point) */
 d2s_env_words(SheetAlphaADD1,4);
 d2s_env_words(TestReg,1);
 d2s_env_words(EffDimxReg,1);
 d2s_env_words(Tex1RegOn,1);
 d2s_env_words(ClampRegOff,1);
 {const u64 *w=(const u64 *)data+4;int k,snow=env->type<2;
  d2_tag(0,0);d2_word(0,w[0]);d2_word(1,w[1]);if(snow)d2_word(7,w[2]);d2_tag_end();
  d2_tag(0,0);
  for(k=0;k<count;k++){const u64 *p=(const u64 *)data->particles[k];if(snow){d2_word(3,p[0]);d2_word(5,p[1]);d2_word(3,p[2]);d2_word(5,p[3]);}else{d2_word(5,p[0]);d2_word(5,p[1]);d2_word(5,p[2]);d2_word(5,p[3]);}}
  d2_tag_end();}
 d2_close(packet);_DrawStgEfctFog(env,buffer);
#else
 sceVif1PkCnt(packet,0);sceVif1PkAlign(packet,2,0);sceVif1PkAlign(packet,2,3);sceVif1PkOpenDirectCode(packet,0);
 sceVif1PkAddDirectDataN(packet,SheetAlphaADD1+16,5);sceVif1PkAddDirectDataN(packet,TestReg+16,2);sceVif1PkAddDirectDataN(packet,EffDimxReg+16,2);sceVif1PkAddDirectDataN(packet,Tex1RegOn+16,2);sceVif1PkAddDirectDataN(packet,ClampRegOff+16,2);
 data->tag[0]=0x4400000000000000ULL|(count|0x8000);
 sceVif1PkAddDirectDataN(packet,(char*)data+16,(sizeof(Buffer)-(1024-count)*32)/16-1);
 sceVif1PkCloseDirectCode(packet);sceVif1PkTerminate(packet);_DrawStgEfctFog(env,buffer);
#endif
}
