/* gagedisp.c: player bars, ammunition digits and timed bonus gauges. */
typedef unsigned long long u64;
struct Tex481{int x,y,u,v,width,height,palette,other;};
struct Sprite481{char pre[32];u64 clamp;char pad0[104];u64 texture;char pad1[8];u64 color;unsigned short u0,v0;char pad2[4];unsigned short x0,y0;unsigned z0;unsigned short u1,v1;char pad3[4];unsigned short x1,y1;unsigned z1;char pad4[8];};
struct Packet481{char header[16];struct Sprite481 sprite[17];char name[256];};
struct Coord481{int x,y,z,w;};
extern struct Packet481 GdPlPkt[2];extern struct Tex481 GdPlTexInfo[17];extern int GdPlMaxLenNow,GdPlLifeLenNow,GdPlLifeLenTimer,GdPlMusoLenNow,GdPlMusoRGB[4],GdPlTimeLen[3],GdPlYumiCount;extern volatile int gScreenX,gScreenY,gResV_div;
extern u64 (*gulClutData)[4],sprt_tex0;extern char gVif1Packet[2][32];extern void sceVif1PkRef(void*,void*,int,int,int,int);
static __inline__ struct Sprite481 *GetSprite(struct Packet481 *packet,int index)
{
 return (struct Sprite481 *)((unsigned int)packet+(index*208+16));
}
static __inline__ u64 Texture481(int p){return (sprt_tex0&0xfff8001fffffffffULL)|((gulClutData[p+80][0]>>6)<<37);}
static __inline__ void Width481(struct Sprite481*s,struct Tex481*t,int delta){s->x1=(gScreenX+(unsigned short)t->x+((unsigned short)t->width+delta))<<4;s->u1=((unsigned short)t->u+(unsigned short)t->width+delta)<<4;}
static __inline__ void Length481(struct Sprite481*s,struct Tex481*t,int length){s->x1=(gScreenX+((unsigned short)t->x+(unsigned short)length))<<4;s->u1=((unsigned short)t->u+(unsigned short)length)<<4;}
static __inline__ void UV481(struct Sprite481*s,struct Coord481*p){s->u0=(unsigned short)p[0].x<<4;s->v0=(unsigned short)p[0].y<<4;s->u1=(unsigned short)p[1].x<<4;s->v1=(unsigned short)p[1].y<<4;}
static __inline__ void XYZ481(struct Sprite481*s,int second,int x,int y,unsigned z){if(second){s->x1=x;s->y1=y;s->z1=z;}else{s->x0=x;s->y0=y;s->z0=z;}}
static __inline__ void Rect481(struct Sprite481*s,struct Tex481*t)
{
 s->x0=(gScreenX+(unsigned short)t->x)<<4;
 s->y0=(gScreenY+t->y/gResV_div)<<4;
 s->z0=65535;
 s->x1=(gScreenX+((unsigned short)t->x+(unsigned short)t->width))<<4;
 s->y1=(gScreenY+(t->y+t->height)/gResV_div)<<4;
 s->z1=65535;
}
static __inline__ u64 RGBA481(int r,int g,int b,int a)
{
 return (u64)r|((u64)g<<8)|((u64)b<<16)|((u64)a<<24)|0x100000000ULL;
}
static __inline__ void Delta481(struct Sprite481*s,struct Tex481*t,int delta){s->x0=(gScreenX+((unsigned short)t->x+delta))<<4;s->x1=(gScreenX+(unsigned short)t->x+((unsigned short)t->width+delta))<<4;}
void GDISP_DrawPlayer(void){
 struct Coord481 uv[2];
 struct Sprite481 *s;struct Tex481 *t;
 int life=GdPlLifeLenNow,percent,delta=GdPlMaxLenNow-64,i,place,index;
 struct Packet481*p=&GdPlPkt[*(int*)0x70003ffc];u64 texture;struct Tex481*tex=GdPlTexInfo;
 s=GetSprite(p,1);t=&tex[1];Width481(s,t,delta);
 s=GetSprite(p,2);t=&tex[2];Delta481(s,t,delta);
 percent=life*100/GdPlMaxLenNow;
 if(percent>=60)texture=Texture481(19);else if(percent>=30)texture=Texture481(20);else texture=Texture481(21);
 s=GetSprite(p,4);t=&tex[4];Length481(s,t,(unsigned short)GdPlLifeLenNow);s->texture=texture;
 s=GetSprite(p,3);t=&tex[3];Length481(s,t,life+GdPlLifeLenTimer/2);s->texture=texture;
 s=GetSprite(p,5);t=&tex[5];Length481(s,t,(unsigned short)GdPlMusoLenNow);
 s->color=RGBA481(GdPlMusoRGB[0],GdPlMusoRGB[1],GdPlMusoRGB[2],GdPlMusoRGB[3]);
 place=10;
 for(i=0;i<2;i++){
  int digit;s=GetSprite(p,i+9);t=&tex[i+9];
  if(GdPlYumiCount>place-1)digit=GdPlYumiCount/place%10;else digit=i==1?0:10;
  if(digit==10){XYZ481(s,0,0,0,65535);XYZ481(s,1,0,0,65535);}
  else{u64 clamp;Rect481(s,t);uv[0].x=t->u+t->width*digit;uv[0].y=t->v;uv[1].x=uv[0].x+t->width;uv[1].y=uv[0].y+t->height;clamp=10|((u64)uv[0].x<<4)|((u64)(uv[1].x-1)<<14)|((u64)uv[0].y<<24)|((u64)(uv[1].y-1)<<34);UV481(s,uv);s->clamp=clamp;}
  place/=10;
 }
 for(i=0;i<3;i++){
  if(!GdPlTimeLen[i]){index=i+11;s=&p->sprite[index];s->x1=s->x0;index=i+14;s=&p->sprite[index];s->x1=s->x0;}
  else{index=i+11;t=&GdPlTexInfo[index];s=&p->sprite[index];s->x1=(gScreenX+56+(unsigned short)t->x)<<4;index=i+14;t=&GdPlTexInfo[index];s=&p->sprite[index];s->x1=(gScreenX+((unsigned short)t->x+(unsigned short)GdPlTimeLen[i]))<<4;}
 }
 sceVif1PkRef(gVif1Packet[*(int*)0x70003ffc],p,238,0,0,0);
}
