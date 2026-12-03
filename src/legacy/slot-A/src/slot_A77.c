typedef struct {unsigned short flags;unsigned char rest[2];} Vertex;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC (64-bit): items[i] stays the animation's offset from the list (include/dw2_fileptr.h) */
typedef struct {unsigned count;unsigned int items[1];} Vertices;
#else
typedef struct {unsigned count;Vertex*items[1];} Vertices;
#endif
typedef struct {int count;unsigned char data[1];} Texture;
typedef struct {float prefix[3],dx,dy,x,y,other;} Water;
typedef struct {int count;Water items[3];} Waters;
extern Texture*Stg_tanip;extern Vertices*Stg_vanip;
extern Waters*Stg_wtrp;
extern int rand(void);extern void*anim_move_texture_main(void*);extern void anim_move_vertex_main(Vertex*,int),stage_eff_light_anim(int),farscene_scroll(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void every_stage_anim_renew(void){int random=rand();if(Stg_tanip){int n=Stg_tanip->count,i;void*p=Stg_tanip->data;for(i=0;i<n;i++)p=anim_move_texture_main(p);}if(Stg_vanip){unsigned n=Stg_vanip->count,i;unsigned int*next=Stg_vanip->items;for(i=0;i<n;i++,next++){Vertex*p=DW2_FILE_PTR(Vertex,Stg_vanip,*next);if(p->flags&0x8000){anim_move_vertex_main(p,random);p->flags&=0x7fff;}}}if(Stg_wtrp){Water*p=Stg_wtrp->items;int i;for(i=2;i>=0;i--,p++){p->x+=p->dx;p->y+=p->dy;if(p->dx!=0.0f){if(p->x>=1.0f)p->x-=1.0f;else if(p->x<=-1.0f)p->x+=1.0f;}if(p->dy!=0.0f){if(p->y>=1.0f)p->y-=1.0f;else if(p->y<=-1.0f)p->y+=1.0f;}}}stage_eff_light_anim(random);farscene_scroll();}
#else
void every_stage_anim_renew(void){int random=rand();if(Stg_tanip){int n=Stg_tanip->count,i;void*p=Stg_tanip->data;for(i=0;i<n;i++)p=anim_move_texture_main(p);}if(Stg_vanip){unsigned n=Stg_vanip->count,i;Vertex**next=Stg_vanip->items;for(i=0;i<n;i++,next++){Vertex*p=*next;if(p->flags&0x8000){anim_move_vertex_main(p,random);p->flags&=0x7fff;}}}if(Stg_wtrp){Water*p=Stg_wtrp->items;int i;for(i=2;i>=0;i--,p++){p->x+=p->dx;p->y+=p->dy;if(p->dx!=0.0f){if(p->x>=1.0f)p->x-=1.0f;else if(p->x<=-1.0f)p->x+=1.0f;}if(p->dy!=0.0f){if(p->y>=1.0f)p->y-=1.0f;else if(p->y<=-1.0f)p->y+=1.0f;}}}stage_eff_light_anim(random);farscene_scroll();}
#endif
