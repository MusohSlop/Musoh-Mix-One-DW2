#include "ee_macros.h"
#include "036_collisionf.h"

/* Field object header initialized by SetFobject. */
typedef struct CameraFieldObject {
    struct CameraFieldObject *previous, *next;
    int id, block_count;
    CVector minimum, maximum;
    FobjPolygon *blocks;
    int flags, reserved[2];
} CameraFieldObject;

int CollisionDetectFobjCamera(float *position_out, float *normal_out,
                              const float *start, const float *end)
{
 CVec4 delta,step,position;
 int i,lastx,lastz;
 if(!(start[0]>0.0f&&start[0]<80000.0f&&start[2]>0.0f&&start[2]<80000.0f&&end[0]>0.0f&&end[0]<80000.0f&&end[2]>0.0f&&end[2]<80000.0f))return 0;
 ee_vsub_xyzw(delta,end,start);
 lastx=16;lastz=16;
 sceVu0DivVector(step,delta,(float)camera_sample_steps[0]);
 ee_copy16(position,start);
 for(i=0;i<=7;i++){
  int x=fptosi(ee_div_s((float)fptosi(position[0]),5000.0f));
  int z=fptosi(ee_div_s((float)fptosi(position[2]),5000.0f));
  FieldCell *cell;
  CameraFieldObject *object;
  FobjVertex *vertex;
  if(x==lastx&&z==lastz){ee_vadd_xyzw(position,position,step);continue;}
  if((unsigned)x>=16||z<0||z>=16)return 0;
  if(!CheckInFobj(position)){ee_vadd_xyzw(position,position,step);continue;}
  cell=&fieldObj[0][0]+x+z*16;lastx=x;lastz=z;
  object=(CameraFieldObject *)cell->object;
  vertex=cell->vertex;
  if(!object){ee_vadd_xyzw(position,position,step);continue;}
  for(;object;object=object->next,vertex=vertex->next){
   FobjPolygon *first_block = object->blocks;
   if(object->block_count == 1){
    if(SearchPoly2(position_out,normal_out,first_block,vertex->data,start,end))return 1;
   }else{
    if(SearchPoly2(position_out,normal_out,first_block->next,vertex->data,start,end))return 1;
    if(SearchPoly2(position_out,normal_out,first_block,vertex->data,start,end))return 1;
   }
  }
  ee_vadd_xyzw(position,position,step);
 }
 return 0;
}
