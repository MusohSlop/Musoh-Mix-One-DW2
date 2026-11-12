extern unsigned char *pGobjHeap,*pFobjHeap,*pLineHeap,*pUlHeap,*pCobjHeap;
extern void LinkSobj(void *),LinkCobj(void *),LinkULineBlock(void *,void *);
extern void *LinkPolyBlock(void *,void *),*LinkLine(void *,void *);
void *NewSobject(void) {void *p=pGobjHeap;pGobjHeap+=64;LinkSobj(p);return p;}
void *NewPolyBlock(void *head) {void *p=pFobjHeap;pFobjHeap+=16;return LinkPolyBlock(head,p);}
void *NewLineHeader(void *head) {void *p=pLineHeap;pLineHeap+=64;return LinkLine(head,p);}
void *NewULineBlock(void *head) {void *p=pUlHeap;pUlHeap+=16;LinkULineBlock(head,p);return p;}
extern void free(void *),ResetCobjList(int);
extern void *pCobjHeapHead;
void FreeAllCobject(void) {ResetCobjList(0);if(pCobjHeapHead)free(pCobjHeapHead);}
