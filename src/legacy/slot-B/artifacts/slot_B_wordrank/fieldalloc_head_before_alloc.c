#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct FobjHeader {struct FobjHeader *prev,*next;int id,block_count;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char unknown[0x20];void *flag;int unknown2;void *data;int count;} FobjHeader;
#else
typedef struct FobjHeader {struct FobjHeader *prev,*next;int id;unsigned char unknown[0x24];int flag;void *unknown2,*data;int count;} FobjHeader;
#endif
typedef struct VertexHeader VertexHeader;
typedef struct FieldObjects {FobjHeader *fobj;void *unknown[4];VertexHeader *vertex;void *line,*uline;} FieldObjects;
extern FieldObjects fieldObj[16][16];
extern unsigned char *pFobjHeap;
static inline void *alloc_fobj(int size){pFobjHeap+=size;return pFobjHeap-size;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern VertexHeader *LinkVertex(VertexHeader *,VertexHeader *,int);   /* as defined */
#else
extern VertexHeader *LinkVertex(VertexHeader *,VertexHeader *);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern FobjHeader *LinkFobj(FobjHeader *,FobjHeader *,unsigned int);   /* as defined */
#else
extern FobjHeader *LinkFobj(FobjHeader *,FobjHeader *);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
VertexHeader *NewVertexHeader(int column,int row,int id){   /* PC: the id its callers pass, which LinkVertex reads (the EE left it in $a2) */
#else
VertexHeader *NewVertexHeader(int column,int row){
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
FieldObjects *f=(FieldObjects *)((unsigned char *)fieldObj+(column*(__SIZEOF_POINTER__ == 8 ? 64 : 32)+row*(__SIZEOF_POINTER__ == 8 ? 1024 : 512)));VertexHeader *head=f->vertex;VertexHeader *p=alloc_fobj(__SIZEOF_POINTER__ == 8 ? 32 : 16);f->vertex=LinkVertex(head,p,id);return p;}
#else
FieldObjects *f=(FieldObjects *)((unsigned char *)fieldObj+(column*32+row*512));VertexHeader *head=f->vertex;VertexHeader *p=alloc_fobj(16);f->vertex=LinkVertex(head,p);return p;}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
FobjHeader *NewFobjHeader(int column,int row,int id){   /* PC: the id its callers pass, which LinkFobj reads (the EE left it in $a2) */
#else
FobjHeader *NewFobjHeader(int column,int row){
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
FieldObjects *f=(FieldObjects *)((unsigned char *)fieldObj+(column*(__SIZEOF_POINTER__ == 8 ? 64 : 32)+row*(__SIZEOF_POINTER__ == 8 ? 1024 : 512)));FobjHeader *head=f->fobj;FobjHeader *p=alloc_fobj(__SIZEOF_POINTER__ == 8 ? 96 : 64);p->flag=0;f->fobj=LinkFobj(head,p,id);return p;}
#else
FieldObjects *f=(FieldObjects *)((unsigned char *)fieldObj+(column*32+row*512));FobjHeader *head=f->fobj;FobjHeader *p=alloc_fobj(64);p->flag=0;f->fobj=LinkFobj(head,p);return p;}
#endif
