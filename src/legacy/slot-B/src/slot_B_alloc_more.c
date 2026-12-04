extern void *memalign(unsigned int,unsigned int),*realloc(void *,unsigned int);
extern void FlushCache(int);
void *pMemAlign(unsigned int alignment,unsigned int size) {return memalign(alignment,size);}
void *pMalloc(unsigned int size) {return memalign(16,size);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1   /* PC: no data cache to write back */
void *pRealloc(void *p,unsigned int size) {void *out=realloc(p,size);return out;}
#else
void *pRealloc(void *p,unsigned int size) {void *out=realloc(p,size);FlushCache(0);return out;}
#endif
extern unsigned char *pGobjHeap;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct GameObject {void *unknown[3];unsigned short id;unsigned char tail[146];} GameObject;
#else
typedef struct GameObject {unsigned char unknown[12];unsigned short id;unsigned char tail[146];} GameObject;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct PolyObject {void *unknown[2];unsigned short id;unsigned char tail[134];} PolyObject;
#else
typedef struct PolyObject {unsigned char unknown[8];unsigned short id;unsigned char tail[134];} PolyObject;
#endif
extern void LinkGobj(GameObject *),LinkPobj(PolyObject *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
GameObject *NewGobject(unsigned short id) {GameObject *p=(GameObject*)pGobjHeap;pGobjHeap+=__SIZEOF_POINTER__ == 8 ? 176 : 160;LinkGobj(p);p->id=id;return p;}
#else
GameObject *NewGobject(unsigned short id) {GameObject *p=(GameObject*)pGobjHeap;pGobjHeap+=160;LinkGobj(p);p->id=id;return p;}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
PolyObject *NewPobject(unsigned short id) {PolyObject *p=(PolyObject*)pGobjHeap;pGobjHeap+=__SIZEOF_POINTER__ == 8 ? 160 : 144;LinkPobj(p);p->id=id;return p;}
#else
PolyObject *NewPobject(unsigned short id) {PolyObject *p=(PolyObject*)pGobjHeap;pGobjHeap+=144;LinkPobj(p);p->id=id;return p;}
#endif
