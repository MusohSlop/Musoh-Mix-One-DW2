/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti13CBaseModelObj[3];
extern unsigned int __ti8CBaseObj[2];
extern void *__tf8CBaseObj(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf13CBaseModelObj(void) {
    void *cache=__ti13CBaseModelObj;
    if(!__ti13CBaseModelObj[0]) {
        __tf8CBaseObj();
        __rtti_si(cache,"13CBaseModelObj",__ti8CBaseObj);
    }
    return cache;
}
