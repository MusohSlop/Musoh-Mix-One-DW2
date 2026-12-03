struct UV{float u,v;};
struct MovingTexture { unsigned int reserved[2], count; struct UV speed,phase; };
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): st keeps its offset from the stage's free objects (init_texture_anim, include/dw2_fileptr.h) */
#include "dw2_fileptr.h"
extern void *Stg_free_objp;
struct TextureSpan { unsigned int st; unsigned int count; };
#else
struct TextureSpan { struct UV *st; unsigned int count; };
#endif
struct TextureSpan *anim_move_texture_main(struct MovingTexture *texture) {
 unsigned int i,j;
 float du,dv;
 struct TextureSpan *span;
 texture->phase.u+=texture->speed.u;texture->phase.v+=texture->speed.v;
 du=texture->speed.u;dv=texture->speed.v;
 if(texture->speed.u!=0.0f) {
  if(texture->phase.u>=1.0f){texture->phase.u-=1.0f;du-=1.0f;}
  else if(texture->phase.u<=-1.0f){texture->phase.u+=1.0f;du+=1.0f;}
 }
 if(texture->speed.v!=0.0f) {
  if(texture->phase.v>=1.0f){texture->phase.v-=1.0f;dv-=1.0f;}
  else if(texture->phase.v<=-1.0f){texture->phase.v+=1.0f;dv+=1.0f;}
 }

 span=(struct TextureSpan *)(texture+1);
 for(i=0;i<texture->count;i++,span++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  struct UV *st=DW2_FILE_PTR(struct UV, Stg_free_objp, span->st);
#else
  struct UV *st=span->st;
#endif
  for(j=0;j<span->count;j++,st++) {st->u+=du;st->v+=dv;}
 }
 return span;
}
