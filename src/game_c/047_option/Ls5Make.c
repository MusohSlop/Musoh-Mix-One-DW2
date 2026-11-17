typedef unsigned long long U64;
struct Vertex175 {U64 color;unsigned short x,y;unsigned z;};
struct Packet175 {unsigned dma[4];U64 tag[2],primitive;struct Vertex175 vertex[5];U64 padding;};
extern struct{char p[0x35180];struct Packet175 packet[2][24];char gap[0x4af14-0x36980];int active[24];}*ocp;
typedef struct LineColor {
    int red, green, blue;
} LineColor;

extern LineColor opedl_rgb[16];
extern volatile int gScreenX, gScreenY, gResV_div;
extern U64 LS5_TAG[2];
static inline U64 Color175(U64 r,U64 g,U64 b,U64 a,U64 q){return r|(g<<8)|(b<<16)|(a<<24)|(q<<32);}
void Ls5Make(int frame,unsigned index,int on,int x0,int y0,int x1,int y1,int x2,int y2,int x3,int y3,int color,int alpha){
 if(index<24){
 struct Packet175*p=&ocp->packet[frame][index];int r,g,b;
 ocp->active[index]=on;
 p->dma[0]=0x11000000;p->dma[1]=0;p->dma[2]=0;p->dma[3]=0x50000007;
 r=opedl_rgb[color].red;
 g=opedl_rgb[color].green;
 b=opedl_rgb[color].blue;
 p->tag[0]=LS5_TAG[0];p->tag[1]=LS5_TAG[1];p->primitive=0x34a;
 p->vertex[0].color=Color175(r,g,b,alpha,1);
 p->vertex[1].color=Color175(r,g,b,alpha,1);
 p->vertex[2].color=Color175(r,g,b,alpha,1);
 p->vertex[3].color=Color175(r,g,b,alpha,1);
 p->vertex[4].color=Color175(r,g,b,alpha,1);
 p->vertex[4].x=p->vertex[0].x=(gScreenX+x0)<<4;
 p->vertex[4].y=p->vertex[0].y=(gScreenY+y0/gResV_div)<<4;
 p->vertex[0].z=p->vertex[4].z=65535;
 p->vertex[1].x=(gScreenX+x1)<<4;p->vertex[1].y=(gScreenY+y1/gResV_div)<<4;p->vertex[1].z=65535;
 p->vertex[2].x=(gScreenX+x2)<<4;p->vertex[2].y=(gScreenY+y2/gResV_div)<<4;p->vertex[2].z=65535;
 p->vertex[3].x=(gScreenX+x3)<<4;p->vertex[3].y=(gScreenY+y3/gResV_div)<<4;p->vertex[3].z=65535;
 }
}
