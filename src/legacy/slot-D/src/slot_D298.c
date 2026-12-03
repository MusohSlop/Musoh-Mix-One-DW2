typedef unsigned int U;
typedef unsigned int Q __attribute__((mode(TI)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC (native plan Step 9, 64-bit): CClothData is SCENE.SDF's cloth record, made pointers in place; on x86-64 each
   of its words keeps the target's byte offset from the record (DW2_REL_FROM, include/dw2_fileptr.h), each packet's
   data word its target's offset from the packet (its readers hold only the packet), so the record keeps its 0x48
   bytes and the packet its 16. The 32-bit PC build compiles the same
   code as before (the macros are the plain pointers there). Its readers are the cloth classes' views. */
struct Packet297{DW2_REL32(U) data;int qwc;U pad;unsigned short pad2,texture;};
struct Collision297{char pad0[16];float radius;char pad1[12];float matrix[16];};
struct Cloth297{char pad0[24];U count0,count1,count2;char pad1[8];DW2_REL32(Q) buf0;DW2_REL32(Q) buf1;DW2_REL32(Q) buf2;DW2_REL32(Q) buf3;DW2_REL32(Q) buf4;DW2_REL32(struct Packet297) packets;DW2_REL32(struct Collision297) collisions;};
typedef char dw2_size_Packet297[sizeof(struct Packet297) == 16 ? 1 : -1];
typedef char dw2_size_Cloth297[sizeof(struct Cloth297) == 0x48 ? 1 : -1];
extern void *__aml__7CVectorRC7CMatrix(float*,float*);
extern void sceVu0AddVector(float*,float*,float*);
struct Cloth297*Create__10CClothDataPUI80i(Q*raw,int texture){
 struct Cloth297*d=(struct Cloth297*)raw;U i,j;struct Packet297*p;struct Collision297*c;
 DW2_REL_SET_FROM(d,d->buf0,raw+DW2_REL_WORD(d->buf0));DW2_REL_SET_FROM(d,d->buf1,raw+DW2_REL_WORD(d->buf1));DW2_REL_SET_FROM(d,d->buf4,raw+DW2_REL_WORD(d->buf4));
 DW2_REL_SET_FROM(d,d->buf2,raw+DW2_REL_WORD(d->buf2));DW2_REL_SET_FROM(d,d->buf3,raw+DW2_REL_WORD(d->buf3));
 DW2_REL_SET_FROM(d,d->packets,(struct Packet297*)(raw+DW2_REL_WORD(d->packets)));DW2_REL_SET_FROM(d,d->collisions,(struct Collision297*)(raw+DW2_REL_WORD(d->collisions)));
 p=DW2_REL_FROM(d,d->packets);
 for(i=0;i<d->count0+d->count1;i++,p++){
  int n;DW2_REL_SET_FROM(p,p->data,(U*)(raw+DW2_REL_WORD(p->data)));p->texture+=texture;n=DW2_REL_FROM(p,p->data)[1]&32767;
  if(!n)n=DW2_REL_FROM(p,p->data)[4]&32767;p->qwc=(n*3+10)/4;
 }
 c=DW2_REL_FROM(d,d->collisions);
 for(j=0;j<d->count2;j++,c++){
  float v[4];c->radius*=0.5f;v[0]=c->radius;v[1]=0;v[2]=0;v[3]=0;
  __aml__7CVectorRC7CMatrix(v,c->matrix);sceVu0AddVector(&c->matrix[12],&c->matrix[12],v);
 }
 return d;
}
#else
struct Packet297{U *data;int qwc;U pad;unsigned short pad2,texture;};
struct Collision297{char pad0[16];float radius;char pad1[12];float matrix[16];};
struct Cloth297{char pad0[24];U count0,count1,count2;char pad1[8];Q *buf0,*buf1,*buf2,*buf3,*buf4;struct Packet297*packets;struct Collision297*collisions;};
extern void *__aml__7CVectorRC7CMatrix(float*,float*);
extern void sceVu0AddVector(float*,float*,float*);
struct Cloth297*Create__10CClothDataPUI80i(Q*raw,int texture){
 struct Cloth297*d=(struct Cloth297*)raw;U i,j;struct Packet297*p;struct Collision297*c;
 d->buf0=raw+(U)d->buf0;d->buf1=raw+(U)d->buf1;d->buf4=raw+(U)d->buf4;
 d->buf2=raw+(U)d->buf2;d->buf3=raw+(U)d->buf3;
 d->packets=(struct Packet297*)(raw+(U)d->packets);d->collisions=(struct Collision297*)(raw+(U)d->collisions);
 p=d->packets;
 for(i=0;i<d->count0+d->count1;i++,p++){
  int n;p->data=(U*)(raw+(U)p->data);p->texture+=texture;n=p->data[1]&32767;
  if(!n)n=p->data[4]&32767;p->qwc=(n*3+10)/4;
 }
 c=d->collisions;
 for(j=0;j<d->count2;j++,c++){
  float v[4];c->radius*=0.5f;v[0]=c->radius;v[1]=0;v[2]=0;v[3]=0;
  __aml__7CVectorRC7CMatrix(v,c->matrix);sceVu0AddVector(&c->matrix[12],&c->matrix[12],v);
 }
 return d;
}
#endif
