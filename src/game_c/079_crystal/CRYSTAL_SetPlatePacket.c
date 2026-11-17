#include "ee_macros.h"
typedef unsigned long long U64;
typedef struct{unsigned short x,y;int z;unsigned short u,v;unsigned rest;} Vertex165;
typedef struct{char pad0[0x20];U64 clamp;char gap28[0x68];U64 tex;char gap98[0x10];unsigned short u0,v0;unsigned gapac;Vertex165 v[2];} Block165;
typedef struct{char header[16];Block165 first;char gap[0xd0-sizeof(Block165)];Block165 second;char tail[0x1b0-16-0xd0-sizeof(Block165)];} Packet165;
extern float CrystalPlateVert[2][4],CrystalLocalScrMatrixNoRot[4][4];
extern int CrystalPlateZ[3];extern Packet165 CrystalPlatePkt[2][3];
typedef struct{int unknown,mode;char rest[56];} CrystalManager165;
extern CrystalManager165 CrystalManage[3];
extern U64 TitleModeTex0,TitleContTex0;
extern void sceVu0ApplyMatrix(float*,const float*,const float*),sceVu0ScaleVector(float*,const float*,float),sceVu0FTOI4Vector(int*,const float*);
static inline void Coordinates(Block165*p,int v[2][4]){
 p->v[0].x=v[0][0];p->v[0].y=v[0][1];p->v[0].z=v[0][2];p->v[1].x=v[1][0];p->v[1].y=v[1][1];p->v[1].z=v[1][2];
}
void CRYSTAL_SetPlatePacket(int index){
 float transformed[2][4] __attribute__((aligned(16)));int screen[2][4] __attribute__((aligned(16)));
 float *dst=transformed[0];const float*src=CrystalPlateVert[0];int*out=screen[0];int i,mode;Block165*p;Packet165*packet;
 for(i=1;i>=0;i--,out+=4,dst+=4){sceVu0ApplyMatrix(dst,CrystalLocalScrMatrixNoRot[0],src);src+=4;sceVu0ScaleVector(dst,dst,((1.0f) / (dst[3])));sceVu0FTOI4Vector(out,dst);}
 screen[0][2]>>=4;screen[1][2]>>=4;CrystalPlateZ[index]=(screen[0][2]+screen[1][2])/2;
 packet=&CrystalPlatePkt[*(unsigned*)0x70003ffc][index];p=&packet->first;Coordinates(p,screen);
 p=&packet->second;Coordinates(p,screen);
 mode=((CrystalManager165 *)(index * sizeof(CrystalManager165) + (unsigned int)CrystalManage))->mode;
 {int row;U64 texture;if(mode<3){texture=TitleModeTex0;row=mode*48;}else{texture=TitleContTex0;row=(mode-3)*48;}
p->tex=texture;p->clamp=((U64)(row+47)<<34)|0x3fc00aULL|((U64)row<<24);p->v0=row<<4;p->v[0].u=0x1000;p->v[0].v=(row+48)<<4;p->u0=0;}
}
