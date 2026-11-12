/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti13CM2TexManager[3];
extern unsigned int __ti15CTextureManager[2];
extern void *__tf15CTextureManager(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf13CM2TexManager(void) {
    void *cache=__ti13CM2TexManager;
    if(!__ti13CM2TexManager[0]) {
        __tf15CTextureManager();
        __rtti_si(cache,"13CM2TexManager",__ti15CTextureManager);
    }
    return cache;
}
