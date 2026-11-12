/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti13CFixModelObj2[3];
extern unsigned int __ti12CFixModelObj[2];
extern void *__tf12CFixModelObj(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf13CFixModelObj2(void) {
    void *cache=__ti13CFixModelObj2;
    if(!__ti13CFixModelObj2[0]) {
        __tf12CFixModelObj();
        __rtti_si(cache,"13CFixModelObj2",__ti12CFixModelObj);
    }
    return cache;
}
