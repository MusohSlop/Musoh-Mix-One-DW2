#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "032_fobcon.h"

/* Use the loader's ULineBlock, LineHeader and LineSeg layouts on both
   pointer widths. DetectULine reads the normal and the two endpoints. */
typedef struct CVector CVector;
extern int DetectULine(const CVector *start, const CVector *end, const CVector *direction,
                       const CVector *plane, const CVector *limits);

int DetectULineBlock(const float *start, const float *end, const float *direction,
                     int cell_x, int cell_z, void *first)
{
    const ULineBlock *block;
    unsigned int mask = 0;
    (void)cell_x;
    (void)cell_z;
    for (block = first; block; block = block->next) {
        const LineSeg *line = block->header->lines + (unsigned short)block->start;
        int i, count = (unsigned char)block->count;
        for (i = 0; i < count; ++i, ++line) {
            if (DetectULine((const CVector *)start, (const CVector *)end,
                            (const CVector *)direction, (const CVector *)&line->normal,
                            (const CVector *)&line->start)) {
                mask |= 1u << (unsigned char)block->kind;
                break;
            }
        }
    }
    return (int)mask;
}
#else
typedef struct Line{unsigned char pad[32];float point[4];}Line;
typedef struct Owner{unsigned char pad[8];Line*line;}Owner;
typedef struct Block{struct Block*next;Owner*owner;unsigned short start;unsigned char count,id;}Block;
extern int DetectULine(void*,void*,void*,float*,Line*);
unsigned int DetectULineBlock(void*a,void*b,void*c,void*unused1,void*unused2,Block*p){unsigned int mask=0;while(p){Line*line=p->owner->line;int i,count=p->count;line+=p->start;for(i=0;i<count;i++,line++){if(DetectULine(a,b,c,line->point,line)){mask|=1U<<p->id;break;}}p=p->next;}return mask;}
#endif
