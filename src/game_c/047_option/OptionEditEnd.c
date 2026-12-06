#define OC_REGION_ONLY
#include "047_option.h"
#ifdef OC_MODEL64
/* PC, 64-bit: the model's motion is in oc_model64 (047_option.h), its coordinate where the 64-bit GsMotion has it;
   the work area keeps the 4 bytes the drawing state's motion pointer took */
struct Model405{char pad[OC_COORD64];float rx,ry,rz,rw,x,y,z;char pad2[OC_DIRTY64-28];unsigned char dirty;};
#define M405_FIELD unsigned int model_unused
#define M405 ((struct Model405 *)OC_MOTION64)
#else
struct Model405{char pad[64];float rx,ry,rz,rw,x,y,z;char pad2[204-92];unsigned char dirty;};
#define M405_FIELD struct Model405*model
#define M405 (ocp->model)
#endif
struct Edit405{unsigned int key;int selected,font;};
struct Option405{char prefix[OC_OFS(0x36ba8)];M405_FIELD;char gap0[OC_OFS(0x38d70)-OC_OFS(0x36bac)];int ended,ticks;char gap1[OC_OFS(0x38dfc + OC_GROW)-OC_OFS(0x38d78)];int text[9],seat;struct Edit405 edit[8];int pad84;long long state88;int state90,state94,state98;char gap2[OC_OFS(0x38ee8 + OC_GROW)-OC_OFS(0x38e9c + OC_GROW)];int abort;char gap3[OC_OFS(0x393ac + OC_GROW)-OC_OFS(0x38eec + OC_GROW)];int active;char gap4[OC_OFS(0x4af14 + OC_GROW)-OC_OFS(0x393ac + OC_GROW)-4];int effect[24];};
extern struct Option405*ocp;
extern struct {char pad[256];unsigned int key[32];} gstatus;
extern int cote_key_conv[8],g_bSoftReset;
extern int wait_vsync(void),Kajyuu(int,int,int,int),kSndWrapFlush(int);
extern void OCameraInit(void),OptionAdviceOnOff(int,int,int),OptionAnimeBackElastic(int),OptionAnimeCommandMsg(int),OptionVifTrans(int),OModelPut(void),KPutsVifTrans(void);
static __inline__ int Abort405(void){if(g_bSoftReset)ocp->abort=1;else if(!ocp->abort)goto z;return 1;z:return 0;}
static __inline__ int Key405(unsigned int key){int n=0;switch(key){case 0x8000:n=4;break;case 0x400:n=1;break;case 0x800:n=2;break;case 0x2000:n=6;break;case 0x4000:n=5;break;case 0x1000:n=3;break;case 0x40000:n=7;break;case 0x80000:n=8;break;}return n;}
static __inline__ unsigned int Max406(unsigned int a,unsigned int b){if(a>b)return a;return b;}
extern void KPutsPlconClear(int),KPutsSeatFlagChg(int,int);
static __inline__ unsigned int Mask408(unsigned int index){unsigned int mask=0;switch(index){case 4:mask=0x8000;break;case 1:mask=0x400;break;case 2:mask=0x800;break;case 6:mask=0x2000;break;case 5:mask=0x4000;break;case 3:mask=0x1000;break;case 7:mask=0x40000;break;case 8:mask=0x80000;break;}return mask;}
static __inline__ void SetKey409(int key,unsigned int index){gstatus.key[key]=Mask408(index);}
void OptionEditEnd(int frame){
 unsigned int i,step;int first;
 for(i=0;i<9;i++){KPutsPlconClear(ocp->text[i]);ocp->text[i]=OC_NO_TEXT;}
 KPutsSeatFlagChg(ocp->seat,0);ocp->seat=4;
 for(i=0;i<8;i++){
  SetKey409(cote_key_conv[i],ocp->edit[i].key);ocp->edit[i].selected=0;
  KPutsPlconClear(ocp->edit[i].font);ocp->edit[i].font=OC_NO_TEXT;
 }
 ocp->state88=0;ocp->state98=0;ocp->state94=0;ocp->state90=0;
 OptionAdviceOnOff(frame,0,65535);ocp->active=0;
 M405->rx=1.5707963705062866f;M405->ry=0;M405->rz=0;
 M405->x=48;M405->y=43;M405->z=-40;M405->dirty=0;
 for(i=16;i<24;i++)ocp->effect[i]=0;
 first=0;
 for(step=0;step<OC_FR(18)+1;step++){
  if(first){frame=wait_vsync();if(Abort405())break;}else first=1;
  OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);ocp->ticks++;OptionVifTrans(frame);
  M405->x=Kajyuu(48,OC_FR(18)-step,500,step);M405->dirty=0;OModelPut();KPutsVifTrans();kSndWrapFlush(1);
 }
}
