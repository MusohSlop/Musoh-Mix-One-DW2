/* killcnt.c: KCNT_DrawCount (draft from legacy slot-E E284; gScreenX/gScreenY/gResV_div volatile per route B) */
typedef unsigned long long u64;
typedef struct {int x,y,u,v,width,height,palette,other;} TextureInfo;
typedef struct {unsigned short u,v;int unused;unsigned short x,y;int z;} Corner;
typedef struct {u64 header[20];u64 color;Corner corners[2];u64 tail;} Sprite;
typedef struct {char header[16];Sprite sprites[23];} Packet;
typedef union {int i[4];unsigned short h[8];} Coord;
extern Packet KCntPkt[2];extern TextureInfo KCntTexInfo[23];
extern int KCntTimer,KCntBackUp;
extern volatile int gScreenX,gScreenY,gResV_div;
extern unsigned int KCntFlushTime,KCntFlushNum;
extern char gVif1Packet[2][32];extern void sceVif1PkRef(void*,void*,int,int,int,int);
static inline void ScreenXY(int *x,int *y){*x+=gScreenX;*y=*y/gResV_div+gScreenY;*x<<=4;*y<<=4;}
static inline void Position(Sprite *p,int corner,int x,int y,int z){ScreenXY(&x,&y);p->corners[corner].x=x;p->corners[corner].y=y;p->corners[corner].z=z;}
static inline void TexCoords(Sprite *p,Coord *a,Coord *b){
 p->corners[0].u=a->h[0]<<4;p->corners[0].v=a->h[2]<<4;p->corners[1].u=b->h[0]<<4;p->corners[1].v=b->h[2]<<4;
 p->header[4]=10|((u64)a->i[0]<<4)|((u64)(b->i[0]-1)<<14)|((u64)a->i[1]<<24)|((u64)(b->i[1]-1)<<34);
}
static inline void Clear(Sprite*p){p->corners[0].x=0;p->corners[0].y=0;p->corners[0].z=0;p->corners[1].x=0;p->corners[1].y=0;p->corners[1].z=0;}
void KCNT_DrawCount(void){
 int pulse=KCntTimer<9?KCntTimer:16-KCntTimer,i,j,digit,number,power,offset,timer,alpha;unsigned int flush,count;int left,right,expand;
 Packet *packet;Sprite *p;TextureInfo *t;Coord a,b;u64 color;
 offset=pulse*2;
 packet=(Packet *)((unsigned int)KCntPkt+*(int*)0x70003ffc*sizeof(Packet));p=&packet->sprites[0];t=&KCntTexInfo[0];
 Position(p,0,(unsigned short)t->x-offset,t->y-offset,65535);
 Position(p,1,(unsigned short)t->x+(unsigned short)t->width+offset,t->y+t->height+offset,65535);
 alpha=pulse*12+128;p->color=(u64)alpha|((u64)alpha<<8)|0x180800000ULL;
 number=KCntBackUp;power=1000;
 for(i=0;i<4;i++,power/=10){
  if(number>power-1)digit=(number/power)%10;else digit=i==3?0:10;
  timer=KCntTimer;
  for(j=0;j<4;j++){
   p=&packet->sprites[3+i*4+j];t=&KCntTexInfo[3+i*4+j];
   if(digit==10||(!timer&&j!=3)){p->corners[1].z=0;p->corners[0].x=0;p->corners[0].y=0;p->corners[0].z=0;p->corners[1].x=0;p->corners[1].y=0;}
   else{
    offset=KCntTimer*(8-j);alpha=32*(j+1)-KCntTimer*2*(j+1);
    Position(p,0,(unsigned short)t->x-offset,t->y-offset,65535);
    Position(p,1,(unsigned short)t->x+(unsigned short)t->width,t->y+t->height,65535);
    a.i[0]=t->u+t->width*digit;a.i[1]=t->v;b.i[0]=a.i[0]+t->width;b.i[1]=a.i[1]+t->height;
    TexCoords(p,&a,&b);p->color=0x100808080ULL|((u64)alpha<<24);
   }
  }
 }
 flush=KCntFlushTime;
 if(!flush){for(i=0;i<4;i++)Clear(&packet->sprites[19+i]);}
 else{
  count=KCntFlushNum;
  if(count>=1000)offset=68;else if(count>=100)offset=8;else offset=-52;
  if(flush<=8){alpha=flush*16;expand=0;}else if(flush<=16){alpha=128;expand=0;}else{alpha=(24-flush)*16;expand=(flush-16)*8;}
  color=0x100808080ULL|((u64)alpha<<24);left=offset+expand*2;right=offset-expand*2;expand*=4;
  count=KCntFlushNum;power=1000;
  for(i=0,p=&packet->sprites[19],t=&KCntTexInfo[19];i<4;i++,power/=10,p++,t++,left+=120,right+=120){
   if(count>(unsigned)(power-1))digit=(count/(unsigned)power)%10;else digit=i==3?0:10;
   if(digit==10)Clear(p);
   else{
    Position(p,0,left,t->y-expand,65535);
    Position(p,1,120+right,t->y+expand+144,65535);
    a.i[0]=t->u+t->width*digit;a.i[1]=t->v;b.i[0]=a.i[0]+t->width;b.i[1]=a.i[1]+t->height;
    TexCoords(p,&a,&b);p->color=color;
   }
  }
 }
 sceVif1PkRef(gVif1Packet[*(int*)0x70003ffc],packet,300,0,0,0);
}
