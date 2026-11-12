/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti7CCamera[2];
extern void __rtti_user(void *,const char *);
void *__tf7CCamera(void) {
    void *cache=__ti7CCamera;
    if(!__ti7CCamera[0]) {
        __rtti_user(cache,"7CCamera");
    }
    return cache;
}
