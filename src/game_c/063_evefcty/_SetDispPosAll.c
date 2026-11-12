#include "ee_macros.h"
typedef struct DispVector {float v[4];} DispVector __attribute__((aligned(16)));
typedef struct DispMatrix {float m[4][4];} DispMatrix __attribute__((aligned(16)));
typedef union DispFixed {int v[4];unsigned short h[8];} DispFixed __attribute__((aligned(16)));
typedef struct DispVertex {unsigned char prefix[8];unsigned short u,v;unsigned char gapc[12];unsigned short x,y;int z;} DispVertex;
typedef struct DispPacket {unsigned char prefix[0x50];DispVertex vertices[1024];} DispPacket;
extern DispVector _arvObjPos[512];extern int _unDispFlag[32];extern DispMatrix GsWSMATRIX;
extern void sceVu0CopyMatrix(DispMatrix*,const DispMatrix*),sceVu0ApplyMatrix(DispVector*,const DispMatrix*,const DispVector*),sceVu0DivVector(DispVector*,const DispVector*,float),sceVu0FTOI4Vector(DispFixed*,const DispVector*);
extern int sceVu0ClipAll(const DispVector*,const DispVector*,const DispMatrix*,const DispVector*,int);
int _SetDispPosAll(DispPacket *packet,float width){
 DispMatrix world,scaled;
 DispVector projected,vertex,divided;
 DispVector minimum={{1660,1902,0,96}};
 DispVector maximum={{2428,2190,0,2048}};
 DispVector corners[4],offsets[4]={{{40,40,40,0}},{{-40,-40,40,0}},{{-40,40,-40,0}},{{40,-40,-40,0}}};
 DispFixed fixed;
 int written=0,i,j;
 DispVector *position;
 DispVertex *out;
 sceVu0CopyMatrix(&world,&GsWSMATRIX);sceVu0CopyMatrix(&scaled,&world);
 scaled.m[0][2]*=0.0625f;scaled.m[1][2]*=0.0625f;scaled.m[2][2]*=0.0625f;scaled.m[3][2]*=0.0625f;
 {DispVector *src=offsets,*dst=corners;for(i=3;i>=0;i--,dst++){sceVu0ApplyMatrix(dst,&scaled,src);src++;}}
 position=_arvObjPos;out=packet->vertices;
 for(i=0;i<512&&written<1024;i++,position++){
  if((_unDispFlag[i>>4]>>(i&31))&1){
   if(sceVu0ClipAll(&minimum,&maximum,&world,position,1))continue;
   sceVu0ApplyMatrix(&projected,&scaled,position);
   for(j=0;j<4;j++){
    float divisor;
    ee_vadd_xyzw(&vertex,&projected,&corners[j]);
    divisor=vertex.v[3];vertex.v[3]=width;
    sceVu0DivVector(&divided,&vertex,divisor);
    sceVu0FTOI4Vector(&fixed,&divided);
    out->y=fixed.h[2]+(fixed.v[3]>>1);out->z=fixed.v[2];out->x=fixed.h[0]+fixed.h[6];
    out->u=fixed.h[0];out->v=fixed.h[2];out++;written++;
   }
  }
 }
 return written;
}
