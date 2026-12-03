#include "ee_macros.h"
typedef unsigned long long U64;
typedef unsigned int Q __attribute__((mode(TI)));
typedef union Vector { Q value; float component[4]; } Vector;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a vu1-part-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20, the callbacks at 0xb68/0xb70 on x86-64 */
typedef struct Part {
 unsigned char prefix[0x8];
 void *dw2_next,*dw2_prev;
 char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
 unsigned char dw2_prefix10[0x980];
 float texcoords[4][4];
 unsigned char packet[0x110];
 Vector position;
 unsigned short opacity,age,count,mode;
 float size,speed,life,rate;
 unsigned char gap[8];
 Vector goal;
 unsigned char tail[32];
 int id,state;
 unsigned char gap2[16];
 void (*update)(struct Part *);
 void (*draw)(struct Part *,int);
} Part;
#else
typedef struct Part {
 unsigned char prefix[0x990];
 float texcoords[4][4];
 unsigned char packet[0x110];
 Vector position;
 unsigned short opacity,age,count,mode;
 float size,speed,life,rate;
 unsigned char gap[8];
 Vector goal;
 unsigned char tail[32];
 int id,state;
 unsigned char gap2[16];
 void (*update)(struct Part *);
 void (*draw)(struct Part *,int);
} Part;
#endif
extern Part* getList(int);
extern Part* part_convP[20];
extern void converge_vu1_part_cont(Part*),draw_vu1_part(Part*,int);
extern void set_vu1_part_obj(Part*,const Vector*,U64,unsigned short,unsigned short);
extern void set_vu1_part_data(Part *, float direction[4], float spread, float speed);
void init_converge_vu1_part(const Vector*position,int id,U64 color,unsigned short count,float duration,float size,float rate){
 Vector direction;Part*p=getList(3);if(!p)return;
 set_vu1_part_obj(p,position,color,255,count);
 p->id=id;part_convP[id]=p;p->size=size;p->rate=rate;p->state=0;p->speed=duration;p->life=1.0f/duration;
 p->texcoords[0][0]=0.001953125f;p->texcoords[0][1]=0.001953125f;p->texcoords[0][2]=1.0f;p->texcoords[0][3]=0.0f;
 p->texcoords[1][0]=0.001953125f;p->texcoords[1][1]=0.123046875f;p->texcoords[1][2]=1.0f;p->texcoords[1][3]=0.0f;
 p->texcoords[2][0]=0.123046875f;p->texcoords[2][1]=0.001953125f;p->texcoords[2][2]=1.0f;p->texcoords[2][3]=0.0f;
 p->texcoords[3][0]=0.123046875f;p->texcoords[3][1]=0.123046875f;p->texcoords[3][2]=1.0f;p->texcoords[3][3]=0.0f;
 p->update=converge_vu1_part_cont;p->draw=draw_vu1_part;
 ee_copy16(&p->goal, position);
 /* The radial scatter path derives its direction from random angles. */
 set_vu1_part_data(p, direction.component, 1.100000023841858f, 15.0f);
}
