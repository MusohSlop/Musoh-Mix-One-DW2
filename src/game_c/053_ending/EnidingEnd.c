#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a cont-list object (include/dw2_listobj.h): its list node's pointers named, its data 16-aligned at
   0x20, its callback at 0x80 on x86-64 */
struct Fog30 {unsigned char pad0[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned short count;unsigned char pad1[4];unsigned short param;unsigned char pad2[76];char dw2_pad64[__SIZEOF_POINTER__ == 8 ? 12 : 0];void(*func)(void*);};
#else
struct Fog30 {unsigned char pad0[16];unsigned short count;unsigned char pad1[4];unsigned short param;unsigned char pad2[76];void(*func)(void*);};
#endif
extern struct Fog30 *getList(int);
extern void InitEventFog21(void *),InitEventFog74(void *);
void g_InitEventPolyFog(int type,int parameter){struct Fog30 *p=getList(4);if(p){void(*func)(void*);p->param=parameter;if(type==2)func=InitEventFog21;else func=InitEventFog74;p->func=func;p->count=1;}}
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
struct Ending30 {unsigned char pad0[0xb08];void *data[8];unsigned char pad1[0x180];void *extra;};   /* US: data 0xb08, text 0xca8 */
#else
struct Ending30 {unsigned char pad0[0xb0c];void *data[8];unsigned char pad1[0x184];void *extra;};
#endif
extern struct Ending30 *ecp;
extern void set_movie_abortfunc(void*),set_movie_appfunc(void*),wait_vsync(void),free(void*),KPutsClear(void),KPutsHdSet(int),KPutsStandard(void);
void EnidingEnd(void){unsigned i;set_movie_abortfunc(0);set_movie_appfunc(0);wait_vsync();wait_vsync();for(i=0;i<8;i++)free(ecp->data[i]);free(ecp->extra);free(ecp);KPutsClear();KPutsHdSet(0);KPutsStandard();}
