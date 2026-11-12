/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti16CCollisionObject[2];
extern void __rtti_user(void *,const char *);
void *__tf16CCollisionObject(void) {
    void *cache=__ti16CCollisionObject;
    if(!__ti16CCollisionObject[0]) {
        __rtti_user(cache,"16CCollisionObject");
    }
    return cache;
}
