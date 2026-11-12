#include "ee_macros.h"
typedef unsigned int U32;
typedef unsigned short U16;
typedef unsigned int U128 __attribute__((mode(TI)));
typedef union Vector {float f[4];U128 quad;} Vector;
typedef struct VertexHeader {
 struct VertexHeader *previous,*next;
 Vector *vertices;
 U16 id,count;
} VertexHeader;
typedef struct Polygon {
 float plane[4];
 U32 attributes;
 U16 vertex[4];
 U32 reserved;
} Polygon;
typedef struct PolyBlock {
 struct PolyBlock *previous,*next;
 Polygon *polygons;
 U16 id,count;
} PolyBlock;
typedef struct FobjHeader {
 struct FobjHeader *previous,*next;
 int id,block_count;
 Vector minimum,maximum;
 PolyBlock *blocks;
 int flags,reserved[2];
} FobjHeader;
extern unsigned char *pFobjHeap;
extern VertexHeader *NewVertexHeader(int,int,int);
extern FobjHeader *NewFobjHeader(int,int,int);
extern PolyBlock *NewPolyBlock(PolyBlock *);
extern void sceVu0FTOI0Vector(int *,const float *);
extern void sceVu0ITOF0Vector(float *,const int *);
extern void SetMinMax(float *,float *,float *);
static __inline__ void *Allocate(int size)
{
 pFobjHeap+=size;
 return pFobjHeap-size;
}
void *SetFobject(void *input)
{
 int integral[4] __attribute__((aligned(16)));
 Vector maximum,minimum;
 int *words=input;
 int column=*words++,row=*words++,id=*words++;
 int vertex_count=*words;
 VertexHeader *vertex_header=NewVertexHeader(column,row,id);
 Vector *vertex;
 float *coordinates=(float *)(words+1);
 FobjHeader *object;
 unsigned char *cursor;
 int block_count,block_index;
 minimum.f[0]=80000.0f;minimum.f[1]=80000.0f;
 minimum.f[2]=80000.0f;minimum.f[3]=1.0f;
 maximum.f[0]=-80000.0f;maximum.f[1]=-80000.0f;
 maximum.f[2]=-80000.0f;maximum.f[3]=1.0f;
 vertex=Allocate(vertex_count*sizeof(Vector));
 vertex_header->count=vertex_count;
 vertex_header->vertices=vertex;
 if(vertex_count>0){
 int remaining=vertex_count;
 do {
  vertex->f[0]=coordinates[0];
  vertex->f[1]=coordinates[1];
  vertex->f[2]=coordinates[2];
  vertex->f[3]=1.0f;
  coordinates+=3;
  sceVu0FTOI0Vector(integral,vertex->f);
  sceVu0ITOF0Vector(vertex->f,integral);
  SetMinMax(vertex->f,minimum.f,maximum.f);
  ++vertex;
  --remaining;
 }while(remaining);
 }
 words=(int *)coordinates;
 block_count=*words++;
 object=NewFobjHeader(column,row,id);
 object->block_count=block_count;
 object->flags=0;
 cursor=(unsigned char *)words;
 for(block_index=0;block_index<block_count;block_index++){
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
 sdk_copy16(&object->minimum,&minimum);
 sdk_copy16(&object->maximum,&maximum);
 return cursor;
}
