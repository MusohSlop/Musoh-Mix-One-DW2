#include "ee_macros.h"
typedef struct DispVector {float v[4];} DispVector __attribute__((aligned(16)));
typedef struct DispMatrix {float m[4][4];} DispMatrix __attribute__((aligned(16)));
typedef union DispFixed {int v[4];unsigned short h[8];} DispFixed __attribute__((aligned(16)));
typedef struct DispVertex2 {unsigned short x,y;int z;} DispVertex2;
typedef struct DispPacket2 {unsigned char prefix[0x50];DispVertex2 vertices[1];} DispPacket2;
extern DispVector _arvObjPos[512],_arvObjOldDir[32];extern int _unDispFlag[32];extern DispMatrix GsWSMATRIX;
extern void sceVu0CopyMatrix(DispMatrix*,const DispMatrix*),sceVu0ApplyMatrix(DispVector*,const DispMatrix*,const DispVector*),sceVu0DivVectorXYZ(DispVector*,const DispVector*,float),sceVu0FTOI4Vector(DispFixed*,const DispVector*);
extern int sceVu0ClipAll(const DispVector*,const DispVector*,const DispMatrix*,const DispVector*,int);
int _SetDispPosAll2(DispPacket2 *packet,int mode){
 DispMatrix world,scaled;
 DispVector dirs[32],corners[8];
 DispVector offsets4[4]={{{40,40,40,0}},{{-40,-40,40,0}},{{-40,40,-40,0}},{{40,-40,-40,0}}};
 DispVector offsets8[8]={{{30,30,30,0}},{{-30,-30,30,0}},{{-30,30,-30,0}},{{30,-30,-30,0}},{{70,0,0,0}},{{0,0,70,0}},{{-70,0,0,0}},{{0,0,-70,0}}};
 DispVector projected,projected2,vertex,divided;
 DispVector minimum={{1664,1888,0,96}};
 DispVector maximum={{2432,2176,0,2048}};
 DispFixed fixed;
 int written=0,count,i,j;
 DispVector *position,*src,*dst,*c;
 DispVertex2 *out;
 sceVu0CopyMatrix(&world,&GsWSMATRIX);sceVu0CopyMatrix(&scaled,&world);
 scaled.m[0][2]*=0.0625f;scaled.m[1][2]*=0.0625f;scaled.m[2][2]*=0.0625f;scaled.m[3][2]*=0.0625f;
 src=_arvObjOldDir;dst=dirs;for(i=31;i>=0;i--){sceVu0ApplyMatrix(dst,&scaled,src);src++;dst++;}
 switch(mode){
 case 2:
  count=4;src=offsets4;dst=corners;for(i=4;i!=0;i--){sceVu0ApplyMatrix(dst,&scaled,src);src++;dst++;}
  break;
 case 3:
  count=8;src=offsets8;dst=corners;for(i=8;i!=0;i--){sceVu0ApplyMatrix(dst,&scaled,src);src++;dst++;}
  break;
 default:
  return 0;
 }
 out=packet->vertices;
 position=_arvObjPos;
 for(i=0;i<512&&written<1024;i++,position++){
  if((_unDispFlag[i>>4]>>(i&31))&1){
   if(sceVu0ClipAll(&minimum,&maximum,&world,position,1))continue;
   sceVu0ApplyMatrix(&projected,&scaled,position);
   ee_vadd_xyzw(&projected2,&projected,&dirs[i&31]);
   c=corners;
   for(j=0;j<count;){
    ee_vadd_xyzw(&vertex,&projected,c);
    sceVu0DivVectorXYZ(&divided,&vertex,vertex.v[3]);sceVu0FTOI4Vector(&fixed,&divided);
    out[0].x=fixed.h[0];out[0].z=fixed.v[2];out[0].y=fixed.h[2];
    ee_vadd_xyzw(&vertex,&projected2,c);
    j++;c++;
    sceVu0DivVectorXYZ(&divided,&vertex,vertex.v[3]);sceVu0FTOI4Vector(&fixed,&divided);
    out[1].x=fixed.h[0];out[1].z=fixed.v[2];out[1].y=fixed.h[2];
    ee_vadd_xyzw(&vertex,&projected,c);
    sceVu0DivVectorXYZ(&divided,&vertex,vertex.v[3]);sceVu0FTOI4Vector(&fixed,&divided);
    out[2].x=fixed.h[0];out[2].z=fixed.v[2];out[2].y=fixed.h[2];
    ee_vadd_xyzw(&vertex,&projected2,c);
    j++;c++;
    sceVu0DivVectorXYZ(&divided,&vertex,vertex.v[3]);sceVu0FTOI4Vector(&fixed,&divided);
    written++;
    out[3].x=fixed.h[0];out[3].z=fixed.v[2];out[3].y=fixed.h[2];
    out+=4;
   }
  }
 }
 return written;
}
