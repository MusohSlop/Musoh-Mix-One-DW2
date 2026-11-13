#include "011_light.h"
typedef struct LocalLight {float pos[4],col[4];int active,count;float radius,pad;} LocalLight;
extern LocalLight gLocalLight[1];
extern unsigned char gLocalLightColor[7][4];
void SetLocalLightType(float *pos,int kind,int type,float radius)
{
 int i;
 LocalLight *l;
 l=gLocalLight;
 for(i=0;i<1;i++,l++)if(l->count==0)break;
 if(i>=1)l=gLocalLight;
 l->pos[0]=pos[0];l->pos[1]=pos[1];l->pos[2]=pos[2];l->pos[3]=pos[3];
 l->col[0]=gLocalLightColor[kind][0];
 l->col[1]=gLocalLightColor[kind][1];
 l->col[2]=gLocalLightColor[kind][2];
 l->col[3]=gLocalLightColor[kind][3];
 l->count=l->active=type;
 l->radius=radius;
}
