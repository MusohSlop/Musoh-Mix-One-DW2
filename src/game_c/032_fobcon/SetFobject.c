#include "ee_macros.h"
#include "032_fobcon.h"

typedef struct FieldVertexImage {
    float x, y, z;
} FieldVertexImage;

static __inline__ void *Allocate(int size)
{
 pFobjHeap+=size;
 return pFobjHeap-size;
}
void *SetFobject(void *input)
{
 int integral[4] __attribute__((aligned(16)));
 float maximum[4] __attribute__((aligned(16)));
 float minimum[4] __attribute__((aligned(16)));
 float *lower_bound;
 float *upper_bound;
 int *words=input;
 int column=*words++,row=*words++,id=*words++;
 int count=*words;
 VertexHeader *vertex_header=NewVertexHeader(column,row,id);
 FVector *vertex;
 const FieldVertexImage *coordinates = (const FieldVertexImage *)(words + 1);
 FobjHeader *object;
 unsigned char *cursor;
 int block_index;
 int vertex_size=count*sizeof(FVector);
 lower_bound = minimum;
 upper_bound = maximum;
 minimum[0]=80000.0f;minimum[1]=80000.0f;
 minimum[2]=80000.0f;minimum[3]=1.0f;
 maximum[0]=-80000.0f;maximum[1]=-80000.0f;
 maximum[2]=-80000.0f;maximum[3]=1.0f;
 vertex=Allocate(vertex_size);
 vertex_header->vertices=vertex;
 vertex_header->count=count;
 if (count > 0) {
  float point_w = 1.0f;
  block_index = count;
  do {
   vertex->f[0] = coordinates->x;
   vertex->f[1] = coordinates->y;
   vertex->f[2] = coordinates->z;
   vertex->f[3] = point_w;
   coordinates++;
   sceVu0FTOI0Vector(integral, vertex->f);
   sceVu0ITOF0Vector(vertex->f, integral);
   SetMinMax(vertex->f, lower_bound, upper_bound);
   ++vertex;
   --block_index;
  } while (block_index);
 }
 words=(int *)coordinates;
 count=*words++;
 object=NewFobjHeader(column,row,id);
 object->block_count=count;
 object->flags=0;
 cursor=(unsigned char *)words;
 for(block_index=0;block_index<count;block_index++){
  PolyBlock *block=NewPolyBlock(object->blocks);
  Polygon *polygon;
  int polygon_index;
  if(!object->blocks)object->blocks=block;
  block->count=*(U16 *)cursor;
  cursor+=4;
  polygon=Allocate(block->count*sizeof(Polygon));
  block->polygons=polygon;
  for(polygon_index=0;polygon_index<block->count;polygon_index++,polygon++){
   U16 *indices;
   float *plane;
   int index;
   polygon->attributes=*(U32 *)cursor;
   indices=(U16 *)(cursor+4);
   for(index=0;index<4;index++)polygon->vertex[index]=*indices++;
   plane=(float *)indices;
   polygon->plane[0]=plane[0];
   polygon->plane[1]=plane[1];
   polygon->plane[2]=plane[2];
   polygon->plane[3]=plane[3];
   cursor=(unsigned char *)(plane+4);
  }
 }
 sdk_copy16(&object->minimum,lower_bound);
 sdk_copy16(&object->maximum,upper_bound);
 return cursor;
}
