/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti17CEulerInteraction[2];
extern void __rtti_user(void *,const char *);
void *__tf17CEulerInteraction(void) {
    void *cache=__ti17CEulerInteraction;
    if(!__ti17CEulerInteraction[0]) {
        __rtti_user(cache,"17CEulerInteraction");
    }
    return cache;
}
