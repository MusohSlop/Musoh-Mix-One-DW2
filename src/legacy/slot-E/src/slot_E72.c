/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti14CLightModelObj[3];
extern unsigned int __ti13CBaseModelObj[3];
extern void *__tf13CBaseModelObj(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf14CLightModelObj(void) {
    void *cache=__ti14CLightModelObj;
    if(!__ti14CLightModelObj[0]) {
        __tf13CBaseModelObj();
        __rtti_si(cache,"14CLightModelObj",__ti13CBaseModelObj);
    }
    return cache;
}
