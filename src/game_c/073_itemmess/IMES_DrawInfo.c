#include "frame_parity.h"
#include "ee_macros.h"
#include "069_setprim.h"
typedef unsigned long long u64;
typedef union IVec { int i[4]; unsigned short h[8]; } IVec;
typedef float FVec[4] __attribute__((aligned(16)));
typedef float FMat[4][4] __attribute__((aligned(16)));
typedef struct ImesInfo {
 int active, type, timer;
 void *owner;
 FVec pos;
} ImesInfo;
typedef struct ImesTex {int u,v,w,h;} ImesTex;
/* Pair each GS sprite with its padding to the next VIF quadword. */
typedef struct ImesQuad {
 GsprmSprtPacket gs;
 u64 padding;
} ImesQuad;

typedef struct ImesPkt {
 unsigned int vif[4];
 ImesQuad quad[4];
} ImesPkt;
typedef struct VifPacket {unsigned char data[32];} VifPacket;
extern ImesInfo IMES_InfoMan[3];
extern ImesPkt IMES_InfoPkt[2][3];
extern FVec IMES_InfoVert[8];
extern int IMES_DispTable[24][4];
extern ImesTex IMES_Tex[28];
extern FVec GSPRM_ClipMinv,GSPRM_ClipMaxv;
extern FMat GsWSMATRIX;
extern struct {unsigned char pad[16];float a,b;} Fog_inf;
extern VifPacket gVif1Packet[2];
extern void GetViewRot(float *),sceVu0TransMatrix(FMat,FMat,float *),sceVu0MulMatrix(FMat,FMat,FMat);
extern void sceVu0ApplyMatrix(float *,FMat,float *),sceVu0ScaleVector(float *,float *,float),sceVu0FTOI4Vector(int *,float *);
extern int sceVu0ClipAll(float *,float *,FMat,float *,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_wide_clip.h"
#endif
extern void sceVif1PkRef(VifPacket *,void *,int,int,int,int);
#define FRAME (DW2_FRAME_PARITY)
static __inline__ float project_fog_vertex(int *iv, FMat world, float *position)
{
 FVec v;
 float q;
 sceVu0ApplyMatrix(v,world,position);
 q=1.0f/v[3];
 sceVu0ScaleVector(v,v,q);
 v[3]=Fog_inf.a+Fog_inf.b*q;
 if(v[3]>255.0f)v[3]=255.0f;
 else if(v[3]<0.0f)v[3]=0.0f;
 v[2]*=0.0625f;v[3]*=0.0625f;
 sceVu0FTOI4Vector(iv,v);
 return q;
}

static __inline__ void sprite_position(GsprmSprtPacket *p, unsigned short x0, unsigned short y0,
                                      unsigned short x1, unsigned short y1, unsigned int z)
{
 p->xyz0.x = x0;
 p->xyz0.y = y0;
 p->xyz0.z = z;
 p->xyz1.x = x1;
 p->xyz1.y = y1;
 p->xyz1.z = z;
}
static __inline__ void sprite_texture(GsprmSprtPacket *p, IVec *a, IVec *b)
{
 u64 clamp=10|((u64)a->i[0]<<4)|((u64)(b->i[0]-1)<<14)|((u64)a->i[1]<<24)|((u64)(b->i[1]-1)<<34);
 p->uv0.u = a->h[0] << 4;
 p->uv0.v = a->h[2] << 4;
 p->uv1.u = b->h[0] << 4;
 p->uv1.v = b->h[2] << 4;
 p->env.clamp.data = clamp;
}

void IMES_DrawInfo(void)
{
 FVec rot,view;
 IVec iv0 __attribute__((aligned(16)));
 IVec iv1 __attribute__((aligned(16)));
 FMat rotm,trans,world;
 float w[2];
 float ofs[2];
 int col[2];
 float hw,x1,x2,rx,ry;
 int i,j,t;
 ImesInfo *m;
 ImesPkt *pkt;
 GsprmSprtPacket *qd;
 ImesTex *tex;
 GetViewRot(view);
 rx=view[0];
 rot[0]=rx;
 ry=view[1];
 rot[3]=1.0f;
 rot[1]=ry;
 rot[2]=0;
 ee_unit_matrix(rotm);
 ee_vu0_rot_matrix_z(rotm,rotm,rot[2]);
 ee_vu0_rot_matrix_x(rotm,rotm,rx);
 ee_vu0_rot_matrix_y(rotm,rotm,ry);
 for(i=0;i<3;i++){
  m=&IMES_InfoMan[i];
  pkt=&IMES_InfoPkt[FRAME][i];
  if(m->active==0)continue;
  if (m->timer > 64)
   ofs[0] = (96 - m->timer) * 2;
  else
   ofs[0] = 64.0f;
  t = m->timer;
  if(t>56)ofs[1]=(88-t)*2;else ofs[1]=64.0f;
  if(t<16){col[0]=col[1]=t*8;}
  else if(t>=89){col[1]=0;col[0]=128;}
  else{col[1]=128;col[0]=128;}
  view[0]=m->pos[0];
  view[1]=m->pos[1];
  view[2]=m->pos[2];
  view[3]=m->pos[3];
  sceVu0TransMatrix(trans,rotm,view);
  sceVu0MulMatrix(world,GsWSMATRIX,trans);
  hw=((float)IMES_Tex[IMES_DispTable[m->type][0]].w+(float)IMES_Tex[IMES_DispTable[m->type][1]].w)*0.5f;
  x1=-hw+(float)IMES_Tex[IMES_DispTable[m->type][0]].w;
  IMES_InfoVert[0][0]=-hw;
  IMES_InfoVert[1][0]=x1;
  IMES_InfoVert[0][1]=0.0f-ofs[0];
  IMES_InfoVert[1][1]=16.0f-ofs[0];
  w[0]=IMES_Tex[IMES_DispTable[m->type][2]].w;
  w[1]=IMES_Tex[IMES_DispTable[m->type][3]].w;
  IMES_InfoVert[2][1]=0.0f-ofs[0];
  IMES_InfoVert[2][0]=x1;
  IMES_InfoVert[7][0]=hw;
  x2=hw-w[1];
  IMES_InfoVert[6][0]=x2;
  IMES_InfoVert[5][0]=x2;
  IMES_InfoVert[4][1]=16.0f-ofs[1];
  IMES_InfoVert[5][1]=32.0f-ofs[1];
  IMES_InfoVert[3][1]=16.0f-ofs[0];
  IMES_InfoVert[3][0]=hw;
  IMES_InfoVert[6][1]=16.0f-ofs[1];
  IMES_InfoVert[7][1]=32.0f-ofs[1];
  IMES_InfoVert[4][0]=x2-w[0];
  if(sceVu0ClipAll(GSPRM_ClipMinv,GSPRM_ClipMaxv,world,IMES_InfoVert[0],2))continue;
  for(j=0;j<4;j++){
   qd=&pkt->quad[j].gs;
   project_fog_vertex((int *)&iv0,world,IMES_InfoVert[j*2]);
   project_fog_vertex((int *)&iv1,world,IMES_InfoVert[j*2+1]);
   sprite_position(qd,iv0.h[0],iv0.h[2],iv1.h[0],iv1.h[2],iv0.i[2]);
   tex=&IMES_Tex[IMES_DispTable[m->type][j]];
   iv0.i[0]=tex->u;
   iv0.i[1]=tex->v;
   iv1.i[0]=iv0.i[0]+tex->w;
   iv1.i[1]=iv0.i[1]+tex->h;
   sprite_texture(qd,&iv0,&iv1);
   qd->rgbaq=((u64)col[j/2]<<24)|0x100808080ULL;
  }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  {  /* the pop-up as the renderer's draws: four sprites */
   int k;
   d2_open(pkt,0x35);
   for(k=0;k<4;k++)d2s_sprite(&pkt->quad[k].gs);
   d2_close(&gVif1Packet[FRAME]);
  }
#else
  sceVif1PkRef(&gVif1Packet[FRAME],pkt,0x35,0,0,0);
#endif
 }
}
