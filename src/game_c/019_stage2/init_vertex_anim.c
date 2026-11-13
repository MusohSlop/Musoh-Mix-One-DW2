typedef struct Vertex{float value[4];}Vertex;
typedef struct Chunk{int vertices,reserved,qwords,unused;}Chunk;
typedef struct Part{int qwords;unsigned pad[7];int chunks;unsigned pad2[3];}Part;
typedef struct Animation{unsigned short flags,parts;unsigned int data;unsigned int vertices;unsigned reserved;unsigned short duration,pad;float extent1,extent2,current,phase,speed,height,spread,step;}Animation;
typedef struct AnimationList{int count;unsigned int items[1];}AnimationList;
extern AnimationList*Stg_vanip;
extern void init_object_packet(Part*,int,void*);
void init_vertex_anim(void*context){
 int i,count;unsigned int*entry;
 if(!Stg_vanip)return;
 count=Stg_vanip->count;entry=Stg_vanip->items;
 for(i=0;i<count;i++,entry++){
  Animation*a;int j,nparts;Part*part;unsigned int*vertices;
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
  nparts=a->parts;part=(Part*)a->data;vertices=(unsigned int*)a->vertices;
  for(j=0;j<nparts;j++){
   int k,nchunks=part->chunks,partwords=part->qwords;Chunk*chunk=(Chunk*)(part+1);
   for(k=0;k<nchunks;k++){
    int m,chunkwords=chunk->qwords;
    for(m=0;m<chunk->vertices;m++){*vertices+=(unsigned)part;vertices++;}
    chunk=(Chunk*)((unsigned)chunk+chunkwords*16);
   }
   part=(Part*)((unsigned)part+partwords*16+16);
  }
  a->flags&=0x7fff;
 }
}
