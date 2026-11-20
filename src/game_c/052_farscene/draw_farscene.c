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
#define SCE_GS_SET_RGBAQ(r,g,b,a,q) ((u64)(r)|((u64)(g)<<8)|((u64)(b)<<16)|((u64)(a)<<24)|((u64)(q)<<32))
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
 int fixed[4] __attribute__((aligned(16)));float horizontal,vertical,shifted,xoff,bottomoff,height,screenx,screeny,width,resv,upper,lower,cutoff;int phase,texture,count;void*packet;Sprite152*p;int px,py;
 CalcOffset(&horizontal,&vertical);
 shifted=horizontal+FsOfsx;
 if(shifted>1024.0f)shifted-=1024.0f;
 texture=0;
 screenx=gScreenX;
 screeny=gScreenY;
 if(vertical>0)return;
 {
  float clipped;
  height=-vertical;
  packet=gVif1Packet[*(int*)0x70003ffc];
  resv=gResV;
  upper=height+screeny;
  width=gResH;
  lower=upper-96.0f;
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
   h->dword[1]=0;
   h->dword[0]=0;
   h->code[0]=0x10000003;
   h++;
   h->quad=0;
   h->code[0]=0x11000000;
   h->code[3]=0x50000002;
   h++;
   h->dword[1]=14;
   h->dword[0]=0x1000000000008001ULL;
   h++;
   h->dword[0]=5;
   h->dword[1]=9;
  }
  cutoff=height-96.0f;
  if(cutoff>0){
   Gour152*g=&Fscenes[*(int*)0x70003ffc].sky;
   g->vertex[2].xy.y=fixed[0];
   g->vertex[3].xy.y=fixed[0];
   g->vertex[0].xy.y=fixed[2];
   g->vertex[1].xy.y=fixed[2];
   {Header152 *reference=sceVif1PkReserve(packet,4);reference->quad=0;reference->code[0]=0x30000000|(7);reference->code[1]=(unsigned int)&Fscenes[*(int*)0x70003ffc].h0;}
   g->vertex[0].color=SCE_GS_SET_RGBAQ(Sky_color[0],Sky_color[1],Sky_color[2],0x80,1);
   g->vertex[1].color=SCE_GS_SET_RGBAQ(Sky_color[0],Sky_color[1],Sky_color[2],0x80,1);
   g->vertex[2].color=SCE_GS_SET_RGBAQ(Sky_color[0],Sky_color[1],Sky_color[2],0x80,1);
   g->vertex[3].color=SCE_GS_SET_RGBAQ(Sky_color[0],Sky_color[1],Sky_color[2],0x80,1);
  }
  fixed[3]>>=4;
  fixed[1]>>=4;
  phase=fixed[3];
  sceVu0ITOF0Vector(v,fixed);
  xoff-=(v[3]+1.0f)*256.0f;
  bottomoff-=(v[1]+1.0f)*256.0f;
  if(maindata.stage==6||maindata.stage==7){
   float offset=0;
   if(maindata.stage==6)offset=40.0f;
   texture=2;
   if(height-offset>0){
    p=Fscenes[*(int*)0x70003ffc].bottom;
    count=0;
    for(;count<4 && !(screenx+width<screenx+bottomoff);count++,p++){
     v[2]=(screenx+256.0f)+bottomoff;
     v[3]=upper-offset;
     v[0]=screenx+bottomoff;
     v[1]=lower-offset;
     sceVu0FTOI4Vector(fixed,v);bottomoff+=256.0f;SetXY(p,fixed);
     p->tag[4]=SCE_GS_SET_RGBAQ(Sky_bright[0],Sky_bright[1],Sky_bright[2],0x80,1);
    }
    Fscenes[*(int*)0x70003ffc].h3.code[3]=0x50000000|((count*80)>>4);
    {Header152 *reference=sceVif1PkReserve(packet,4);reference->quad=0;reference->code[0]=0x30000000|((count*80+sizeof(Header152))>>4);reference->code[1]=(unsigned int)&Fscenes[*(int*)0x70003ffc].h3;}
   }
   {
    float sun_y=cutoff+24.0f;
    if(sun_y+32.0f>0 &&sun_y<resv){
     float right=width-500.0f;
     if(horizontal<564.0f||horizontal>1024.0f-right){
      p=&Fscenes[*(int*)0x70003ffc].corner;
      {Header152 *reference=sceVif1PkReserve(packet,4);reference->quad=0;reference->code[0]=0x30000000|(6);reference->code[1]=(unsigned int)&Fscenes[*(int*)0x70003ffc].h2;}
      p->tag[4]=SCE_GS_SET_RGBAQ(Sky_bright[0],Sky_bright[1],Sky_bright[2],0x80,1);
      v[1]=(screeny+height)-96.0f+24.0f;
      v[0]=screenx+(horizontal>1024.0f-right?1524.0f-horizontal:500.0f-horizontal);
      sceVu0FTOI4Vector(fixed,v);
      px=fixed[0];
      py=fixed[1];
      p->xy0.x=px;
      p->xy0.y=py;
      p->xy0.z=1;
      p->xy1.x=px+1024;
      p->xy1.y=py+512;
      p->xy1.z=1;
     }
    }
   }
  }
  if(maindata.stage!=7){
   p=Fscenes[*(int*)0x70003ffc].top;
   count=0;
   for(;count<4 && !(screenx+width<screenx+xoff);count++,p++){
    v[2]=(screenx+256.0f)+xoff;
    v[1]=(screeny+height)-96.0f;
    v[3]=screeny+height;
    p->tag[2]=Fscene_tex0[texture+((phase+count)&1)];
    v[0]=screenx+xoff;
    xoff+=256.0f;
    sceVu0FTOI4Vector(fixed,v);
    SetXY(p,fixed);
    p->tag[4]=SCE_GS_SET_RGBAQ(Sky_bright[0],Sky_bright[1],Sky_bright[2],0x80,1);
   }
   Fscenes[*(int*)0x70003ffc].h1.code[3]=0x50000000|((count*80)>>4);
   {Header152 *reference=sceVif1PkReserve(packet,4);reference->quad=0;reference->code[0]=0x30000000|((count*80+sizeof(Header152))>>4);reference->code[1]=(unsigned int)&Fscenes[*(int*)0x70003ffc].h1;}
  }
 }
}
