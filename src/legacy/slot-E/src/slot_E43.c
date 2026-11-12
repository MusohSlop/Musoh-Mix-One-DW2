/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti28CEulerFixedNormalInteraction[3];
extern unsigned int __ti17CEulerInteraction[2];
extern void *__tf17CEulerInteraction(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf28CEulerFixedNormalInteraction(void) {
    void *cache=__ti28CEulerFixedNormalInteraction;
    if(!__ti28CEulerFixedNormalInteraction[0]) {
        __tf17CEulerInteraction();
        __rtti_si(cache,"28CEulerFixedNormalInteraction",__ti17CEulerInteraction);
    }
    return cache;
}
