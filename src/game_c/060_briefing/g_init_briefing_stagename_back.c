/* briefing.c: g_init_briefing_stagename_back */
typedef unsigned long long u64;
typedef unsigned short u16;

typedef struct GourVertex {
    u16 x, y;
    int z;
    u64 rgbaq;              /* colour of the next vertex */
} GourVertex;
typedef struct GourPacket {
    u64 tag;
    u64 rgbaq;              /* colour of vertex 0 */
    GourVertex vertex[4];
} GourPacket;

#define GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))

extern short bf_stageXY[];           /* x, y, w, h */
extern volatile int gScreenX, gScreenY, gResV_div;
extern void init_gour(GourPacket *packet, int count);

static __inline__ void set_name_back(GourPacket *p, int *v, int side, u64 edge, u64 centre)
{
    u16 x,y,top,bottom;
    init_gour(p, 1);
    x=v[0];y=v[1];top=v[2];bottom=v[3];
    p->vertex[0].x = x; p->vertex[0].y = top; p->vertex[0].z = 0xfff8;
    p->vertex[1].x = side; p->vertex[1].y = y; p->vertex[1].z = 0xfff8;
    p->vertex[2].x = x; p->vertex[2].y = y; p->vertex[2].z = 0xfff8;
    p->vertex[3].x = x; p->vertex[3].y = bottom; p->vertex[3].z = 0xfff8;
    p->rgbaq = edge;
    p->vertex[0].rgbaq = edge;
    p->vertex[1].rgbaq = centre;
    p->vertex[2].rgbaq = edge;

}

static __inline__ int StageX(int x, int delta) { int origin = gScreenX + delta; return (x + origin) * 16; }
void g_init_briefing_stagename_back(GourPacket *packet)
{
    int v[4];
    int left, right, xcenter, ycenter, top, bottom;
    u64 edge = GS_SET_RGBAQ(0x50, 0x50, 0x50, 0x40, 1);
    u64 centre = GS_SET_RGBAQ(0x80, 0x80, 0xb0, 0x80, 1);

    xcenter = StageX(bf_stageXY[0] + (bf_stageXY[2] >> 1), 0);
    ycenter = ((bf_stageXY[1] + (bf_stageXY[3] >> 1)) / gResV_div + gScreenY) * 16;
    top = ((bf_stageXY[1] - 12) / gResV_div + gScreenY) * 16;
    bottom = ((bf_stageXY[1] + bf_stageXY[3] + 12) / gResV_div + gScreenY) * 16;
    left = StageX(bf_stageXY[0], -20);
    right = StageX(bf_stageXY[0] + bf_stageXY[2], 20);
    v[0]=xcenter;v[1]=ycenter;v[2]=top;v[3]=bottom;
    set_name_back(packet, v, left, edge, centre);
    packet++;
    set_name_back(packet, v, right, edge, centre);
}
