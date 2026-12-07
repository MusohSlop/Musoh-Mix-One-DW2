#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
extern "C" {
typedef struct Model Model;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a battle unit: its frame (at 0x50) has the ride/rider pointers at 0x98/0xa0 and active at 0x210 */
typedef struct Actor {char p[23];unsigned char kind;char p2[__SIZEOF_POINTER__ == 8 ? 0x80 : 108];Model *model;void *extra;char p3[__SIZEOF_POINTER__ == 8 ? 0x168 : 340];unsigned char active,hidden;} Actor;
#else
typedef struct Actor {char p[23];unsigned char kind;char p2[108];Model *model;void *extra;char p3[340];unsigned char active,hidden;} Actor;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Model { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[8];Actor *actor;char pad2[0]; void *dw2_pc[5]; char dw2_pad2_20[6];signed char active;char pad3[7];short distance;char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char pad4[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad4_3b0[3760]; void *dw2_p1260[2]; char dw2_pad4_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad4_1270[3760]; void *dw2_p2120[2]; char dw2_pad4_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad4_2130[24]; void *dw2_p2148; char dw2_pad4_214c[28]; void *dw2_p2168; char dw2_pad4_216c[28]; void *dw2_p2188; char dw2_pad4_218c[28]; void *dw2_p21a8; char dw2_pad4_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad4_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad4_21c4[28];};
#else
struct Model {char pad[8];Actor *actor;char pad2[26];signed char active;char pad3[7];short distance;char pad4[8624];};
#endif
struct __attribute__((aligned(16))) Entry {Actor *actor;int distance;Entry(const Entry &o):actor(o.actor),distance(o.distance){} Entry &operator=(const Entry &o){actor=o.actor;distance=o.distance;return *this;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "disp_slots.h"     /* PC: DISP_LIST entries in use, the pool's for a battle with more (EVERY UNIT DRAWN) */
extern int gMaxDispCnt,gDispListCnt;extern Model *gDData;extern Entry gDispList[64];
#define gDispList DW2_DISP_LIST(Entry, gDispList)
#else
#define DISP_LIST 64
extern int gMaxDispCnt,gDispListCnt;extern Model *gDData;extern Entry gDispList[64];
#endif
extern void ClearDispModel(Model*);extern Model *SetDispModel(Actor*);
void SortDispList(void){int i,j;Model*m=gDData;Entry *p;for(i=0;i<gMaxDispCnt;i++,m++){if(m->active){int distance=m->distance;Actor*a=m->actor;if(gDispListCnt<DISP_LIST){Entry *e=&gDispList[gDispListCnt];e->actor=a;e->distance=distance;if(a->kind&&!a->extra)e->distance=distance+5000;gDispListCnt++;}else a->hidden=1;}}p=gDispList;for(i=0;i<gDispListCnt-1;i++,p++){{int k=i+1;Entry*q=&gDispList[k];for(;k<gDispListCnt;k++,q++){if(p->distance<q->distance){Entry tmp=*q;*q=*p;*p=tmp;}}}}if(gMaxDispCnt<gDispListCnt){j=gDispListCnt-gMaxDispCnt;p=gDispList;for(i=0;i<j;i++,p++){if(p->actor->active){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
if(!MOD_ON(NO_MODEL_CULL))   /* NO MODEL DISAPPEARING (0x230d70) */
#endif
ClearDispModel(p->actor->model);p->actor->hidden=1;}}}{j=gDispListCnt<gMaxDispCnt?gDispListCnt:gMaxDispCnt;p=&gDispList[gDispListCnt-1];for(i=0;i<j;i++,p--){if(!p->actor->active){m=SetDispModel(p->actor);if(m)m->distance=p->distance;}}}gDispListCnt=0;}
}
