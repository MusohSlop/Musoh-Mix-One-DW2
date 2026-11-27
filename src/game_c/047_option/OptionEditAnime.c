#define OC_REGION_ONLY
#include "047_option.h"
#include "ee_macros.h"
typedef unsigned long long u64;
typedef struct {char pad[64];float angle;char gap[16];float position;char gap2[116];unsigned char dirty;} Model;
typedef struct {char pad[OC_OFS(0x36ba8)];Model *model;char gap[0x22dc + OC_GROW];u64 button;unsigned state;int unused;unsigned frame;} Option;
extern Option *ocp;
extern void OptionEditAnimeSub(int,int);
extern int Kajyuu(int,int,int,int);

void OptionEditAnime(int frame){
 switch(ocp->button){
 case 8:case 1:case 16:case 64:case 128:case 32:break;
 case 0x1000:OptionEditAnimeSub(frame,0);break;
 case 0x4000:OptionEditAnimeSub(frame,1);break;
 case 0x8000:OptionEditAnimeSub(frame,2);break;
 case 0x2000:OptionEditAnimeSub(frame,3);break;
 case 0x800:OptionEditAnimeSub(frame,7);break;
 case 0x200:OptionEditAnimeSub(frame,6);break;
 case 0x400:OptionEditAnimeSub(frame,5);break;
 case 0x100:OptionEditAnimeSub(frame,4);break;
 }
 switch(ocp->state){
 case 0:ocp->model->position=43.0f;ocp->model->angle=1.57079637f;ocp->model->dirty=0;break;
 case 1:ocp->model->position=(float)Kajyuu(43,16-ocp->frame,36,ocp->frame);ocp->model->angle=(((float)Kajyuu(90,16-ocp->frame,117,ocp->frame)*3.14159265f) / (180.0f));ocp->model->dirty=0;break;
 case 2:ocp->model->position=36.0f;ocp->model->angle=2.05076194f;ocp->model->dirty=0;break;
 case 3:ocp->model->position=(float)Kajyuu(36,16-ocp->frame,43,ocp->frame);ocp->model->angle=(((float)Kajyuu(117,16-ocp->frame,90,ocp->frame)*3.14159265f) / (180.0f));ocp->model->dirty=0;break;
 }
 if(++ocp->frame>16){switch(ocp->state){case 1:ocp->state=2;break;case 3:ocp->state=0;break;}ocp->frame=0;}
}
