#include "017_minimap.h"
void set_minimap_group_map(float *origin,float *step)
{
 int i,j;
 MiniFixed xy;
 MiniVector pos;
 MapBuffer *buffer=&map_buff[MM_BUFFER];
 MapSprite *p=buffer->sprite;
 for(i=0;i<16;i++)
  for(j=0;j<16;j++,p++){
   int row=15-j;
   pos.v[0]=origin[0]+i*step[0];
   pos.v[2]=origin[0]+(i+1)*step[0];
   pos.v[3]=pos.v[1]=origin[1]+(row+1)*step[1];
   sceVu0FTOI4Vector(&xy,&pos);
   p->v[0].x=xy.v[0];p->v[0].y=xy.v[1];p->v[1].x=xy.v[2];p->v[1].y=xy.v[3];
   p->v[0].z=0xffff;p->v[1].z=0xffff;
   pos.v[0]=origin[0]+i*step[0];
   pos.v[2]=origin[0]+(i+1)*step[0];
   pos.v[3]=pos.v[1]=origin[1]+row*step[1];
   sceVu0FTOI4Vector(&xy,&pos);
   p->v[2].x=xy.v[0];p->v[2].y=xy.v[1];p->v[3].x=xy.v[2];p->v[3].y=xy.v[3];
   p->texture=(p->texture&0xfff8001fffffffffULL)|((gulClutData[1184]>>6)<<37);
   p->v[2].z=0xffff;p->v[3].z=0xffff;
   MM_ALPHA(p->v[0].rgbaq,mm_data.alpha*80/30);
   MM_ALPHA(p->v[1].rgbaq,mm_data.alpha*80/30);
   MM_ALPHA(p->v[2].rgbaq,mm_data.alpha*80/30);
   MM_ALPHA(p->v[3].rgbaq,mm_data.alpha*80/30);
  }
}
