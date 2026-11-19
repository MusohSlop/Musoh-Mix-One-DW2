/* killcnt.c: KCNT_DrawCombo (draft from legacy slot-A A226; screen globals volatile per route B) */
enum {
    COMBO_DIGITS = 2,
    COMBO_TRAILS = 4,
    COMBO_MINIMUM = 5,
    COMBO_SETTLED_TIMER = 112,
    BLANK_DIGIT = 10
};

#include "069_setprim.h"
#include "230_libvifpk.h"

typedef u_long64 u64;
typedef struct Vertex {
    u64 rgba;
    unsigned short u, v;
    int unused;
    unsigned short x, y;
    unsigned int z;
} Vertex;
typedef struct GourTex {
    GsprmEnv env;
    u64 tex0, prim;
    Vertex vertex[4];
} GourTex;
typedef struct Packet {
    unsigned int vif[4];
    GsprmSprtPacket label;
    u64 label_padding;
    GourTex digits[COMBO_DIGITS * COMBO_TRAILS];
} Packet;
typedef union Coord {int i[4];unsigned short h[8];} Coord;
extern Packet KComPkt[2];
extern GsprmTexInfo KComTexInfoGtex;
typedef struct { int x, y; } ComboPosition;
typedef struct { int red, green, blue, alpha; } ComboColor;

extern int KComTimer, KComBackUp;
extern ComboPosition KComNumXYPos[COMBO_DIGITS][4];
extern ComboColor KComNumColor[COMBO_TRAILS][4];
extern sceVif1Packet gVif1Packet[2];
static __inline__ void Position(GourTex*p,int corner,int x,int y,unsigned int z){p->vertex[corner].x=(gScreenX+x)<<4;p->vertex[corner].y=(gScreenY+y/gResV_div)<<4;p->vertex[corner].z=z;}
static __inline__ u64 RGBA(int r,int g,int b,int a,int q)
{
 return (u64)r|((u64)g<<8)|((u64)b<<16)|((u64)a<<24)|((u64)q<<32);
}
static __inline__ void Colors(GourTex *p, const ComboColor c[4], int alpha)
{
    u64 a = RGBA(c[0].red, c[0].green, c[0].blue, alpha, 1),
        b = RGBA(c[1].red, c[1].green, c[1].blue, alpha, 1),
        cc = RGBA(c[2].red, c[2].green, c[2].blue, alpha, 1),
        d = RGBA(c[3].red, c[3].green, c[3].blue, alpha, 1);

    p->vertex[0].rgba = a;
    p->vertex[1].rgba = b;
    p->vertex[2].rgba = cc;
    p->vertex[3].rgba = d;
}
static __inline__ void TexCoords(GourTex*p,Coord*a,Coord*b){
 p->env.clamp.data=((u64)a->i[0]<<4)|((u64)(b->i[0]-1)<<14)|((u64)a->i[1]<<24)|((u64)(b->i[1]-1)<<34)|10;
 p->vertex[1].v=a->h[2]<<4;p->vertex[2].u=a->h[0]<<4;p->vertex[3].u=b->h[0]<<4;p->vertex[3].v=b->h[2]<<4;
 p->vertex[0].u=a->h[0]<<4;p->vertex[0].v=a->h[2]<<4;p->vertex[1].u=b->h[0]<<4;p->vertex[2].v=b->h[2]<<4;
}
static __inline__ GourTex *GetSprite(Packet *p,int index)
{
 return &p->digits[index];
}
void KCNT_DrawCombo(void)
{
 int timer = KComTimer, count, fade, power, digit, i, j, alpha;
 Packet *packet = &KComPkt[*(int *)0x70003ffc];
 Coord a, b;
 int spread;
 GourTex *p;

 if (!timer)
  return;
 count = KComBackUp;
 if (count < COMBO_MINIMUM)
  return;
 power = 10;
 fade = 0;
 if (timer > COMBO_SETTLED_TIMER)
  fade = timer - COMBO_SETTLED_TIMER;
 for(i=0;i<COMBO_DIGITS;i++,power/=10){
  if(count>power-1)digit=(count/power)%10;else digit=i==COMBO_DIGITS-1?0:BLANK_DIGIT;
  spread=12;for(j=0;j<COMBO_TRAILS;j++,spread-=4){
   p=GetSprite(packet,i*COMBO_TRAILS+j);
   if(digit==BLANK_DIGIT||(timer<=COMBO_SETTLED_TIMER&&j!=COMBO_TRAILS-1)){
    p->vertex[0].x=0;
    p->vertex[0].y=0;
    p->vertex[0].z=65535;
    p->vertex[1].x=0;
    p->vertex[1].y=0;
    p->vertex[1].z=65535;
    p->vertex[2].x=0;
    p->vertex[2].y=0;
    p->vertex[2].z=65535;
    p->vertex[3].x=0;
    p->vertex[3].y=0;
    p->vertex[3].z=65535;
   }else{
    int offset=fade*spread;
    Position(p,0,(unsigned short)KComNumXYPos[i][0].x-offset*2,KComNumXYPos[i][0].y,65535);
    Position(p,1,(unsigned short)KComNumXYPos[i][1].x+offset,KComNumXYPos[i][1].y,65535);
    Position(p,2,(unsigned short)KComNumXYPos[i][2].x-offset*3,KComNumXYPos[i][2].y,65535);
    Position(p,3,(unsigned short)KComNumXYPos[i][3].x,KComNumXYPos[i][3].y,65535);
    a.i[0]=KComTexInfoGtex.u+KComTexInfoGtex.w*digit;
    a.i[1]=KComTexInfoGtex.v;
    b.i[0]=a.i[0]+KComTexInfoGtex.w;
    b.i[1]=a.i[1]+KComTexInfoGtex.h;
    TexCoords(p,&a,&b);
    if(j==COMBO_TRAILS-1){p->env.alpha.data=0x8000000044ULL;alpha=fade?0:128;}
    else{p->env.alpha.data=0x8000000048ULL;alpha=64-fade*8;}
    Colors(p,KComNumColor[j],alpha);
   }
  }
 }
 sceVif1PkRef(&gVif1Packet[*(int *)0x70003ffc], (u_long128 *)packet,
              sizeof(*packet) / sizeof(u_long128), 0, 0, 0);
}
