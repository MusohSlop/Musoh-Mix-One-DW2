typedef unsigned long long u64;
typedef struct {char pad[40];u64 color;char tail[32];} FogPacket;
typedef struct {char pad[502];unsigned short alpha;char pad2[10];unsigned short mode;} Effect;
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
 sceVif1PkCnt(packet,0);sceVif1PkAlign(packet,2,0);sceVif1PkAlign(packet,2,3);sceVif1PkOpenDirectCode(packet,0);
 sceVif1PkAddDirectDataN(packet,flash?_sThunderAlpha+16:SheetAlphaADD2+16,5);
 sceVif1PkAddDirectDataN(packet,TestReg+16,2);
 sceVif1PkAddDirectDataN(packet,EffDimxRegD+16,2);
 sceVif1PkAddDirectDataN(packet,Tex1RegOn+16,2);
 sceVif1PkAddDirectDataN(packet,ClampRegOff+16,2);
 sceVif1PkAddDirectDataN(packet,(char*)fog+16,4);
 sceVif1PkCloseDirectCode(packet);sceVif1PkTerminate(packet);
}
