/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti12CFixModelObj[2];
extern void __rtti_user(void *,const char *);
void *__tf12CFixModelObj(void) {
    void *cache=__ti12CFixModelObj;
    if(!__ti12CFixModelObj[0]) {
        __rtti_user(cache,"12CFixModelObj");
    }
    return cache;
}
