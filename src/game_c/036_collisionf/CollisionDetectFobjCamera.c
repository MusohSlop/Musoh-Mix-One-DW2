#include "ee_macros.h"
typedef float CameraVector[4] __attribute__((aligned(16)));
struct CameraPolygon {void *previous;struct CameraPolygon *next;};
struct CameraFobj {void *previous;struct CameraFobj *next;int id,type;float bounds[8];struct CameraPolygon *polygon;char tail[12];};
struct CameraVertex {void *previous;struct CameraVertex *next;void *data;};
struct CameraCell {struct CameraFobj *object;void *collision[4];struct CameraVertex *vertex;void *line,*uline;};
extern struct CameraCell fieldObj[16][16];
/* Unnamed original .sdata object at offset0x2c8, read as a32-bit step count. */
extern int camera_sample_steps[];
extern int fptosi(float),CheckInFobj(const float*);
extern void sceVu0DivVector(float*,const float*,float);
extern int SearchPoly2(void*,void*,struct CameraPolygon*,void*,const float*,const float*);
int CollisionDetectFobjCamera(void *out0,void *out1,const float *start,const float *end) {
 CameraVector delta,step,position;
 int i,lastx,lastz;
 if(!(start[0]>0.0f&&start[0]<80000.0f&&start[2]>0.0f&&start[2]<80000.0f&&end[0]>0.0f&&end[0]<80000.0f&&end[2]>0.0f&&end[2]<80000.0f))return 0;
 sdk_sub_vector(delta,end,start);
 lastz=16;lastx=16;
 sceVu0DivVector(step,delta,(float)camera_sample_steps[0]);
 sdk_copy16(position,start);
 for(i=0;i<=7;i++){
  int x=fptosi((float)fptosi(position[0])/5000.0f);
  int z=fptosi((float)fptosi(position[2])/5000.0f);
  struct CameraCell *cell;
  struct CameraFobj *object;
  struct CameraVertex *vertex;
  if(x==lastx&&z==lastz){sdk_add_vector(position,position,step);continue;}
  if((unsigned)x>=16||z<0||z>=16)return 0;
  if(!CheckInFobj(position)){sdk_add_vector(position,position,step);continue;}
  lastx=x;lastz=z;cell=&fieldObj[z][x];object=cell->object;vertex=cell->vertex;
  if(!object){sdk_add_vector(position,position,step);continue;}
  for(;object;object=object->next,vertex=vertex->next){
   struct CameraPolygon *polygon=object->polygon;
   if(object->type==1){
    if(SearchPoly2(out0,out1,polygon,vertex->data,start,end))return 1;
   }else{
    if(SearchPoly2(out0,out1,polygon->next,vertex->data,start,end))return 1;
    if(SearchPoly2(out0,out1,polygon,vertex->data,start,end))return 1;
   }
  }
  sdk_add_vector(position,position,step);
 }
 return 0;
}
