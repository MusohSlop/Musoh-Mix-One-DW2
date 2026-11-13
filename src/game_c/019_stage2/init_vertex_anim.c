typedef struct Vertex{float value[4];}Vertex;
typedef struct Chunk{int vertices,reserved,qwords,unused;}Chunk;
typedef struct Part{int qwords;unsigned pad[7];int chunks;unsigned pad2[3];}Part;
typedef struct Animation{unsigned short flags,parts;Part*data;Vertex**vertices;unsigned reserved;unsigned short duration,pad;float extent1,extent2,current,phase,speed,height,spread,step;}Animation;
typedef struct AnimationList{int count;Animation*items[1];}AnimationList;
extern AnimationList*Stg_vanip;
extern void init_object_packet(Part*,int,void*);
void init_vertex_anim(void*context){
 int i,count;Animation**entry;
 if(!Stg_vanip)return;
 count=Stg_vanip->count;entry=Stg_vanip->items;
 for(i=0;i<count;i++,entry++){
  Animation*a;int j,nparts;Part*part;Vertex**vertices;
  *entry=(Animation*)((unsigned)*entry+(unsigned)Stg_vanip);a=*entry;
  a->data=(Part*)((unsigned)a->data+(unsigned)a);
  a->vertices=(Vertex**)((unsigned)a->vertices+(unsigned)*entry);
  if(a->flags&0x100){
   float step=a->extent2/a->duration;
   a->speed=0.14f;a->spread=5.77f;a->height=20.0f;a->current=-0.19f;a->step=step;
  }else if(a->flags&0x200){
   float step=a->extent1/a->duration;
   a->speed=0.34f;a->height=12.0f;a->spread=4.78f;a->current=0.0f;a->step=step;
  }
  a->phase=0.0f;init_object_packet(a->data,a->parts,context);
  nparts=a->parts;part=a->data;vertices=a->vertices;
  for(j=0;j<nparts;j++){
   int k,nchunks=part->chunks,partwords=part->qwords;Chunk*chunk=(Chunk*)(part+1);
   for(k=0;k<nchunks;k++){
    int remaining=chunk->vertices,chunkwords=chunk->qwords;
    while(remaining>0){*vertices=(Vertex*)((unsigned)*vertices+(unsigned)part);vertices++;remaining--;}
    chunk=(Chunk*)((unsigned)chunk+chunkwords*16);
   }
   part=(Part*)((unsigned)part+partwords*16+16);
  }
  a->flags&=0x7fff;
 }
}
