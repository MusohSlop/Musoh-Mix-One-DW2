/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti10CPlaneObj2[3];
extern unsigned int __ti8CBaseObj[2];
extern void *__tf8CBaseObj(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf10CPlaneObj2(void) {
    void *cache=__ti10CPlaneObj2;
    if(!__ti10CPlaneObj2[0]) {
        __tf8CBaseObj();
        __rtti_si(cache,"10CPlaneObj2",__ti8CBaseObj);
    }
    return cache;
}
