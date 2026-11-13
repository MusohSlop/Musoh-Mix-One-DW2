#include "ee_macros.h"
typedef unsigned long long u64;
typedef float FVec[4] __attribute__((aligned(16)));
typedef float FMat[4][4] __attribute__((aligned(16)));
typedef struct ImesInfo {int active,type,timer,pad;FVec pos;} ImesInfo;
typedef struct ImesTex {int u,v,w,h;} ImesTex;
typedef struct ImesQuad {
 unsigned char pad0[0x20];u64 tex0;unsigned char pad28[0x78];
 u64 rgbaq;unsigned short u0,v0;int pada4;unsigned short x0,y0;int z0;unsigned short u1,v1;int padbc;unsigned short x1,y1;int z1;
 unsigned char padc8[8];
} ImesQuad;
typedef struct ImesPkt {unsigned char head[0x10];ImesQuad quad[4];} ImesPkt;
typedef struct VifPacket {unsigned char data[32];} VifPacket;
extern ImesInfo IMES_InfoMan[3];
extern ImesPkt IMES_InfoPkt[2][3];
extern FVec IMES_InfoVert[8];
extern int IMES_DispTable[][4];
extern ImesTex IMES_Tex[];
extern FVec GSPRM_ClipMinv,GSPRM_ClipMaxv;
extern FMat GsWSMATRIX;
extern struct {unsigned char pad[16];float a,b;} Fog_inf;
extern VifPacket gVif1Packet[2];
extern void GetViewRot(float *),sceVu0TransMatrix(FMat,FMat,float *),sceVu0MulMatrix(FMat,FMat,FMat);
extern void sceVu0ApplyMatrix(float *,FMat,float *),sceVu0ScaleVector(float *,float *,float),sceVu0FTOI4Vector(int *,float *);
extern int sceVu0ClipAll(float *,float *,FMat,float *,int);
extern void sceVif1PkRef(VifPacket *,void *,int,int,int,int);
#define FRAME (*(int *)0x70003ffc)
void IMES_DrawInfo(void)
{
 FVec rot,view;
 int iv0[4] __attribute__((aligned(16)));
 int iv1[4] __attribute__((aligned(16)));
 FMat rotm,trans,world;
 float w[2];
 float ofs[2];
 int col[2];
 FVec v;
 float q,f,hw,x1,x2,rx,ry;
 int i,j,t;
 ImesInfo *m;
 ImesPkt *pkt;
 ImesQuad *qd;
 ImesTex *tex;
 int *d;
 GetViewRot(view);
 rx=view[0];ry=view[1];
 rot[0]=rx;rot[3]=1.0f;rot[1]=ry;rot[2]=0;
 ee_unit_matrix(rotm);
 ee_vu0_rot_matrix_z(rotm,rotm,rot[2]);
 ee_vu0_rot_matrix_x(rotm,rotm,rx);
 ee_vu0_rot_matrix_y(rotm,rotm,ry);
 for(i=0;i<3;i++){
  m=&IMES_InfoMan[i];
  pkt=&IMES_InfoPkt[FRAME][i];
  if(m->active==0)continue;
  t=m->timer;
  if(t>64)ofs[0]=(96-t)*2;else ofs[0]=64.0f;
  if(t>56)ofs[1]=(88-t)*2;else ofs[1]=64.0f;
  if(t<16){col[0]=t*8;col[1]=t*8;}
  else if(t<89){col[1]=128;col[0]=128;}
  else{col[1]=0;col[0]=128;}
  view[0]=m->pos[0];view[1]=m->pos[1];view[2]=m->pos[2];view[3]=m->pos[3];
  sceVu0TransMatrix(trans,rotm,view);
  sceVu0MulMatrix(world,GsWSMATRIX,trans);
  w[0]=IMES_Tex[IMES_DispTable[m->type][2]].w;
  w[1]=IMES_Tex[IMES_DispTable[m->type][3]].w;
  hw=((float)IMES_Tex[IMES_DispTable[m->type][0]].w+(float)IMES_Tex[IMES_DispTable[m->type][1]].w)*0.5f;
  x1=-hw+(float)IMES_Tex[IMES_DispTable[m->type][0]].w;
  x2=hw-w[1];
  IMES_InfoVert[0][0]=-hw;IMES_InfoVert[0][1]=0.0f-ofs[0];
  IMES_InfoVert[1][0]=x1;IMES_InfoVert[1][1]=16.0f-ofs[0];
  IMES_InfoVert[2][0]=x1;IMES_InfoVert[2][1]=0.0f-ofs[0];
  IMES_InfoVert[3][0]=hw;IMES_InfoVert[3][1]=16.0f-ofs[0];
  IMES_InfoVert[4][0]=x2-w[0];IMES_InfoVert[4][1]=16.0f-ofs[1];
  IMES_InfoVert[5][0]=x2;IMES_InfoVert[5][1]=32.0f-ofs[1];
  IMES_InfoVert[6][0]=x2;IMES_InfoVert[6][1]=16.0f-ofs[1];
  IMES_InfoVert[7][0]=hw;IMES_InfoVert[7][1]=32.0f-ofs[1];
  if(sceVu0ClipAll(GSPRM_ClipMinv,GSPRM_ClipMaxv,world,IMES_InfoVert[0],2))continue;
  for(j=0;j<4;j++){
   qd=&pkt->quad[j];
   sceVu0ApplyMatrix(v,world,IMES_InfoVert[j*2]);
   q=1.0f/v[3];
   sceVu0ScaleVector(v,v,q);
   f=Fog_inf.a+Fog_inf.b*q;
   v[3]=f;
   if(f>255.0f)v[3]=255.0f;else if(f<0.0f)v[3]=0.0f;
   v[2]*=0.0625f;v[3]*=0.0625f;
   sceVu0FTOI4Vector(iv0,v);
   sceVu0ApplyMatrix(v,world,IMES_InfoVert[j*2+1]);
   q=1.0f/v[3];
   sceVu0ScaleVector(v,v,q);
   f=Fog_inf.a+Fog_inf.b*q;
   v[3]=f;
   if(f>255.0f)v[3]=255.0f;else if(f<0.0f)v[3]=0.0f;
   v[2]*=0.0625f;v[3]*=0.0625f;
   sceVu0FTOI4Vector(iv1,v);
   qd->x0=iv0[0];qd->y0=iv0[1];qd->x1=iv1[0];qd->y1=iv1[1];qd->z1=iv0[2];
   tex=&IMES_Tex[IMES_DispTable[m->type][j]];
   iv0[0]=tex->u;iv0[1]=tex->v;
   iv1[0]=iv0[0]+tex->w;iv1[1]=iv0[1]+tex->h;
   qd->u0=(unsigned short)iv0[0]<<4;qd->v0=(unsigned short)iv0[1]<<4;qd->u1=(unsigned short)iv1[0]<<4;qd->v1=(unsigned short)iv1[1]<<4;
   qd->tex0=((u64)iv0[0]<<4)|((u64)(iv1[1]-1)<<34)|(((u64)(iv1[0]-1)<<14)|10)|((u64)iv0[1]<<24);
   qd->z0=iv0[2];
   qd->rgbaq=((u64)col[j/2]<<24)|0x100808080ULL;
  }
  sceVif1PkRef(&gVif1Packet[FRAME],pkt,0x35,0,0,0);
 }
}
