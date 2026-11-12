/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti23CEulerGlobalInteraction[3];
extern unsigned int __ti17CEulerInteraction[2];
extern void *__tf17CEulerInteraction(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf23CEulerGlobalInteraction(void) {
    void *cache=__ti23CEulerGlobalInteraction;
    if(!__ti23CEulerGlobalInteraction[0]) {
        __tf17CEulerInteraction();
        __rtti_si(cache,"23CEulerGlobalInteraction",__ti17CEulerInteraction);
    }
    return cache;
}
