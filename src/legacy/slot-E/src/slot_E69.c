/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti13CSceneManager[2];
extern void __rtti_user(void *,const char *);
void *__tf13CSceneManager(void) {
    void *cache=__ti13CSceneManager;
    if(!__ti13CSceneManager[0]) {
        __rtti_user(cache,"13CSceneManager");
    }
    return cache;
}
