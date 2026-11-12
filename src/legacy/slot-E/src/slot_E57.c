/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __tiQ22FU5CFile[2];
extern void __rtti_user(void *,const char *);
void *__tfQ22FU5CFile(void) {
    void *cache=__tiQ22FU5CFile;
    if(!__tiQ22FU5CFile[0]) {
        __rtti_user(cache,"Q22FU5CFile");
    }
    return cache;
}
