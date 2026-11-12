/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti14CEulerClothObj[3];
extern unsigned int __ti9CClothObj[3];
extern void *__tf9CClothObj(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf14CEulerClothObj(void) {
    void *cache=__ti14CEulerClothObj;
    if(!__ti14CEulerClothObj[0]) {
        __tf9CClothObj();
        __rtti_si(cache,"14CEulerClothObj",__ti9CClothObj);
    }
    return cache;
}
