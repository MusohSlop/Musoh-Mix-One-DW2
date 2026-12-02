#include "frame_parity.h"
#include "ee_macros.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
typedef unsigned int U;
typedef struct __attribute__((aligned(16))) {float x,y,z,w;} Vector;
typedef struct {Vector columns[4];} Matrix;
typedef union {U words[4];float f[4];} Q;
extern unsigned char gVif1Packet[2][32];
extern Matrix GsWSMATRIX;
extern float Fog_inf[6];
extern U fptoui(float);
extern void sceVu0TransMatrix(Matrix*,const Matrix*,const Vector*);
extern void sceVu0MulMatrix(Matrix*,const Matrix*,const Matrix*);
extern void sceVu0RotTransPers(Q*,const Matrix*,const void*,int);
extern void sceVif1PkRef(void*,void*,int,int,int,int);
static __inline__ void draw_shadow_geometry(Vector *position,Q *draw,float xangle,float yangle){
 Matrix matrix;Vector point;int alpha,i;Q *vertex;
 sdk_copy16(&point,position);point.y-=5.0f;point.w=1.0f;
 sdk_identity_matrix(&matrix);
 sdk_rotate_matrix_x_micro(&matrix,&matrix,xangle);
 sdk_rotate_matrix_y_micro(&matrix,&matrix,yangle);
 sceVu0TransMatrix(&matrix,&matrix,&point);
 sceVu0MulMatrix(&matrix,&GsWSMATRIX,&matrix);
 alpha=fptoui(Fog_inf[4]+Fog_inf[5]/matrix.columns[3].w);
 if(alpha>255)alpha=255;else if(alpha<0)alpha=0;
 vertex=draw+3;
 point.x=0;point.y=0;point.z=0;point.w=1;
 sceVu0RotTransPers(vertex,&matrix,&point,0);
 alpha<<=4;
 {float depth=matrix.columns[3].w;vertex->words[3]=alpha;if(depth<200.0f)vertex->words[3]=alpha|0x8000;}
 vertex=draw+4;
 for(i=0;i<9;i++,vertex++){
  float angle,s,c,radius;
  vertex++;
  angle=(float)i*360.0f*0.125f*3.1415927410125732f/180.0f;
  radius=sdk_abs(angle)<1.5707963705062866f?180.0f:100.0f;
  sdk_sincos_micro(angle,&s,&c);
  point.z=radius*s;point.x=c*50.0f;
  sceVu0RotTransPers(vertex,&matrix,&point,0);
  {float depth=matrix.columns[3].w;vertex->words[3]=alpha;if(depth<200.0f)vertex->words[3]=alpha|0x8000;}
 }
}
void DispShadow2(Vector *position,Q *shadow,float xangle,float yangle){
 int frame=DW2_FRAME_PARITY;void *packet=&gVif1Packet[frame];Q *draw=shadow+frame*22;
 draw_shadow_geometry(position,draw,xangle,yangle);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 d2s_ref_shadow(packet,draw);   /* (the shadow as the renderer's draws) */
#else
 sceVif1PkRef(packet,draw,22,0,0,0);
#endif
}
