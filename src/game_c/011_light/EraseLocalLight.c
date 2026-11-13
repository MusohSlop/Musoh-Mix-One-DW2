#include "011_light.h"
typedef struct LocalLight {float pos[4],col[4];int active,count;float radius,pad;} LocalLight;
extern LocalLight gLocalLight[1];
void EraseLocalLight(void)
{
 int i;
 for(i=0;i<1;i++){gLocalLight[i].active=0;gLocalLight[i].count=0;}
}
