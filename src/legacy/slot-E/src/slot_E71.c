/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti9CModelObj[3];
extern unsigned int __ti14CLightModelObj[3];
extern void *__tf14CLightModelObj(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf9CModelObj(void) {
    void *cache=__ti9CModelObj;
    if(!__ti9CModelObj[0]) {
        __tf14CLightModelObj();
        __rtti_si(cache,"9CModelObj",__ti14CLightModelObj);
    }
    return cache;
}
