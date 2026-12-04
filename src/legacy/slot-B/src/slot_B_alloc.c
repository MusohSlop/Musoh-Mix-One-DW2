extern unsigned char *pGobjHeap,*pFobjHeap,*pLineHeap,*pUlHeap,*pCobjHeap;
extern void LinkSobj(void *),LinkCobj(void *),LinkULineBlock(void *,void *);
extern void *LinkPolyBlock(void *,void *),*LinkLine(void *,void *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *NewSobject(void) {void *p=pGobjHeap;pGobjHeap+=__SIZEOF_POINTER__ == 8 ? 80 : 64;LinkSobj(p);return p;}
#else
void *NewSobject(void) {void *p=pGobjHeap;pGobjHeap+=64;LinkSobj(p);return p;}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *NewPolyBlock(void *head) {void *p=pFobjHeap;pFobjHeap+=__SIZEOF_POINTER__ == 8 ? 32 : 16;return LinkPolyBlock(head,p);}
#else
void *NewPolyBlock(void *head) {void *p=pFobjHeap;pFobjHeap+=16;return LinkPolyBlock(head,p);}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *NewLineHeader(void *head) {void *p=pLineHeap;pLineHeap+=__SIZEOF_POINTER__ == 8 ? 96 : 64;return LinkLine(head,p);}
#else
void *NewLineHeader(void *head) {void *p=pLineHeap;pLineHeap+=64;return LinkLine(head,p);}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *NewULineBlock(void *head) {void *p=pUlHeap;pUlHeap+=__SIZEOF_POINTER__ == 8 ? 32 : 16;LinkULineBlock(head,p);return p;}
#else
void *NewULineBlock(void *head) {void *p=pUlHeap;pUlHeap+=16;LinkULineBlock(head,p);return p;}
#endif
extern void free(void *),ResetCobjList(int);
extern void *pCobjHeapHead;
void FreeAllCobject(void) {ResetCobjList(0);if(pCobjHeapHead)free(pCobjHeapHead);}
