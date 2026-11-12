/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti9CEffect3D[3];
extern unsigned int __ti8CBaseObj[2];
extern void *__tf8CBaseObj(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf9CEffect3D(void) {
    void *cache=__ti9CEffect3D;
    if(!__ti9CEffect3D[0]) {
        __tf8CBaseObj();
        __rtti_si(cache,"9CEffect3D",__ti8CBaseObj);
    }
    return cache;
}
