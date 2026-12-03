#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC (64-bit): items[i] stays the animation's offset from the list (include/dw2_fileptr.h) */
typedef struct {unsigned short flags;} Vertex;
typedef struct {unsigned int count;unsigned int items[1];} Table;
extern Table*Stg_vanip;
extern void anim_move_vertex_main(Vertex*,int);
void anim_move_vertex(int mode){if(Stg_vanip){unsigned int i,count=Stg_vanip->count;unsigned int*item=Stg_vanip->items;for(i=0;i<count;i++,item++){Vertex*p=DW2_FILE_PTR(Vertex,Stg_vanip,*item);if(p->flags&0x8000){anim_move_vertex_main(p,mode);p->flags&=0x7fff;}}}}
#else
typedef struct {unsigned short flags;} Vertex;
typedef struct {unsigned int count;Vertex*items[1];} Table;
extern Table*Stg_vanip;
extern void anim_move_vertex_main(Vertex*,int);
void anim_move_vertex(int mode){if(Stg_vanip){unsigned int i,count=Stg_vanip->count;Vertex**item=Stg_vanip->items;for(i=0;i<count;i++,item++){Vertex*p=*item;if(p->flags&0x8000){anim_move_vertex_main(p,mode);p->flags&=0x7fff;}}}}
#endif
