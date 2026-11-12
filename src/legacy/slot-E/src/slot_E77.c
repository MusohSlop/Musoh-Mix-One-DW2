/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti15CTextureManager[2];
extern void __rtti_user(void *,const char *);
void *__tf15CTextureManager(void) {
    void *cache=__ti15CTextureManager;
    if(!__ti15CTextureManager[0]) {
        __rtti_user(cache,"15CTextureManager");
    }
    return cache;
}
