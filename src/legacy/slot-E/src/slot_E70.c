/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti10CSdfReader[2];
extern void __rtti_user(void *,const char *);
void *__tf10CSdfReader(void) {
    void *cache=__ti10CSdfReader;
    if(!__ti10CSdfReader[0]) {
        __rtti_user(cache,"10CSdfReader");
    }
    return cache;
}
