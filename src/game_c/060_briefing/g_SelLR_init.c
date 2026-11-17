/* briefing.c: g_SelLR_init */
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
typedef struct SelPos {
    short x, y;
    char pad[14];
} SelPos;

extern u64 GR_TAG[2];
extern int selgifcnt;
extern volatile int gScreenX, gScreenY, gResV_div;
extern void init_gour(GourPacket *packet, int count);

void g_SelLR_init(u64 *tag, GourPacket *gour, SelPos *pos, int count, int z)
{
    int i;
    int x, x0, x2, y0, y1, y3;

    tag[0] = GR_TAG[0] + count;
    selgifcnt = count >> 1;
    tag[1] = GR_TAG[1];
    for (i = 0; i < count; i++) {
        init_gour(gour, 1);
        x = gScreenX;
        if (i >= selgifcnt) {
            x += pos->x + 16;
        } else {
            x += pos->x;
        }
        if (i < selgifcnt) {
            x0 = (x + 16) * 16;
        } else {
            x0 = x * 16;
        }
        if (i < selgifcnt) {
            x2 = x * 16;
        } else {
            x2 = (x + 16) * 16;
        }
        y0 = pos->y / gResV_div;
        gour->vertex[0].x = x0;
        gour->vertex[0].z = z;
        gour->vertex[0].y = (y0 + gScreenY) * 16;
        y1 = ((pos->y + 16) / gResV_div + gScreenY) * 16;
        y3 = ((pos->y + 32) / gResV_div + gScreenY) * 16;
        gour->vertex[2].x = x2;
        gour->vertex[3].x = gour->vertex[1].x = gour->vertex[0].x;
        gour->vertex[1].z = z;
        gour->vertex[2].z = z;
        gour->vertex[3].z = z;
        gour->vertex[2].rgbaq = 1ULL << 32;
        gour->vertex[1].rgbaq = 1ULL << 32;
        gour->vertex[0].rgbaq = 1ULL << 32;
        gour->rgbaq = 1ULL << 32;
        gour->vertex[2].y = y1;
        gour->vertex[3].y = y3;
        gour->vertex[1].y = y1;
        pos++;
        gour++;
    }
}
