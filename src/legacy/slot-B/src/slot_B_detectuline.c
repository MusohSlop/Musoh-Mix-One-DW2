typedef struct Line{unsigned char pad[32];float point[4];}Line;
typedef struct Owner{unsigned char pad[8];Line*line;}Owner;
typedef struct Block{struct Block*next;Owner*owner;unsigned short start;unsigned char count,id;}Block;
extern int DetectULine(void*,void*,void*,float*,Line*);
unsigned int DetectULineBlock(void*a,void*b,void*c,void*unused1,void*unused2,Block*p){unsigned int mask=0;while(p){Line*line=p->owner->line;int i,count=p->count;line+=p->start;for(i=0;i<count;i++,line++){if(DetectULine(a,b,c,line->point,line)){mask|=1U<<p->id;break;}}p=p->next;}return mask;}
