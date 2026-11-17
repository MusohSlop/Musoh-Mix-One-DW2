#include "ee_macros.h"
#include "247_libvu0.h"
typedef sceVu0FVECTOR DispVector;
typedef sceVu0FMATRIX DispMatrix;
typedef sceVu0IVECTOR DispFixed;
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
  count=4;src=offsets4;dst=corners;for(i=4;i!=0;i--){sceVu0ApplyMatrix(*dst,scaled,*src);src++;dst++;}
  break;
 case 3:
  count=8;src=offsets8;dst=corners;for(i=8;i!=0;i--){sceVu0ApplyMatrix(*dst,scaled,*src);src++;dst++;}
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
    sceVu0DivVectorXYZ(divided,vertex,vertex[3]);sceVu0FTOI4Vector(fixed,divided);
    {int z=fixed[2];unsigned short y=((unsigned short *)fixed)[2],x=((unsigned short *)fixed)[0];out->positions[0].x=x;out->positions[0].z=z;out->positions[0].y=y;}
    ee_vadd_xyzw(&vertex,&projected2,&corners[j]);
    j++;
    sceVu0DivVectorXYZ(divided,vertex,vertex[3]);sceVu0FTOI4Vector(fixed,divided);
    {int z=fixed[2];unsigned short y=((unsigned short *)fixed)[2],x=((unsigned short *)fixed)[0];out->positions[1].x=x;out->positions[1].z=z;out->positions[1].y=y;}
    ee_vadd_xyzw(&vertex,&projected,&corners[j]);
    sceVu0DivVectorXYZ(divided,vertex,vertex[3]);sceVu0FTOI4Vector(fixed,divided);
    {int z=fixed[2];unsigned short y=((unsigned short *)fixed)[2],x=((unsigned short *)fixed)[0];out->positions[2].x=x;out->positions[2].z=z;out->positions[2].y=y;}
    ee_vadd_xyzw(&vertex,&projected2,&corners[j]);
    j++;
    sceVu0DivVectorXYZ(divided,vertex,vertex[3]);sceVu0FTOI4Vector(fixed,divided);
    written++;
    {int z=fixed[2];unsigned short y=((unsigned short *)fixed)[2],x=((unsigned short *)fixed)[0];out->positions[3].x=x;out->positions[3].z=z;out->positions[3].y=y;}
    out++;
   }
  }
 }
 return written;
}
