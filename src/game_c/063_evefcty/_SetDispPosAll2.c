#include "ee_macros.h"
#include "247_libvu0.h"
typedef sceVu0FVECTOR DispVector;
typedef sceVu0FMATRIX DispMatrix;
typedef union DispFixed {
 sceVu0IVECTOR v;
 struct {
  unsigned short x, upper_x, y, upper_y;
  int z, w;
 } xyz;
} DispFixed;
typedef struct DispVertex2 {
 unsigned short x, y;
 int z;
} DispVertex2;
typedef struct DispQuad {
 DispVertex2 positions[4];
} DispQuad;
typedef struct DispPacket2 {
 unsigned char commands[64];
 unsigned long long gif_tag[2];
 DispQuad quads[1024];
} DispPacket2;
extern DispVector _arvObjPos[],_arvObjOldDir[32];
extern int _unDispFlag[64];
extern DispMatrix GsWSMATRIX;
int _SetDispPosAll2(DispPacket2 *packet,int mode){
 DispMatrix world,scaled;
 DispVector dirs[32],corners[8];
 DispVector offsets4[4]={{40,40,40,0},{-40,-40,40,0},{-40,40,-40,0},{40,-40,-40,0}};
 DispVector offsets8[8]={{30,30,30,0},{-30,-30,30,0},{-30,30,-30,0},{30,-30,-30,0},{70,0,0,0},{0,0,70,0},{-70,0,0,0},{0,0,-70,0}};
 DispVector projected,projected2,vertex,divided;
 DispVector minimum={1664,1888,0,96};
 DispVector maximum={2432,2176,0,2048};
 DispFixed fixed;
 int count,written=0,i,j;
 DispVector *position,*src,*dst;
 DispQuad *out;
 sceVu0CopyMatrix(world,GsWSMATRIX);sceVu0CopyMatrix(scaled,world);
 scaled[0][2]*=0.0625f;scaled[1][2]*=0.0625f;scaled[2][2]*=0.0625f;scaled[3][2]*=0.0625f;
 src=_arvObjOldDir;dst=dirs;for(i=31;i>=0;i--,src++,dst++){sceVu0ApplyMatrix(*dst,scaled,*src);}
 switch(mode){
 case 2:
  count=4;for(i=0;i<count;i++)sceVu0ApplyMatrix(corners[i],scaled,offsets4[i]);
  break;
 case 3:
  count=8;for(i=0;i<count;i++)sceVu0ApplyMatrix(corners[i],scaled,offsets8[i]);
  break;
 default:
  return 0;
 }
 out=packet->quads;
 position=_arvObjPos;
 for(i=0;i<512&&written<1024;i++,position++){
  if((_unDispFlag[i>>4]>>(i&31))&1){
   if(sceVu0ClipAll(minimum,maximum,world,position,1))continue;
   sceVu0ApplyMatrix(projected,scaled,*position);
   ee_vadd_xyzw(&projected2,&projected,&dirs[i&31]);
   for(j=0;j<count;){
    ee_vadd_xyzw(&vertex,&projected,&corners[j]);
    sceVu0DivVectorXYZ(divided,vertex,vertex[3]);sceVu0FTOI4Vector(fixed.v,divided);
    {int z=fixed.xyz.z;out->positions[0].x=fixed.xyz.x;out->positions[0].y=fixed.xyz.y;out->positions[0].z=z;}
    ee_vadd_xyzw(&vertex,&projected2,&corners[j]);
    j++;
    sceVu0DivVectorXYZ(divided,vertex,vertex[3]);sceVu0FTOI4Vector(fixed.v,divided);
    {int z=fixed.xyz.z;out->positions[1].x=fixed.xyz.x;out->positions[1].y=fixed.xyz.y;out->positions[1].z=z;}
    ee_vadd_xyzw(&vertex,&projected,&corners[j]);
    sceVu0DivVectorXYZ(divided,vertex,vertex[3]);sceVu0FTOI4Vector(fixed.v,divided);
    {int z=fixed.xyz.z;out->positions[2].x=fixed.xyz.x;out->positions[2].y=fixed.xyz.y;out->positions[2].z=z;}
    ee_vadd_xyzw(&vertex,&projected2,&corners[j]);
    j++;
    sceVu0DivVectorXYZ(divided,vertex,vertex[3]);sceVu0FTOI4Vector(fixed.v,divided);
    written++;
    {int z=fixed.xyz.z;out->positions[3].x=fixed.xyz.x;out->positions[3].y=fixed.xyz.y;out->positions[3].z=z;}
    out++;
   }
  }
 }
 return written;
}
