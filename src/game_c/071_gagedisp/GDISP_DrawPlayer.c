/* gagedisp.c: GDISP_DrawPlayer (0x2bf7a8). From legacy slot_D481; wave6/big2: gScreenX/gScreenY/gResV_div
 * volatile as in include/071_gagedisp.h (route B), otherwise unchanged (first unit). */
typedef unsigned long long u64;
struct Tex481{int x,y,u,v,width,height,palette,other;};
struct Sprite481{char pre[32];u64 clamp;char pad0[104];u64 texture;char pad1[8];u64 color;unsigned short u0,v0;char pad2[4];unsigned short x0,y0;unsigned z0;unsigned short u1,v1;char pad3[4];unsigned short x1,y1;unsigned z1;char pad4[8];};
struct Packet481{char header[16];struct Sprite481 sprite[17];char name[256];};
struct Coord481{int x,y,z,w;};
extern struct Packet481 GdPlPkt[2];extern struct Tex481 GdPlTexInfo[17];extern int GdPlMaxLenNow,GdPlLifeLenNow,GdPlLifeLenTimer,GdPlMusoLenNow,GdPlMusoRGB[4],GdPlTimeLen[3],GdPlYumiCount;extern volatile int gScreenX,gScreenY,gResV_div;
extern u64 (*gulClutData)[4],sprt_tex0;extern char gVif1Packet[2][32];extern void sceVif1PkRef(void*,void*,int,int,int,int);
static __inline__ u64 Texture481(int p){return (sprt_tex0&0xfff8001fffffffffULL)|((gulClutData[p+80][0]>>6)<<37);}
static __inline__ void Width481(struct Sprite481*s,struct Tex481*t,int delta){s->x1=(gScreenX+(unsigned short)t->x+((unsigned short)t->width+delta))<<4;s->u1=((unsigned short)t->u+(unsigned short)t->width+delta)<<4;}
static __inline__ void Length481(struct Sprite481*s,struct Tex481*t,int length){s->x1=(gScreenX+((unsigned short)t->x+(unsigned short)length))<<4;s->u1=((unsigned short)t->u+(unsigned short)length)<<4;}
static __inline__ void UV481(struct Sprite481*s,struct Coord481*p){s->u0=(unsigned short)p[0].x<<4;s->v0=(unsigned short)p[0].y<<4;s->u1=(unsigned short)p[1].x<<4;s->v1=(unsigned short)p[1].y<<4;}
static __inline__ void XYZ481(struct Sprite481*s,int second,int x,int y,unsigned z){if(second){s->x1=x;s->y1=y;s->z1=z;}else{s->x0=x;s->y0=y;s->z0=z;}}
static __inline__ void Rect481(struct Sprite481*s,struct Tex481*t){XYZ481(s,0,(gScreenX+(unsigned short)t->x)<<4,(gScreenY+t->y/gResV_div)<<4,65535);XYZ481(s,1,(gScreenX+((unsigned short)t->x+(unsigned short)t->width))<<4,(gScreenY+(t->y+t->height)/gResV_div)<<4,65535);}
static __inline__ void Delta481(struct Sprite481*s,struct Tex481*t,int delta){s->x0=(gScreenX+((unsigned short)t->x+delta))<<4;s->x1=(gScreenX+(unsigned short)t->x+((unsigned short)t->width+delta))<<4;}
void GDISP_DrawPlayer(void){
 struct Coord481 uv[2];
 int life=GdPlLifeLenNow,percent,delta=GdPlMaxLenNow-64,i,place;
 struct Packet481*p=&GdPlPkt[*(int*)0x70003ffc];u64 texture;struct Tex481*tex=GdPlTexInfo;
 Width481(&p->sprite[1],&tex[1],delta);
 Delta481(&p->sprite[2],&tex[2],delta);
 percent=life*100/GdPlMaxLenNow;
 if(percent>=60)texture=Texture481(19);else if(percent>=30)texture=Texture481(20);else texture=Texture481(21);
 Length481(&p->sprite[4],&GdPlTexInfo[4],GdPlLifeLenNow);p->sprite[4].texture=texture;
 Length481(&p->sprite[3],&GdPlTexInfo[3],life+GdPlLifeLenTimer/2);p->sprite[3].texture=texture;
 Length481(&p->sprite[5],&GdPlTexInfo[5],GdPlMusoLenNow);
 p->sprite[5].color=0x100000000ULL|(u64)GdPlMusoRGB[0]|((u64)GdPlMusoRGB[1]<<8)|((u64)GdPlMusoRGB[2]<<16)|((u64)GdPlMusoRGB[3]<<24);
 place=10;
 for(i=0;i<2;i++){
  int digit;struct Sprite481*s=&p->sprite[i+9];struct Tex481*t=&GdPlTexInfo[i+9];
  if(GdPlYumiCount>place-1)digit=GdPlYumiCount/place%10;else digit=i==1?0:10;
  if(digit==10){XYZ481(s,0,0,0,65535);XYZ481(s,1,0,0,65535);}
  else{u64 clamp;Rect481(s,t);uv[0].x=t->u+t->width*digit;uv[0].y=t->v;uv[1].x=uv[0].x+t->width;uv[1].y=uv[0].y+t->height;clamp=10|((u64)uv[0].x<<4)|((u64)(uv[1].x-1)<<14)|((u64)uv[0].y<<24)|((u64)(uv[1].y-1)<<34);UV481(s,uv);s->clamp=clamp;}
  place/=10;
 }
 for(i=0;i<3;i++){
  if(!GdPlTimeLen[i]){p->sprite[i+11].x1=p->sprite[i+11].x0;p->sprite[i+14].x1=p->sprite[i+14].x0;}
  else{p->sprite[i+11].x1=((gScreenX+56)+(unsigned short)GdPlTexInfo[i+11].x)<<4;p->sprite[i+14].x1=(gScreenX+((unsigned short)GdPlTexInfo[i+14].x+(unsigned short)GdPlTimeLen[i]))<<4;}
 }
 sceVif1PkRef(gVif1Packet[*(int*)0x70003ffc],p,238,0,0,0);
}
