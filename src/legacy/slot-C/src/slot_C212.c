typedef struct Vertex{short x,y;unsigned z;char tail[16];}Vertex;
typedef struct VertexSheet{char head[32];Vertex vertices[4];}VertexSheet;
void SHEET_VERTEXsetXYZ(VertexSheet*p,int i,int x,int y,unsigned z){p->vertices[i].x=x;p->vertices[i].z=z;p->vertices[i].y=y;}
typedef unsigned long long U64;
typedef struct Packet{char head[32];U64 mode,tex;char tail[96];}Packet;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the list node's next and prev pointers named, the packets 16-aligned (029_effect.h) */
typedef struct Sheet{char head[8];void *dw2_p8[2];char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Packet packets[2];char tail[202];unsigned short fog;}Sheet;
#else
typedef struct Sheet{char head[16];Packet packets[2];char tail[202];unsigned short fog;}Sheet;
#endif
static inline void Fog(Packet*q){if(q->tex)q->mode=0x27c;else q->mode=0x26c;}
void set_fog_sheet_obj(Sheet*p){unsigned i;p->fog=0;for(i=0;i<2;i++)Fog(&p->packets[i]);}