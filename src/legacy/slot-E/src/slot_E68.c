/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti8CScene10[3];
extern unsigned int __ti8CScene09[3];
extern void *__tf8CScene09(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf8CScene10(void) {
    void *cache=__ti8CScene10;
    if(!__ti8CScene10[0]) {
        __tf8CScene09();
        __rtti_si(cache,"8CScene10",__ti8CScene09);
    }
    return cache;
}
