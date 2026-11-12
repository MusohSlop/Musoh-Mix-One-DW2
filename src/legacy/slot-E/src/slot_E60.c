/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti8CScene02[3];
extern unsigned int __ti10CBaseScene[3];
extern void *__tf10CBaseScene(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf8CScene02(void) {
    void *cache=__ti8CScene02;
    if(!__ti8CScene02[0]) {
        __tf10CBaseScene();
        __rtti_si(cache,"8CScene02",__ti10CBaseScene);
    }
    return cache;
}
