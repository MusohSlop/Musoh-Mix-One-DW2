/* Game-class RTTI cache initialization through the original runtime API. */
extern unsigned int __ti24CCylinderCollisionObject[3];
extern unsigned int __ti16CCollisionObject[2];
extern void *__tf16CCollisionObject(void);
extern void __rtti_si(void *,const char *,void *);
void *__tf24CCylinderCollisionObject(void) {
    void *cache=__ti24CCylinderCollisionObject;
    if(!__ti24CCylinderCollisionObject[0]) {
        __tf16CCollisionObject();
        __rtti_si(cache,"24CCylinderCollisionObject",__ti16CCollisionObject);
    }
    return cache;
}
