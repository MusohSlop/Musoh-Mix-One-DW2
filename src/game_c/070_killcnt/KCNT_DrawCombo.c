/* killcnt.c: KCNT_DrawCombo (draft from legacy slot-A A226; screen globals volatile per route B) */
typedef unsigned long long u64;
typedef struct Texture {int x,y,u,v,width,height,palette,other;} Texture;
typedef struct Vertex {u64 rgba;unsigned short u,v;int unused;unsigned short x,y;unsigned int z;} Vertex;
typedef struct GourTex {u64 header[20];Vertex vertex[4];} GourTex;
typedef struct Packet {char header[224];GourTex digits[8];} Packet;
typedef union Coord {int i[4];unsigned short h[8];} Coord;
extern Packet KComPkt[2];extern Texture KComTexInfoGtex;
extern int KComTimer,KComBackUp,KComNumXYPos[2][4][2],KComNumColor[4][4][4];
extern volatile int gScreenX,gScreenY,gResV_div;extern char gVif1Packet[2][32];
extern void sceVif1PkRef(void*,void*,int,int,int,int);
static __inline__ void Position(GourTex*p,int corner,int x,int y,unsigned int z){p->vertex[corner].x=(gScreenX+x)<<4;p->vertex[corner].y=(gScreenY+y/gResV_div)<<4;p->vertex[corner].z=z;}
static __inline__ u64 RGBA(int r,int g,int b,int a,int q)
{
 return (u64)r|((u64)g<<8)|((u64)b<<16)|((u64)a<<24)|((u64)q<<32);
}
static __inline__ void Colors(GourTex*p,int c[4][4],int alpha){
 u64 a=RGBA(c[0][0],c[0][1],c[0][2],alpha,1),b=RGBA(c[1][0],c[1][1],c[1][2],alpha,1),cc=RGBA(c[2][0],c[2][1],c[2][2],alpha,1),d=RGBA(c[3][0],c[3][1],c[3][2],alpha,1);
 p->vertex[0].rgba=a;p->vertex[1].rgba=b;p->vertex[2].rgba=cc;p->vertex[3].rgba=d;
}
static __inline__ void TexCoords(GourTex*p,Coord*a,Coord*b){
 p->header[4]=((u64)a->i[0]<<4)|((u64)(b->i[0]-1)<<14)|((u64)a->i[1]<<24)|((u64)(b->i[1]-1)<<34)|10;
 p->vertex[1].v=a->h[2]<<4;p->vertex[2].u=a->h[0]<<4;p->vertex[3].u=b->h[0]<<4;p->vertex[3].v=b->h[2]<<4;
 p->vertex[0].u=a->h[0]<<4;p->vertex[0].v=a->h[2]<<4;p->vertex[1].u=b->h[0]<<4;p->vertex[2].v=b->h[2]<<4;
}
static __inline__ GourTex *GetSprite(Packet *p,int index)
{
 return (GourTex *)((char *)p+(index*256+224));
}
void KCNT_DrawCombo(void){
 unsigned int packet_address=(unsigned int)KComPkt+*(int*)0x70003ffc*sizeof(Packet);Packet*packet=(Packet*)packet_address;int timer=KComTimer,count,fade,power,digit,i,j,alpha;
 Coord a,b;int spread;GourTex *p;
 if(!timer)return;count=KComBackUp;if(count<5)return;fade=0;power=10;if(timer>112)fade=timer-112;
 for(i=0;i<2;i++,power/=10){
  if(count>power-1)digit=(count/power)%10;else digit=i==1?0:10;
  spread=12;for(j=0;j<4;j++,spread-=4){
   p=GetSprite(packet,i*4+j);
   if(digit==10||(timer<113&&j!=3)){
    p->vertex[0].x=0;p->vertex[0].y=0;p->vertex[0].z=65535;
    p->vertex[1].x=0;p->vertex[1].y=0;p->vertex[1].z=65535;
    p->vertex[2].x=0;p->vertex[2].y=0;p->vertex[2].z=65535;
    p->vertex[3].x=0;p->vertex[3].y=0;p->vertex[3].z=65535;
   }else{
    int offset=fade*spread;
    Position(p,0,(unsigned short)KComNumXYPos[i][0][0]-offset*2,KComNumXYPos[i][0][1],65535);
    Position(p,1,(unsigned short)KComNumXYPos[i][1][0]+offset,KComNumXYPos[i][1][1],65535);
    Position(p,2,(unsigned short)KComNumXYPos[i][2][0]-offset*3,KComNumXYPos[i][2][1],65535);
    Position(p,3,(unsigned short)KComNumXYPos[i][3][0],KComNumXYPos[i][3][1],65535);
    a.i[0]=KComTexInfoGtex.u+KComTexInfoGtex.width*digit;a.i[1]=KComTexInfoGtex.v;
    b.i[0]=a.i[0]+KComTexInfoGtex.width;b.i[1]=a.i[1]+KComTexInfoGtex.height;
    TexCoords(p,&a,&b);
    if(j==3){p->header[6]=0x8000000044ULL;alpha=fade?0:128;}
    else{p->header[6]=0x8000000048ULL;alpha=64-fade*8;}
    Colors(p,KComNumColor[j],alpha);
   }
  }
 }
 sceVif1PkRef(gVif1Packet[*(int*)0x70003ffc],packet,142,0,0,0);
}
