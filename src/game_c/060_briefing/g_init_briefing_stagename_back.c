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
    init_gour(p, 1);
    p->rgbaq = edge;
    p->vertex[0].rgbaq = edge;
    p->vertex[1].rgbaq = centre;
    p->vertex[2].rgbaq = edge;
    p->vertex[0].x = v[0]; p->vertex[0].y = v[2]; p->vertex[0].z = 0xfff8;
    p->vertex[1].x = side; p->vertex[1].y = v[1]; p->vertex[1].z = 0xfff8;
    p->vertex[2].x = v[0]; p->vertex[2].y = v[1]; p->vertex[2].z = 0xfff8;
    p->vertex[3].x = v[0]; p->vertex[3].y = v[3]; p->vertex[3].z = 0xfff8;
}

void g_init_briefing_stagename_back(GourPacket *packet)
{
    int v[4];
    int left, right;
    u64 edge = GS_SET_RGBAQ(0x50, 0x50, 0x50, 0x40, 1);
    u64 centre = GS_SET_RGBAQ(0x80, 0x80, 0xb0, 0x80, 1);

    v[0] = (bf_stageXY[0] + (bf_stageXY[2] >> 1) + gScreenX) * 16;
    v[1] = ((bf_stageXY[1] + (bf_stageXY[3] >> 1)) / gResV_div + gScreenY) * 16;
    v[2] = ((bf_stageXY[1] - 12) / gResV_div + gScreenY) * 16;
    v[3] = ((bf_stageXY[1] + bf_stageXY[3] + 12) / gResV_div + gScreenY) * 16;
    left = (bf_stageXY[0] + (gScreenX - 20)) * 16;
    right = (bf_stageXY[0] + bf_stageXY[2] + (gScreenX + 20)) * 16;
    set_name_back(&packet[0], v, left, edge, centre);
    set_name_back(&packet[1], v, right, edge, centre);
}
