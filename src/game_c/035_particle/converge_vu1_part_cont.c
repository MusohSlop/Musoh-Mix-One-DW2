#include "ee_macros.h"
typedef struct PVector {float v[4];} PVector __attribute__((aligned(16)));
typedef struct Vertex {float pos[4],velocity[4];int color[4];} Vertex;
typedef struct Block {unsigned char p[16];Vertex vertex[4];unsigned char p1[16];} Block;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a vu1-part-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20 on x86-64 */
typedef struct Part {
 unsigned char p[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
 unsigned char dw2_p10[0xb0];Block block[10];unsigned char p1[0x170];
 unsigned short alpha,age,count,mode;
 float size,speed,life,rate;unsigned char gap[8];
 PVector origin;unsigned char tail[32];int id,state;
} Part;
#else
typedef struct Part {
 unsigned char p[0xc0];Block block[10];unsigned char p1[0x170];
 unsigned short alpha,age,count,mode;
 float size,speed,life,rate;unsigned char gap[8];
 PVector origin;unsigned char tail[32];int id,state;
} Part;
#endif
extern Part *part_convP[];
extern void UnlinkList(Part*);
extern void sceVu0Normalize(float*,float*),sceVu0ScaleVector(float*,float*,float);
extern int rand(void),fptosi(float);
void converge_vu1_part_cont(Part *p)
{
 unsigned int i;int j;float alpha;
 if(p->state){
  if(p->age>10){part_convP[p->id]=0;UnlinkList(p);return;}
  if(p->alpha<18)p->alpha=0;else p->alpha-=18;
  p->age++;
 }else p->state=1;
 alpha=p->alpha*0.0008299999753944576f;
 for(i=0;i<p->count;i++){
  float *pos=p->block[i].vertex[0].pos,*velocity=p->block[i].vertex[0].velocity;
  int *color=p->block[i].vertex[0].color;
  for(j=0;j<4;j++,pos+=12,velocity+=12,color+=12){
   PVector delta;float distance;
   ee_vsub_xyzw(&delta,&p->origin,pos);
   distance=ee_vu0_sqrt(delta.v[0]*delta.v[0]+delta.v[1]*delta.v[1]+delta.v[2]*delta.v[2]);
   if(p->rate+p->rate<distance){
    sceVu0Normalize(delta.v,delta.v);
    if(distance<150.0f)sceVu0ScaleVector(velocity,delta.v,p->rate*(3.0f-distance*0.009999999776482582f)*p->speed);
    else sceVu0ScaleVector(velocity,delta.v,p->rate*p->speed);
   }else{
    float a,b,r,c,speed;
    rand();
    a=(float)rand()*6.2831854820251465f*4.656612873077392578125e-10f;
    b=(float)rand()*6.2831854820251465f*4.656612873077392578125e-10f;
    r=(float)rand()*4.656612873077392578125e-10f;
    if(r<0.5f)r+=0.5f;
    r*=1200.0f;
    c=ee_vu0_cos(a);
    speed=p->speed;
    delta.v[0]=r*c*speed;
    delta.v[1]=r*ee_vu0_sin(b)*speed;
    delta.v[2]=r*ee_vu0_sin(a)*speed;
    delta.v[3]=0.0f;
    ee_vadd_xyzw(pos,&delta,pos);
    ee_vsub_xyzw(&delta,&p->origin,pos);
    sceVu0Normalize(delta.v,delta.v);
    sceVu0ScaleVector(velocity,delta.v,p->rate*p->speed);
   }
   pos[0]+=velocity[0]*p->life;pos[1]+=velocity[1]*p->life;pos[2]+=velocity[2]*p->life;
   color[3]=fptosi(alpha*(1200.0f-distance)*0.10000000149011612f);
  }
 }
}
