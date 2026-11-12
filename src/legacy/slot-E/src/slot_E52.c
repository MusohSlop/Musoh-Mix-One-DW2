/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti10CBaseScene[3];
extern unsigned int __ti13CSceneManager[2];
extern void *__tf13CSceneManager(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf10CBaseScene(void) {
    void *cache=__ti10CBaseScene;
    if(!__ti10CBaseScene[0]) {
        __tf13CSceneManager();
        __rtti_si(cache,"10CBaseScene",__ti13CSceneManager);
    }
    return cache;
}
