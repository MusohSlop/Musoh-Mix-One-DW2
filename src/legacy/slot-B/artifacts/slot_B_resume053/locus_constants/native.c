#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#include "dw2_setprim_rec.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef struct Quad{unsigned int v[4];}Quad;
typedef struct Packet{Quad header[6],data[102];}Packet;
typedef struct Locus{float points[2][3][8],coeff[2][3][4];Packet packet[2];int count;}Locus;
typedef struct Vif{unsigned int p[8];}Vif;
extern float GsWSMATRIX[4][4];extern Vif gVif1Packet[2];extern void sceVu0RotTransPers(Quad*,float(*)[4],float*,int),sceVif1PkRef(Vif*,Packet*,int,int,int,int);
static __inline__ void EmitCurve(Quad*q,float coeff[2][3][4],float w,float step){int i,j,k;float v[4],t;for(i=0;i<17;i++){t=i*step;for(j=0;j<2;j++){q+=2;for(k=0;k<3;k++){float*c=coeff[j][k];v[k]=c[0]*t*t*t+c[1]*t*t+c[2]*t+c[3];}v[3]=w;sceVu0RotTransPers(q,GsWSMATRIX,v,1);q++;}}}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void DrawLocus(Locus*p){Packet*packet;Quad*q;float(*coeff)[3][4];if(!p->count)return;packet=&p->packet[*(unsigned int*)DW2_FRAME_PARITY_ADDR];q=packet->data;coeff=p->coeff;EmitCurve(q,coeff,1.0f,0.0625f);d2s_ref_locus(&gVif1Packet[*(unsigned int*)DW2_FRAME_PARITY_ADDR],packet);}
#else
void DrawLocus(Locus*p){Packet*packet;Quad*q;float(*coeff)[3][4];if(!p->count)return;packet=&p->packet[*(unsigned int*)DW2_FRAME_PARITY_ADDR];q=packet->data;coeff=p->coeff;EmitCurve(q,coeff,1.0f,0.0625f);sceVif1PkRef(&gVif1Packet[*(unsigned int*)DW2_FRAME_PARITY_ADDR],packet,108,0,0,0);}
#endif
