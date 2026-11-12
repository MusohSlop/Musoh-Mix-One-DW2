typedef struct FobjHeader {struct FobjHeader *prev,*next;int id;unsigned char unknown[0x24];int flag;void *unknown2,*data;int count;} FobjHeader;
typedef struct VertexHeader VertexHeader;
typedef struct FieldObjects {FobjHeader *fobj;void *unknown[4];VertexHeader *vertex;void *line,*uline;} FieldObjects;
extern FieldObjects fieldObj[16][16];
extern unsigned char *pFobjHeap;
static inline void *alloc_fobj(int size){pFobjHeap+=size;return pFobjHeap-size;}
extern VertexHeader *LinkVertex(VertexHeader *,VertexHeader *);
extern FobjHeader *LinkFobj(FobjHeader *,FobjHeader *);
VertexHeader *NewVertexHeader(int column,int row){FieldObjects *f=(FieldObjects *)((unsigned char *)fieldObj+(column*32+row*512));VertexHeader *head=f->vertex;VertexHeader *p=alloc_fobj(16);f->vertex=LinkVertex(head,p);return p;}
FobjHeader *NewFobjHeader(int column,int row){FieldObjects *f=(FieldObjects *)((unsigned char *)fieldObj+(column*32+row*512));FobjHeader *head=f->fobj;FobjHeader *p=alloc_fobj(64);p->flag=0;f->fobj=LinkFobj(head,p);return p;}
