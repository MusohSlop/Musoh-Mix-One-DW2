extern void free(void *pointer);
extern void *pFobjHeapHead;
extern void *pLineHeapHead;
extern void *pUlHeapHead;
extern void *pAreaSeHead;
void FreeFobject(void) { if (pFobjHeapHead) free(pFobjHeapHead); }
void FreeLines(void) { if (pLineHeapHead) free(pLineHeapHead); }
void FreeULines(void) { if (pUlHeapHead) free(pUlHeapHead); }
void FreeAreaSe(void) { if (pAreaSeHead) free(pAreaSeHead); }
