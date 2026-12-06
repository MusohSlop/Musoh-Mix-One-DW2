#define OC_REGION_ONLY
#include "047_option.h"
#include "ee_macros.h"
typedef unsigned long long u64;
#ifdef OC_MODEL64
/* PC, 64-bit: the model's motion is in oc_model64 (047_option.h), its coordinate where the 64-bit GsMotion has it;
   the work area keeps the 4 bytes the drawing state's motion pointer took */
typedef struct {char pad[OC_COORD64];float angle;char gap[16];float position;char gap2[OC_DIRTY64-24];unsigned char dirty;} Model;
typedef struct {char pad[OC_OFS(0x36ba8)];unsigned int model_unused;char gap[0x22dc + OC_GROW];u64 button;unsigned state;int unused;unsigned frame;} Option;
#define OEA_MODEL ((Model *)OC_MOTION64)
#else
typedef struct {char pad[64];float angle;char gap[16];float position;char gap2[116];unsigned char dirty;} Model;
typedef struct {char pad[OC_OFS(0x36ba8)];Model *model;char gap[0x22dc + OC_GROW];u64 button;unsigned state;int unused;unsigned frame;} Option;
#define OEA_MODEL (ocp->model)
#endif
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
 case 0:OEA_MODEL->position=43.0f;OEA_MODEL->angle=1.57079637f;OEA_MODEL->dirty=0;break;
 case 1:OEA_MODEL->position=(float)Kajyuu(43,16-ocp->frame,36,ocp->frame);OEA_MODEL->angle=(((float)Kajyuu(90,16-ocp->frame,117,ocp->frame)*3.14159265f) / (180.0f));OEA_MODEL->dirty=0;break;
 case 2:OEA_MODEL->position=36.0f;OEA_MODEL->angle=2.05076194f;OEA_MODEL->dirty=0;break;
 case 3:OEA_MODEL->position=(float)Kajyuu(36,16-ocp->frame,43,ocp->frame);OEA_MODEL->angle=(((float)Kajyuu(117,16-ocp->frame,90,ocp->frame)*3.14159265f) / (180.0f));OEA_MODEL->dirty=0;break;
 }
 if(++ocp->frame>16){switch(ocp->state){case 1:ocp->state=2;break;case 3:ocp->state=0;break;}ocp->frame=0;}
}
