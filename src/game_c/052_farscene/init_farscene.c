/* Draft from legacy slot-C C152_initial (self-contained layout). */
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef union {u128 quad;unsigned int code[4];} Header152;
typedef struct {unsigned short x,y;unsigned int z;} XY152;
typedef struct {u64 color;XY152 xy;} Vertex152;
typedef struct {u64 tag[3];Vertex152 vertex[4];u64 end;} Gour152;
typedef struct {u64 tag[5];unsigned short u0,v0;unsigned int p0;XY152 xy0;unsigned short u1,v1;unsigned int p1;XY152 xy1;u64 end;} Sprite152;
typedef struct {Header152 h0;Gour152 sky;Header152 h1;Sprite152 top[4];Header152 h2;Sprite152 corner;Header152 h3;Sprite152 bottom[4];} Scene152;
extern Scene152 Fscenes[2];
extern unsigned char sky_col[8][4];
extern float base_ang_buff[8],Fscene_base_ang;
extern u64 Fscene_tex0[4];
extern volatile int gScreenX,gScreenY,gResH,gResV;extern int FsOfsx;
extern struct {char prefix[0x3e91];unsigned char stage;} maindata;
extern void init_gour_tag(Gour152*,int),init_spritex_tag(Sprite152*,u64,int);
#define SCE_GS_SET_RGBAQ(r,g,b,a,q) ((u64)(r)|((u64)(g)<<8)|((u64)(b)<<16)|((u64)(a)<<24)|((u64)(q)<<32))
void init_farscene(void){
 int frame;
 int x,y,w,h;
 int texture;
 int j;
 Gour152*g;
 Sprite152*top,*corner,*bottom;
 int stage;
 x=gScreenX;
 y=gScreenY;
 w=gResH;
 h=gResV/2;
 stage=maindata.stage;
 texture=stage==6?2:0;
 for(frame=0;frame<2;frame++){
  g=&Fscenes[frame].sky;
  x=gScreenX;
  Fscenes[frame].h0.quad=(u128){0};
  top=Fscenes[frame].top;
  Fscenes[frame].h1.quad=(u128){0};
  bottom=Fscenes[frame].bottom;
  corner=&Fscenes[frame].corner;
  Fscenes[frame].h2.quad=(u128){0};
  Fscenes[frame].h3.quad=(u128){0};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag */
#else
  Fscenes[frame].h0.code[3]=0x50000006;
  Fscenes[frame].h2.code[3]=0x50000005;
  Fscenes[frame].h1.code[3]=0x5000000f;
  Fscenes[frame].h3.code[3]=0x5000000f;
#endif
  init_gour_tag(g,1);
  g->vertex[0].xy.x=x<<4;
  g->vertex[0].xy.y=y<<4;
  g->vertex[0].xy.z=1;
  g->vertex[1].xy.x=(x+w)<<4;
  g->vertex[1].xy.y=y<<4;
  g->vertex[1].xy.z=1;
  g->vertex[2].xy.x=x<<4;
  g->vertex[3].xy.x=(x+w)<<4;
  g->vertex[2].xy.y=(y+h)<<4;
  g->vertex[0].color=SCE_GS_SET_RGBAQ(sky_col[stage][0],sky_col[stage][1],sky_col[stage][2],0x80,1);
  g->vertex[2].xy.z=1;
  g->vertex[3].xy.y=(y+h)<<4;
  g->vertex[1].color=SCE_GS_SET_RGBAQ(sky_col[stage][0],sky_col[stage][1],sky_col[stage][2],0x80,1);
  g->vertex[3].xy.z=1;
  g->vertex[2].color=SCE_GS_SET_RGBAQ(sky_col[stage][0],sky_col[stage][1],sky_col[stage][2],0x80,1);
  g->vertex[3].color=SCE_GS_SET_RGBAQ(sky_col[stage][0],sky_col[stage][1],sky_col[stage][2],0x80,1);
  for(j=0;j<4;j++,top++){
   Sprite152*p=top;
   {int never=j<0;if(never&2)j=0;} /* FAKEMATCH: never&2 is 0 only for combine; the dead j set keeps j (s3) ahead of x (s4) in global alloc */
   init_spritex_tag(p,Fscene_tex0[texture+j%2],1);
   p->u0=0;
   p->v0=0;
   p->u1=255<<4;
   p->v1=127<<4;
   p->xy0.x=x<<4;
   p->xy0.y=y<<4;
   p->xy0.z=1;
   p->xy1.x=(x+256)<<4;
   p->xy1.y=(y+96)<<4;
   p->xy1.z=1;
  }
  if(stage==6||stage==7){
   if(stage==6)init_spritex_tag(corner,Fscene_tex0[1],1);else init_spritex_tag(corner,Fscene_tex0[0],1);
   corner->v0=0;
   corner->u1=63<<4;
   corner->v1=63<<4;
   corner->u0=0;
   for(j=0;j<4;j++,bottom++){
    if(stage==6)init_spritex_tag(bottom,Fscene_tex0[0],1);else init_spritex_tag(bottom,Fscene_tex0[1],1);
    bottom->xy1.x=(x+256)<<4;
    bottom->u0=0;
    bottom->v0=0;
    bottom->u1=255<<4;
    bottom->xy0.x=x<<4;
    bottom->v1=127<<4;
    bottom->xy0.y=y<<4;
    x+=256;
    bottom->xy0.z=1;
    bottom->xy1.y=(y+96)<<4;
    bottom->xy1.z=1;
   }
  }
 }
 Fscene_base_ang=base_ang_buff[stage];
 FsOfsx=0;
}
