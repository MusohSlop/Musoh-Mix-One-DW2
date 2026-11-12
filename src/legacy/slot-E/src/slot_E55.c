/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti6CLocus[3];
extern unsigned int __ti8CBaseObj[2];
extern void *__tf8CBaseObj(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf6CLocus(void) {
    void *cache=__ti6CLocus;
    if(!__ti6CLocus[0]) {
        __tf8CBaseObj();
        __rtti_si(cache,"6CLocus",__ti8CBaseObj);
    }
    return cache;
}
