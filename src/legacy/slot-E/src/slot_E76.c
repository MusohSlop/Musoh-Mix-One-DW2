/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti8CBaseObj[2];
extern void __rtti_user(void *,const char *);
void *__tf8CBaseObj(void) {
    void *cache=__ti8CBaseObj;
    if(!__ti8CBaseObj[0]) {
        __rtti_user(cache,"8CBaseObj");
    }
    return cache;
}
