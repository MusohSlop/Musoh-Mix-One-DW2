/* Draft from legacy slot-F F158 (self-contained layout), statement order swept. */
typedef unsigned U;typedef unsigned long long U64;typedef unsigned short H;typedef unsigned UI128 __attribute__((mode(TI)));
struct GifTag{U64 nloop:15,eop:1,pad:30,pre:1,prim:11,flg:2,nreg:4;U64 reg0:4,rest:60;};
struct Tile{U64 head[3],color;H x0,y0;U z0;H x1,y1;U z1;};
struct CineData{U header[4];struct GifTag giftag;U64 alpha,alphaReg;struct Tile tile[2];};
struct CineManager{int active,count,mode,step;};
extern struct CineData _sCineData[2];extern struct CineManager _sCineMger;extern void init_tile_tag(void*,int);
void g_EventInitCinemaScope(void){int i;for(i=0;i<2;i++){
 struct CineData*p=&_sCineData[i];
 *(UI128*)&_sCineData[i].giftag = 0;
 p->header[2] = 0x11000000;
 p->giftag.nloop = 1;
 p->giftag.eop = 1;
 p->giftag.nreg = 1;
 p->header[3] = 0x50000008;
 p->giftag.reg0 = 14;
 p->alpha = 0x3000e;
 p->alphaReg = 0x48;
 p->header[0] = 0;
 p->header[1] = 0;
 {
  struct Tile *upper = &_sCineData[i].tile[0];
  init_tile_tag(upper, 1);
  upper->y0 = 0x7940;
  upper->y1 = 0x7b40;
  upper->color = 0x180010101ULL;
  upper->x0 = 0x6c00;
  upper->z0 = 65535;
  upper->x1 = 0x9400;
  upper->z1 = 65535;
 }
 {
  struct Tile *lower = &_sCineData[i].tile[1];
  init_tile_tag(lower, 1);
  lower->color = 0x180010101ULL;
  lower->x0 = 0x6c00;
  lower->y0 = 0x84c0;
  lower->z0 = 65535;
  lower->x1 = 0x9400;
  lower->y1 = 0x86c0;
  lower->z1 = 65535;
 }
 p->tile[0].head[2]=0x306;p->tile[1].head[2]=0x306;
 }
 _sCineMger.active=1;_sCineMger.count=0;_sCineMger.mode=0;_sCineMger.step=0;
}
