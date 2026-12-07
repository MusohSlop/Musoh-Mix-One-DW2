#include "frame_parity.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
/* Far-scene GS packets, with native qword/dword/word DMA header views. */
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef union {u128 quad;u64 dword[2];unsigned int code[4];} Header152;
typedef struct {unsigned short x,y;unsigned int z;} XY152;
typedef struct {u64 color;XY152 xy;} Vertex152;
typedef struct {u64 tag[3];Vertex152 vertex[4];u64 end;} Gour152;
typedef struct {u64 tag[5];unsigned short u0,v0;unsigned int p0;XY152 xy0;unsigned short u1,v1;unsigned int p1;XY152 xy1;u64 end;} Sprite152;
typedef struct {Header152 h0;Gour152 sky;Header152 h1;Sprite152 top[4];Header152 h2;Sprite152 corner;Header152 h3;Sprite152 bottom[4];} Scene152;
extern Scene152 Fscenes[2];
extern float Fscene_base_ang,FsOfsx;
extern volatile int gScreenX,gScreenY,gResH,gResV;
extern int Sky_color[4],Sky_bright[4];
extern u64 Fscene_tex0[4];
extern unsigned char gVif1Packet[2][32];
extern struct {char prefix[0x3e91];unsigned char stage;} maindata;
extern void GetViewRot(float*),sceVu0FTOI4Vector(int*,const float*),sceVu0ITOF0Vector(float*,const int*);
extern void *sceVif1PkReserve(void*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the far scene records its draws (below, fs_record); nothing of the packet is handed to the frame's list */
#define PC_LIST_DIRECT(h)
#define PC_LIST_REF(h)
#else
#define PC_LIST_DIRECT(h)
#define PC_LIST_REF(h)
#endif
#define SCE_GS_SET_RGBAQ(r,g,b,a,q) ((u64)(r)|((u64)(g)<<8)|((u64)(b)<<16)|((u64)(a)<<24)|((u64)(q)<<32))
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: a piece of Fscenes as the renderer's draws (port/include/dw2_draw2d.h; docs/pc_port/native/layouts/inline_blocks.md):
   the sky (GR_TAG: PRIM, four RGBAQ and XYZ2) or n sprites (each its own SPTEX_TAG with TEX0_2), after their header */
static void fs_record(void *packet,Header152 *h,int qwc,int n,int gour){
 int k;
 d2_open(h,qwc);
 if(gour){d2_tag(0,0);d2s_gour_words((const d2_u64*)(h+1)+2);d2_tag_end();}
 else for(k=0;k<n;k++){d2_tag(0,0);d2s_sprite_words((const d2_u64*)((Sprite152*)(h+1)+k)+2);d2_tag_end();}
 d2_close(packet);
}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC, a wide picture: the strips are tiled over the columns beside the 640 too (port/src/services.c dw2_pc_wide), more
   of the same panorama as the camera's view is wider, never a tile stretched; drawn in batches of the game's four
   records (fs_record copies their words), and marked so that the renderer does not cut them at the 640 */
extern int dw2_pc_wide(void);
extern void dw2_gpu_wide_mark(const void *at, unsigned int size, int side);
#endif
static __inline__ void SetXY(Sprite152*p,int*v){p->xy0.x=v[0];p->xy0.y=v[1];p->xy0.z=1;p->xy1.x=v[2];p->xy1.y=v[3];p->xy1.z=1;}
/* Inlined body of the established calcOffsetFScene helper. */
static __inline__ void CalcOffset(float *x,float *y){
 float rotation[4];
 float delta;
 GetViewRot(rotation);
 delta=Fscene_base_ang-rotation[0];
 *y=delta*1024.0f*0.31830987334251404f;
 delta=rotation[1]+3.1415927410125732f;
 *x=delta*1024.0f*0.15915493667125702f;
}
void draw_farscene(void){
 float v[4] __attribute__((aligned(16)));
 int fixed[4] __attribute__((aligned(16)));int phase,texture,count,size;float offset,tile,th,horizontal,vertical,shifted,xoff,bottomoff,height,screenx,screeny,width,resv,upper,lower;void*packet;Sprite152*p,*q;Header152*h;unsigned short px,py;
 CalcOffset(&horizontal,&vertical);
 shifted=horizontal+FsOfsx;
 if(shifted>1024.0f)shifted-=1024.0f;
 texture=0;
 screenx=gScreenX;
 tile=256.0f;
 th=96.0f;
 screeny=gScreenY;
 if(vertical>0)return;
 {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  float clipped,pad=(float)dw2_pc_wide();
  int any=0,total;
  height=-vertical;
  width=gResH;
  resv=gResV;
  packet=gVif1Packet[DW2_FRAME_PARITY];
  upper=height+screeny;
  lower=upper-th;
  clipped=lower-100.0f;
  if(clipped>screeny)clipped=screeny;
  xoff=1024.0f-shifted;
  v[0]=lower;
  bottomoff=1024.0f-horizontal;
  v[2]=clipped;
  v[1]=bottomoff*0.00390625f;
  v[3]=xoff*0.00390625f;
  sceVu0FTOI4Vector(fixed,v);
  d2_open_inline();                     /* (the block the frame held: CLAMP_2) */
  d2_tag(0,0);
  d2_ad(9,5);
  d2_tag_end();
  d2_close(packet);
  if(height-th>0){
   Gour152*g=&Fscenes[DW2_FRAME_PARITY].sky;
   g->vertex[2].xy.y=fixed[0];
   g->vertex[3].xy.y=fixed[0];
   g->vertex[0].xy.y=fixed[2];
   g->vertex[1].xy.y=fixed[2];
   g->vertex[0].color=SCE_GS_SET_RGBAQ(Sky_color[0],Sky_color[1],Sky_color[2],0x80,1);
   g->vertex[1].color=SCE_GS_SET_RGBAQ(Sky_color[0],Sky_color[1],Sky_color[2],0x80,1);
   g->vertex[2].color=SCE_GS_SET_RGBAQ(Sky_color[0],Sky_color[1],Sky_color[2],0x80,1);
   g->vertex[3].color=SCE_GS_SET_RGBAQ(Sky_color[0],Sky_color[1],Sky_color[2],0x80,1);
   fs_record(packet,&Fscenes[DW2_FRAME_PARITY].h0,7,0,1);   /* (the sky: recorded with its colours, as the stream read them) */
   any=1;
  }
  fixed[3]>>=4;
  fixed[1]>>=4;
  phase=fixed[3];
  sceVu0ITOF0Vector(v,fixed);
  xoff-=(v[3]+1.0f)*tile;
  bottomoff-=(v[1]+1.0f)*tile;
  while(xoff>-pad){xoff-=tile;phase--;}           /* (a wide picture: from the left column on) */
  while(bottomoff>-pad)bottomoff-=tile;
  if(pad>0)dw2_gpu_wide_mark(&Fscenes[DW2_FRAME_PARITY],sizeof(Scene152),2);
  if(maindata.stage==6||maindata.stage==7){
   offset=0;
   if(maindata.stage==6)offset=40.0f;
   texture=2;
   if(height-offset>0){
    do{
     p=Fscenes[DW2_FRAME_PARITY].bottom;
     count=0;
     for(;count<4 && !(screenx+bottomoff>screenx+width+pad);count++,p++){
      v[0]=bottomoff+screenx;
      v[1]=lower-offset;
      v[2]=(screenx+tile)+bottomoff;
      v[3]=upper-offset;
      sceVu0FTOI4Vector(fixed,v);bottomoff+=tile;SetXY(p,fixed);
      p->tag[4]=SCE_GS_SET_RGBAQ(Sky_bright[0],Sky_bright[1],Sky_bright[2],0x80,1);
     }
     size=count*80;
     fs_record(packet,&Fscenes[DW2_FRAME_PARITY].h3,(size+sizeof(Header152))>>4,count,0);
    }while(count==4 && !(screenx+bottomoff>screenx+width+pad));
    any=1;
   }
   {
    float sun_y;
    offset=500.0f;
    sun_y=height-th+24.0f;
    if(sun_y+32.0f>0 &&sun_y<resv){
     float right=width+pad-offset;                 /* (the sun: seen in the side columns too) */
     if(horizontal<offset+64.0f+pad||horizontal>1024.0f-right){
      q=&Fscenes[DW2_FRAME_PARITY].corner;
      q->tag[4]=SCE_GS_SET_RGBAQ(Sky_bright[0],Sky_bright[1],Sky_bright[2],0x80,1);
      if(horizontal>1024.0f-right)v[0]=screenx+(offset+1024.0f-horizontal);
      else v[0]=screenx+(offset-horizontal);
      v[1]=(screeny+height)-th+24.0f;
      sceVu0FTOI4Vector(fixed,v);
      px=fixed[0];
      py=fixed[1];
      q->xy0.x=px;
      q->xy0.y=py;
      q->xy0.z=1;
      q->xy1.x=px+1024;
      q->xy1.y=py+512;
      q->xy1.z=1;
      fs_record(packet,&Fscenes[DW2_FRAME_PARITY].h2,6,1,0);   /* (the corner: recorded where it is placed) */
      any=1;
     }
    }
   }
  }
  if(maindata.stage!=7){
   total=0;
   do{
    p=Fscenes[DW2_FRAME_PARITY].top;
    count=0;
    for(;count<4 && !(screenx+width+pad<screenx+xoff);count++,p++,total++){
     v[2]=(screenx+tile)+xoff;
     v[1]=(screeny+height)-th;
     v[3]=screeny+height;
     p->tag[2]=Fscene_tex0[texture+((phase+total)&1)];
     v[0]=xoff+screenx;
     xoff+=tile;
     sceVu0FTOI4Vector(fixed,v);
     SetXY(p,fixed);
     p->tag[4]=SCE_GS_SET_RGBAQ(Sky_bright[0],Sky_bright[1],Sky_bright[2],0x80,1);
    }
    size=count*80;
    fs_record(packet,&Fscenes[DW2_FRAME_PARITY].h1,(size+sizeof(Header152))>>4,count,0);
   }while(count==4 && !(screenx+width+pad<screenx+xoff));
   any=1;
  }
 if(any)d2_source_none(packet);
 }
#else
  float clipped;
  height=-vertical;
  width=gResH;
  resv=gResV;
  packet=gVif1Packet[DW2_FRAME_PARITY];
  upper=height+screeny;
  lower=upper-th;
  clipped=lower-100.0f;
  if(clipped>screeny)clipped=screeny;
  xoff=1024.0f-shifted;
  v[0]=lower;
  bottomoff=1024.0f-horizontal;
  v[2]=clipped;
  v[1]=bottomoff*0.00390625f;
  v[3]=xoff*0.00390625f;
  sceVu0FTOI4Vector(fixed,v);
  {
   Header152 *h=sceVif1PkReserve(packet,16);
   h->dword[0]=0;
   h->dword[1]=0;
   h->code[0]=0x10000003;
   h++;
   h->quad=(u128){0};
   h->code[3]=0x50000002;
   h->code[0]=0x11000000;
   h++;
   h->dword[0]=0x1000000000008001ULL;
   h->dword[1]=14;
   h++;
   h->dword[0]=5;
   h->dword[1]=9;
   PC_LIST_DIRECT(h-3);
  }
  if(height-th>0){
   Gour152*g=&Fscenes[DW2_FRAME_PARITY].sky;
   g->vertex[2].xy.y=fixed[0];
   g->vertex[3].xy.y=fixed[0];
   g->vertex[0].xy.y=fixed[2];
   g->vertex[1].xy.y=fixed[2];
   {h=sceVif1PkReserve(packet,4);h->quad=(u128){0};h->code[0]=0x30000000|(7);h->code[1]=(unsigned int)&Fscenes[DW2_FRAME_PARITY].h0;PC_LIST_REF(h);}
   g->vertex[0].color=SCE_GS_SET_RGBAQ(Sky_color[0],Sky_color[1],Sky_color[2],0x80,1);
   g->vertex[1].color=SCE_GS_SET_RGBAQ(Sky_color[0],Sky_color[1],Sky_color[2],0x80,1);
   g->vertex[2].color=SCE_GS_SET_RGBAQ(Sky_color[0],Sky_color[1],Sky_color[2],0x80,1);
   g->vertex[3].color=SCE_GS_SET_RGBAQ(Sky_color[0],Sky_color[1],Sky_color[2],0x80,1);
  }
  fixed[3]>>=4;
  fixed[1]>>=4;
  phase=fixed[3];
  sceVu0ITOF0Vector(v,fixed);
  xoff-=(v[3]+1.0f)*tile;
  bottomoff-=(v[1]+1.0f)*tile;
  if(maindata.stage==6||maindata.stage==7){
   offset=0;
   if(maindata.stage==6)offset=40.0f;
   texture=2;
   if(height-offset>0){
    p=Fscenes[DW2_FRAME_PARITY].bottom;
    count=0;
    for(;count<4 && !(screenx+bottomoff>screenx+width);count++,p++){
     v[0]=bottomoff+screenx;
     v[1]=lower-offset;
     v[2]=(screenx+tile)+bottomoff;
     v[3]=upper-offset;
     sceVu0FTOI4Vector(fixed,v);bottomoff+=tile;SetXY(p,fixed);
     p->tag[4]=SCE_GS_SET_RGBAQ(Sky_bright[0],Sky_bright[1],Sky_bright[2],0x80,1);
    }
    size=count*80;
   Fscenes[DW2_FRAME_PARITY].h3.code[3]=0x50000000|(size/16);
    {h=sceVif1PkReserve(packet,4);h->quad=(u128){0};h->code[0]=0x30000000|((size+sizeof(Header152))>>4);h->code[1]=(unsigned int)&Fscenes[DW2_FRAME_PARITY].h3;PC_LIST_REF(h);}
   }
   {
    float sun_y;
    offset=500.0f;
    sun_y=height-th+24.0f;
    if(sun_y+32.0f>0 &&sun_y<resv){
     float right=width-offset;
     if(horizontal<offset+64.0f||horizontal>1024.0f-right){
      q=&Fscenes[DW2_FRAME_PARITY].corner;
      {h=sceVif1PkReserve(packet,4);h->quad=(u128){0};h->code[0]=0x30000000|(6);h->code[1]=(unsigned int)&Fscenes[DW2_FRAME_PARITY].h2;PC_LIST_REF(h);}
      q->tag[4]=SCE_GS_SET_RGBAQ(Sky_bright[0],Sky_bright[1],Sky_bright[2],0x80,1);
      if(horizontal>1024.0f-right)v[0]=screenx+(offset+1024.0f-horizontal);
      else v[0]=screenx+(offset-horizontal);
      v[1]=(screeny+height)-th+24.0f;
      sceVu0FTOI4Vector(fixed,v);
      px=fixed[0];
      py=fixed[1];
      q->xy0.x=px;
      q->xy0.y=py;
      q->xy0.z=1;
      q->xy1.x=px+1024;
      q->xy1.y=py+512;
      q->xy1.z=1;
     }
    }
   }
  }
  if(maindata.stage!=7){
   p=Fscenes[DW2_FRAME_PARITY].top;
   count=0;
   for(;count<4 && !(screenx+width<screenx+xoff);count++,p++){
    v[2]=(screenx+tile)+xoff;
    v[1]=(screeny+height)-th;
    v[3]=screeny+height;
    p->tag[2]=Fscene_tex0[texture+((phase+count)&1)];
    v[0]=xoff+screenx;
    xoff+=tile;
    sceVu0FTOI4Vector(fixed,v);
    SetXY(p,fixed);
    p->tag[4]=SCE_GS_SET_RGBAQ(Sky_bright[0],Sky_bright[1],Sky_bright[2],0x80,1);
   }
   size=count*80;
   Fscenes[DW2_FRAME_PARITY].h1.code[3]=0x50000000|(size/16);
   {h=sceVif1PkReserve(packet,4);h->quad=(u128){0};h->code[0]=0x30000000|((size+sizeof(Header152))>>4);h->code[1]=(unsigned int)&Fscenes[DW2_FRAME_PARITY].h1;PC_LIST_REF(h);}
  }
 }
#endif
}
