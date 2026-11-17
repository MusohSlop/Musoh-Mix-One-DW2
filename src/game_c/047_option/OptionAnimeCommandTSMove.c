typedef unsigned long long u64;
typedef struct Animation142 {int enabled,type,x0,y0,x1,y1,half,pad,duration,time;} Animation142;
typedef struct Vertex142 {u64 color,uv;unsigned short x,y;unsigned int z;} Vertex142;
typedef struct Sprite142 {u64 texture,primitive;Vertex142 vertex[4];} Sprite142;
extern unsigned int OFontSize[3];
extern volatile int gScreenX,gScreenY,gResV_div;
extern int Kajyuu(int,int,int,int);
void OptionAnimeCommandTSMove(int frame,Animation142 *a,Sprite142 *p)
{
 int width=0,height=0,x,y,bottom;unsigned int divisor;
 if(a->time<=a->duration){
  x=Kajyuu(a->x0,a->duration-a->time,a->x1,a->time);
  y=Kajyuu(a->y0,a->duration-a->time,a->y1,a->time);
  divisor=1;if(a->half)divisor=2;
  switch(a->type){
  case 3:
   width=Kajyuu(OFontSize[2]/divisor,a->duration-a->time,OFontSize[1]/divisor,a->time);
   height=Kajyuu(OFontSize[2]/divisor,a->duration-a->time,OFontSize[1]/divisor,a->time);break;
  case 4:
   width=Kajyuu(OFontSize[1]/divisor,a->duration-a->time,OFontSize[2]/divisor,a->time);
   height=Kajyuu(OFontSize[1]/divisor,a->duration-a->time,OFontSize[2]/divisor,a->time);break;
  }
  
 x+=gScreenX;y=gScreenY+y/gResV_div;
 p->vertex[3].z=65535;p->vertex[0].z=65535;p->vertex[1].z=65535;p->vertex[2].z=65535;
 p->vertex[2].x=x<<4;p->vertex[3].x=(x+width)<<4;
 p->vertex[0].x=x<<4;p->vertex[1].x=(x+width)<<4;
 p->vertex[0].y=y<<4;p->vertex[1].y=y<<4;
 bottom=y+height/gResV_div;
 p->vertex[2].y=bottom<<4;p->vertex[3].y=bottom<<4;
a->time++;
 }else{
  divisor=1;if(a->half)divisor=2;a->enabled=0;x=a->x1;y=a->y1;
  switch(a->type){case 3:width=height=OFontSize[1]/divisor;break;case 4:width=height=OFontSize[2]/divisor;break;}
  
 x+=gScreenX;y=gScreenY+y/gResV_div;
 p->vertex[3].z = 65535;
 p->vertex[2].x = x << 4;
 p->vertex[3].x = (x + width) << 4;
 p->vertex[0].x = x << 4;
 p->vertex[0].z = 65535;
 p->vertex[1].x = (x + width) << 4;
 p->vertex[1].z = 65535;
 p->vertex[2].z = 65535;
 p->vertex[0].y=y<<4;p->vertex[1].y=y<<4;
 bottom=y+height/gResV_div;
 p->vertex[2].y=bottom<<4;p->vertex[3].y=bottom<<4;

 }
}
