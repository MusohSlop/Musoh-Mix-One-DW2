#include "ee_macros.h"
typedef unsigned int U;
typedef unsigned long long U64;
typedef unsigned int Q __attribute__((mode(TI)));
typedef union Vector { Q value; float component[4]; } Vector;
typedef struct VifHeader { U cycle,zero0,zero1,unpack; } VifHeader;
typedef struct Part {
 unsigned char list[0x10];
 U dma[4];
 U64 environmentTag[2];
 U64 primitive,primitiveAddress,color,colorAddress,unknownRegister,unknownAddress;
 U64 texture,textureAddress,alpha,alphaAddress;
 unsigned char alphaEnvironment[0x900];
 VifHeader colorHeader;
 float colorRows[4][4];
 U gifTag[4];
 U pipeline[4];
 VifHeader matrixHeader;
 float matrix[16];
 VifHeader transformHeader;
 float transform[16];
 VifHeader positionHeader;
 float positionData[16];
 Vector position;
 unsigned short opacity,frame,kind,mode;
 float size,speed,life,rate;unsigned char gap[8];Vector origin;unsigned char tail[32];int id,flags;unsigned char gap2[16];void (*update)(struct Part *);void (*draw)(struct Part *,int);
} Part;
extern Part* getList(int);
extern Part* part_convP[20];
extern void converge_vu1_part_cont(Part*),draw_vu1_part(Part*,int);
extern void set_vu1_part_obj(Part*,const Vector*,U64,unsigned short,unsigned short);
extern void set_vu1_part_data(Part*,Vector*,float,float);
void init_converge_vu1_part(const Vector*position,int id,U64 color,unsigned short kind,float duration,float size,float rate){
 Vector scratch;Part*p=getList(3);if(!p)return;
 set_vu1_part_obj(p,position,color,255,kind);
 part_convP[id]=p;p->size=size;p->rate=rate;p->flags=0;p->speed=duration;p->life=1.0f/duration;
 p->colorRows[0][0]=0.001953125f;p->colorRows[0][1]=0.001953125f;p->colorRows[0][2]=1.0f;p->colorRows[0][3]=0.0f;
 p->colorRows[1][0]=0.001953125f;p->colorRows[1][1]=0.123046875f;p->colorRows[1][2]=1.0f;p->colorRows[1][3]=0.0f;
 p->colorRows[2][0]=0.123046875f;p->colorRows[2][1]=0.001953125f;p->colorRows[2][2]=1.0f;p->colorRows[2][3]=0.0f;
 p->colorRows[3][0]=0.123046875f;p->colorRows[3][1]=0.123046875f;p->colorRows[3][2]=1.0f;p->colorRows[3][3]=0.0f;
 p->update=converge_vu1_part_cont;p->draw=draw_vu1_part;p->id=id;
 ee_copy16(&p->origin,position);set_vu1_part_data(p,&scratch,1.100000023841858f,15.0f);
}
