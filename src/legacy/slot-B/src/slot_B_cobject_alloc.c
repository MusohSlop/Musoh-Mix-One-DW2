typedef unsigned long long u64;
extern volatile u64 gClearColor;
extern unsigned char *pCobjHeap;
extern void LinkCobj(void *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
#include "dw2_carve.h"
/* PC (64-bit): the cobject (128 bytes on x86-64, 96 in the 32-bit program) told to the digest (dw2_carve.h) */
void *NewCobject(void) {void *p=pCobjHeap;pCobjHeap+=128;DW2_CARVE(p,128,96);if(p){LinkCobj(p);return p;}else return 0;}
#elif defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *NewCobject(void) {void *p=pCobjHeap;pCobjHeap+=__SIZEOF_POINTER__ == 8 ? 128 : 96;if(p){LinkCobj(p);return p;}else return 0;}
#else
void *NewCobject(void) {void *p=pCobjHeap;pCobjHeap+=96;if(p){LinkCobj(p);return p;}else return 0;}
#endif
