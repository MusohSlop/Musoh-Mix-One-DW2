#include "region.h"
#if DW2_PAL
#define HP_GRAV 0.12f
#else
#define HP_GRAV 0.1f
#endif
typedef struct Vertex{float pos[4],velocity[4];int color[4];}Vertex;
typedef struct Block{unsigned char p[16];Vertex vertex[4];unsigned char p1[16];}Block;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a vu1-part-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20 on x86-64 */
typedef struct Part{unsigned char p[8];void*dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_p10[0xb0];Block block[10];unsigned char p1[0x170];unsigned short alpha,age,count,p2;float size,speed,life;}Part;
#else
typedef struct Part{unsigned char p[0xc0];Block block[10];unsigned char p1[0x170];unsigned short alpha,age,count,p2;float size,speed,life;}Part;
#endif
extern void UnlinkList(Part*),sceVu0ScaleVector(float*,float*,float);extern int fptosi(float);
void hit_vu1_part_cont(Part*p){unsigned int i;int j;if(p->age>32)UnlinkList(p);if(p->age>16){if(p->alpha<10)p->alpha=0;else p->alpha-=12.5;}p->age++;for(i=0;i<p->count;i++){float*pos=p->block[i].vertex[0].pos,*velocity=p->block[i].vertex[0].velocity;int*color=p->block[i].vertex[0].color;for(j=0;j<4;j++,pos+=12,velocity+=12,color+=12){float alpha;if(p->age>=2)sceVu0ScaleVector(velocity,velocity,0.95f);velocity[1]+=p->speed*HP_GRAV;alpha=p->alpha*0.1f;pos[0]+=velocity[0]*p->life;pos[1]+=velocity[1]*p->life;pos[2]+=velocity[2]*p->life;color[3]=fptosi(alpha);}}}
