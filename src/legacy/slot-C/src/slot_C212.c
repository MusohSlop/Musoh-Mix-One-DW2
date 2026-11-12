typedef struct Vertex{short x,y;unsigned z;char tail[16];}Vertex;
typedef struct VertexSheet{char head[32];Vertex vertices[4];}VertexSheet;
void SHEET_VERTEXsetXYZ(VertexSheet*p,int i,int x,int y,unsigned z){p->vertices[i].x=x;p->vertices[i].z=z;p->vertices[i].y=y;}
typedef unsigned long long U64;
typedef struct Packet{char head[32];U64 mode,tex;char tail[96];}Packet;
typedef struct Sheet{char head[16];Packet packets[2];char tail[202];unsigned short fog;}Sheet;
static inline void Fog(Packet*q){if(q->tex)q->mode=0x27c;else q->mode=0x26c;}
void set_fog_sheet_obj(Sheet*p){unsigned i;p->fog=0;for(i=0;i<2;i++)Fog(&p->packets[i]);}