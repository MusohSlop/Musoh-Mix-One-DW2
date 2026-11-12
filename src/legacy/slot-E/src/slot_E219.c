typedef unsigned long long u64;
struct TextureInfo{int x,y,u,v,width,height,palette,other;};
struct Sprite{u64 data[26];};struct GourTex{u64 data[32];};struct Packet{char header[16];struct Sprite sprite;struct GourTex digits[8];};
extern struct Packet KComPkt[2];extern struct TextureInfo KComTexInfoSprt,KComTexInfoGtex;
extern u64 KComNumColor[4][8],(*gulClutData)[4],sprt_tex0;extern int KComTimer,KComBackUp;
extern void GSPRM_InitVif1Code(void*,int),GSPRM_InitSprtPacket(void*,u64,struct TextureInfo*,int),GSPRM_InitGourTexPacket(void*,u64,struct TextureInfo*,int,void*);
static inline u64 texture_word(int palette){return (sprt_tex0&0xfff8001fffffffffULL)|((gulClutData[palette+80][0]>>6)<<37);}
void KCNT_InitCombo(void){int i,j;struct Packet*p;struct GourTex*g;struct TextureInfo*t;
KComTimer=0;KComBackUp=0;
for(i=0;i<2;i++){
p=&KComPkt[i];t=&KComTexInfoSprt;GSPRM_InitVif1Code(p,141);GSPRM_InitSprtPacket(&p->sprite,texture_word(t->palette),t,65535);g=p->digits;t=&KComTexInfoGtex;
for(j=0;j<8;j++){GSPRM_InitGourTexPacket(g,texture_word(t->palette),t,65535,KComNumColor[j%4]);g++;}
}}
