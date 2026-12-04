typedef struct Line{unsigned char pad[32];float point[4];}Line;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Owner{void *dw2_p0[2];Line*line;}Owner;   /* (032_fobcon.h LineHeader: the lines at 0x10 on x86-64) */
#else
typedef struct Owner{unsigned char pad[8];Line*line;}Owner;
#endif
typedef struct Block{struct Block*next;Owner*owner;unsigned short start;unsigned char count,id;}Block;
extern int DetectULine(void*,void*,void*,float*,Line*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the two unused arguments are the cell numbers, ints (CollisionDetectUnitLine) */
unsigned int DetectULineBlock(void*a,void*b,void*c,int unused1,int unused2,Block*p){unsigned int mask=0;while(p){Line*line=p->owner->line;int i,count=p->count;line+=p->start;for(i=0;i<count;i++,line++){if(DetectULine(a,b,c,line->point,line)){mask|=1U<<p->id;break;}}p=p->next;}return mask;}
#else
unsigned int DetectULineBlock(void*a,void*b,void*c,void*unused1,void*unused2,Block*p){unsigned int mask=0;while(p){Line*line=p->owner->line;int i,count=p->count;line+=p->start;for(i=0;i<count;i++,line++){if(DetectULine(a,b,c,line->point,line)){mask|=1U<<p->id;break;}}p=p->next;}return mask;}
#endif
