typedef unsigned int U;
struct Matrix312{float f[16];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC (64-bit): a cloth texture packet's data word stays 4 bytes, an offset from the packet (SClothTex, slot_D298) */
struct Packet312{DW2_REL32_IN(U,0) data;int qwc;U pad;unsigned short pad2,texture;};
#else
struct Packet312{U*data;int qwc;U pad;unsigned short pad2,texture;};
#endif
struct Prim312{Packet312*packet;U*buffer[2];int qwc,index;};
struct Array312{Prim312*data[4096];int count;Prim312**begin,**end;Prim312**&Begin(){begin=data;return begin;}Prim312**&End(){end=data+count;return end;}};
struct Actor320{char pad[86];unsigned char visible,shadow;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth312{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[86];unsigned char visible,shadow;char pad1[4]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60;Actor320*actor;Array312 prims,alpha;char pad2[0]; void *dw2_p8080[2]; char dw2_pad2_8088[4]; void *dw2_p808c[2]; char dw2_pad2_8094[4]; void *dw2_p8098[2]; char dw2_pad2_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad2_80a4[4];bool world;};
#else
struct Cloth312{char pad[86];unsigned char visible,shadow;char pad1[12];Actor320*actor;Array312 prims,alpha;char pad2[40];bool world;};
#endif
extern "C" void Unit__7CMatrix(Matrix312*),GetLocalToWorldMatrix__C9CClothObjR7CMatrix(Cloth312*,Matrix312*);
extern "C" U*AddChunk__15CTextureManagerPUiii(void*,U*,int,int);
static inline U*Pair312(U*p,U x,U y){p[0]=x;p[1]=y;return p+2;}
extern "C" void sceVu0MulMatrix(Matrix312*,Matrix312*,Matrix312*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
/* PC: the matrix (copied, as it was into the packet), the batch and this frame's
   vertices as scene jobs (port/include/dw2_native.h) */
static U*ShadowPC(Cloth312*s,U*p,Matrix312*shadow,Matrix312*m){
 int index=0;
 for(Prim312**it=s->prims.Begin();it!=s->prims.End();it++){
  if(index<2){p=dw2_scene_mode(p,0);p=dw2_scene_matrix(p,274,s->world?shadow:m,4,1);}
  Prim312*prim=*it;
  p=dw2_scene_batch(p,prim->packet->data,prim->packet->qwc);
  {U n=prim->packet->data[1]&0x7fff;if(!n)n=prim->packet->data[4]&0x7fff;   /* (the cloth's vertex count, as CClothPrim's constructor takes it) */
   p=dw2_scene_stream(p,prim->buffer[prim->index]+1,n*2+1,n*2,DW2_STREAM_V3,1);}   /* this frame's positions and normals to TOP + 2n + 1, then continued */
  index++;
 }
 return p;
}
#endif
extern "C" U*AddChunkShadowPacket__9CClothObjPUiPA3_f(Cloth312*s,U*p,Matrix312*shadow){
 if(!s->visible||!s->shadow)return p;
 if(s->actor&&!s->actor->visible)return p;
 Matrix312 m;Unit__7CMatrix(&m);int index=0;
 if(!s->world){GetLocalToWorldMatrix__C9CClothObjR7CMatrix(s,&m);sceVu0MulMatrix(&m,shadow,&m);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 return ShadowPC(s,p,shadow,&m);
#else
 for(Prim312**it=s->prims.Begin();it!=s->prims.End();it++){
  if(index<2){
   p=Pair312(p,0x10000000,0);bool world=s->world;*p++=0x60018111;*p++=0;
   p=Pair312(p,0x10000004,0);*p++=0;*p++=0x6c048112;
   if(world)*(Matrix312*)p=*shadow;else *(Matrix312*)p=m;p+=16;
  }
  Prim312*prim=*it;Packet312*packet=prim->packet;
  p[0]=0x40000000|packet->qwc;p[1]=(U)packet->data;p[2]=0;p[3]=0;
  U*buffer=prim->buffer[prim->index];int count=prim->qwc;
  p[4]=0x40000000|count;p[5]=(U)buffer;p[6]=0;p[7]=0;p+=8;
  index++;
 }
 return p;
#endif
}
