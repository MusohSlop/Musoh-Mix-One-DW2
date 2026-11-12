/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti11CPlaneData2[2];
extern void __rtti_user(void *,const char *);
void *__tf11CPlaneData2(void) {
    void *cache=__ti11CPlaneData2;
    if(!__ti11CPlaneData2[0]) {
        __rtti_user(cache,"11CPlaneData2");
    }
    return cache;
}
