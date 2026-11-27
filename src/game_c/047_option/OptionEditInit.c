#define OC_REGION_ONLY
#include "047_option.h"
struct Model405{char pad[64];float rx,ry,rz,rw,x,y,z;char pad2[204-92];unsigned char dirty;};
struct Edit405{unsigned int key;int selected,font;};
struct Option405{char prefix[OC_OFS(0x36ba8)];struct Model405*model;char gap0[OC_OFS(0x38d70)-OC_OFS(0x36bac)];int ended,ticks;char gap1[OC_OFS(0x38dfc + OC_GROW)-OC_OFS(0x38d78)];int text[9],seat;struct Edit405 edit[8];int pad84;long long state88;int state90,state94,state98;char gap2[OC_OFS(0x38ee8 + OC_GROW)-OC_OFS(0x38e9c + OC_GROW)];int abort;char gap3[OC_OFS(0x393ac + OC_GROW)-OC_OFS(0x38eec + OC_GROW)];int active;char gap4[OC_OFS(0x4af14 + OC_GROW)-OC_OFS(0x393b0 + OC_GROW)];int effect[24];};
extern struct Option405*ocp;
extern struct {char pad[256];unsigned int key[32];} gstatus;
extern int cote_key_conv[8],g_bSoftReset;
extern int wait_vsync(void),Kajyuu(int,int,int,int),kSndWrapFlush(int);
extern void OCameraInit(void),OptionAdviceOnOff(int,int,int),OptionAnimeBackElastic(int),OptionAnimeCommandMsg(int),OptionVifTrans(int),OModelPut(void),KPutsVifTrans(void);
static __inline__ int Abort405(void){if(g_bSoftReset)ocp->abort=1;else if(!ocp->abort)goto z;return 1;z:return 0;}
static __inline__ int Key405(unsigned int key){int n=0;switch(key){case 0x8000:n=4;break;case 0x400:n=1;break;case 0x800:n=2;break;case 0x2000:n=6;break;case 0x4000:n=5;break;case 0x1000:n=3;break;case 0x40000:n=7;break;case 0x80000:n=8;break;}return n;}
static __inline__ unsigned int Max406(unsigned int a,unsigned int b){if(a>b)return a;return b;}
void OptionEditInit(int frame){
 unsigned int i,step;int first;
 for(i=0;i<9;i++)ocp->text[i]=OC_NO_TEXT;
 ocp->seat=4;
 for(i=0;i<8;i++){ocp->edit[i].key=Key405(gstatus.key[cote_key_conv[i]]);ocp->edit[i].selected=0;ocp->edit[i].font=OC_NO_TEXT;}
 ocp->state88=0;ocp->state98=0;ocp->state94=0;ocp->state90=0;
 OCameraInit();
 ocp->model->rx=1.5707963705062866f;ocp->model->ry=0;ocp->model->rz=0;
 ocp->model->x=500;ocp->model->y=43;ocp->model->z=-40;ocp->model->dirty=0;
 OptionAdviceOnOff(frame,1,0);
 first=0;
 for(step=0;step<OC_FR(18);step++){
  if(first){frame=wait_vsync();if(Abort405())break;}else first=1;
  OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);ocp->ticks++;OptionVifTrans(frame);
  ocp->model->x=Kajyuu(500,Max406(OC_FR(16),step)-step,48,step);ocp->model->dirty=0;OModelPut();KPutsVifTrans();kSndWrapFlush(1);
 }
 ocp->active=1;
}
