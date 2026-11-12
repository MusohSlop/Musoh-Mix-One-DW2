/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti9CHorseObj[3];
extern unsigned int __ti14CLightModelObj[3];
extern void *__tf14CLightModelObj(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf9CHorseObj(void) {
    void *cache=__ti9CHorseObj;
    if(!__ti9CHorseObj[0]) {
        __tf14CLightModelObj();
        __rtti_si(cache,"9CHorseObj",__ti14CLightModelObj);
    }
    return cache;
}
