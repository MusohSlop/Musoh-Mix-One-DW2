typedef unsigned long long u64;
extern volatile u64 gClearColor;
extern unsigned char *pCobjHeap;
extern void LinkCobj(void *);
void *NewCobject(void) {void *p=pCobjHeap;pCobjHeap+=96;if(p){LinkCobj(p);return p;}else return 0;}
