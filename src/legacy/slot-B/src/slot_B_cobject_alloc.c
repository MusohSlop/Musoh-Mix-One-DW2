typedef unsigned long long u64;
extern volatile u64 gClearColor;
extern unsigned char *pCobjHeap;
extern void LinkCobj(void *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *NewCobject(void) {void *p=pCobjHeap;pCobjHeap+=__SIZEOF_POINTER__ == 8 ? 128 : 96;if(p){LinkCobj(p);return p;}else return 0;}
#else
void *NewCobject(void) {void *p=pCobjHeap;pCobjHeap+=96;if(p){LinkCobj(p);return p;}else return 0;}
#endif
