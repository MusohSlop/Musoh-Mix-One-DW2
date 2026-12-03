typedef struct Vertex{float value[4];}Vertex;
typedef struct Chunk{int vertices,reserved,qwords,unused;}Chunk;
typedef struct Part{int qwords;unsigned pad[7];int chunks;unsigned pad2[3];}Part;
typedef struct Animation{unsigned short flags,parts;unsigned int data;unsigned int vertices;unsigned reserved;unsigned short duration,pad;float extent1,extent2,current,phase,speed,height,spread,step;}Animation;
typedef struct AnimationList{int count;unsigned int items[1];}AnimationList;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (native plan Step 9, 64-bit): the sizes these have in the stage file; the offsets made pointers stay 4 bytes */
typedef char dw2_size_Chunk[sizeof(Chunk) == 16 ? 1 : -1];
typedef char dw2_size_Part[sizeof(Part) == 48 ? 1 : -1];
typedef char dw2_size_Animation[sizeof(Animation) == 52 ? 1 : -1];
typedef char dw2_size_AnimationList[sizeof(AnimationList) == 8 ? 1 : -1];
#endif
extern AnimationList*Stg_vanip;
extern void init_object_packet(Part*,int,void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC (native plan Step 9, 64-bit): the list's and the animation's words stay the file's offsets (from the list,
   from the animation); the vertex list's words, from each part in the file, become offsets from the animation, so
   that their readers (anim_move_vertex_main) add one base (include/dw2_fileptr.h). */
void init_vertex_anim(void*context){
 int i,count;unsigned int*entry;
 if(!Stg_vanip)return;
 count=Stg_vanip->count;entry=Stg_vanip->items;
 for(i=0;i<count;i++,entry++){
  Animation*a;int j;Part*part;unsigned int*vertices;
  a=DW2_FILE_PTR(Animation,Stg_vanip,*entry);
  if(a->flags&0x100){
   float step=a->extent2/a->duration;
   a->speed=0.14f;a->spread=5.77f;a->height=20.0f;a->current=-0.19f;a->step=step;
  }else if(a->flags&0x200){
   float step=a->extent1/a->duration;
   a->speed=0.34f;a->height=12.0f;a->spread=4.78f;a->current=0.0f;a->step=step;
  }
  a->phase=0.0f;init_object_packet(DW2_FILE_PTR(Part,a,a->data),a->parts,context);
  part=DW2_FILE_PTR(Part,a,a->data);vertices=DW2_FILE_PTR(unsigned int,a,a->vertices);
  for(j=0;j<a->parts;j++){
   int k,nchunks=part->chunks,partwords=part->qwords;Chunk*chunk=(Chunk*)(part+1);
   for(k=0;k<nchunks;k++){
    int m,n=chunk->vertices,chunkwords=chunk->qwords;
    for(m=0;m<n;m++){*vertices+=(unsigned)DW2_FILE_OFF(a,part);vertices++;}
    chunk=(Chunk*)((char*)chunk+chunkwords*16);
   }
   part=(Part*)((char*)part+partwords*16+16);
  }
  a->flags&=0x7fff;
 }
}
#else
void init_vertex_anim(void*context){
 int i,count;unsigned int*entry;
 if(!Stg_vanip)return;
 count=Stg_vanip->count;entry=Stg_vanip->items;
 for(i=0;i<count;i++,entry++){
  Animation*a;int j;Part*part;unsigned int*vertices;
  *entry+=(unsigned)Stg_vanip;a=(Animation*)*entry;
  a->data+=(unsigned)a;
  a->vertices+=*entry;
  if(a->flags&0x100){
   float step=a->extent2/a->duration;
   a->speed=0.14f;a->spread=5.77f;a->height=20.0f;a->current=-0.19f;a->step=step;
  }else if(a->flags&0x200){
   float step=a->extent1/a->duration;
   a->speed=0.34f;a->height=12.0f;a->spread=4.78f;a->current=0.0f;a->step=step;
  }
  a->phase=0.0f;init_object_packet((Part*)a->data,a->parts,context);
  part=(Part*)a->data;vertices=(unsigned int*)a->vertices;
  for(j=0;j<a->parts;j++){
   int k,nchunks=part->chunks,partwords=part->qwords;Chunk*chunk=(Chunk*)(part+1);
   for(k=0;k<nchunks;k++){
    int m,n=chunk->vertices,chunkwords=chunk->qwords;
    for(m=0;m<n;m++){*vertices+=(unsigned)part;vertices++;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    chunk=(Chunk*)((__UINTPTR_TYPE__)chunk+chunkwords*16);
#else
    chunk=(Chunk*)((unsigned)chunk+chunkwords*16);
#endif
   }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   part=(Part*)((__UINTPTR_TYPE__)part+partwords*16+16);
#else
   part=(Part*)((unsigned)part+partwords*16+16);
#endif
  }
  a->flags&=0x7fff;
 }
}
#endif
