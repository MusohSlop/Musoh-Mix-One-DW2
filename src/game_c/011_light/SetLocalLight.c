#include "011_light.h"
typedef struct LocalLight {float pos[4],col[4];int active,count;float radius,pad;} LocalLight;
extern LocalLight gLocalLight[1];
void SetLocalLight(float *pos,float *col,int type,float radius)
{
 int i;
 LocalLight *l;
 l=gLocalLight;
 for(i=0;i<1;i++,l++)if(l->count==0)break;
 if(i>=1)l=gLocalLight;
 l->active=type;
 l->count=type;
 l->pos[0]=pos[0];
 l->pos[1]=pos[1];l->pos[2]=pos[2];l->pos[3]=pos[3];
 l->col[0]=col[0];l->col[1]=col[1];l->col[2]=col[2];l->col[3]=col[3];
 l->radius=radius;
}
