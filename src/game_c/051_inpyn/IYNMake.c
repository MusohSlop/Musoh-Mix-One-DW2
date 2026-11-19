/* inpyn.c: build the sprite packet of dialog element `index` (m2c draft, wave 2 n5c). */
typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct { short u, v; int pad; } UV;
typedef struct { short x, y; int z; } XYZ;
typedef struct { u64 rgba; UV uv; XYZ xyz; } Vertex;
typedef struct { u64 tex0; u64 tex1; Vertex v[4]; } Sprite;
typedef struct { u32 tag[4]; u64 giftag[2]; Sprite sprite; } Packet;
typedef struct { int active, type; int values[8]; } Anim;
typedef struct {
    char prefix[0x140];
    Packet packets[2][14];
    u32 state;
    int mode;
    int kind;               /* 0x1108 */
    char gap[0x114];
    u32 time;
    int x, y;
    Anim animation[14][2];
    int visible[14];
} Dialog;

extern Dialog *iyncp;
typedef struct {
    int tex1_low, tex1_high, color;
    int x, y, width, height;
    int u, v, u_span, v_span, palette;
} Image;
extern Image iynid[14];
extern u64 VGT_TAG[2];
extern u64 sprt_tex0;
typedef struct { u64 address; int width, height, psm; int reserved[3]; } Palette;
extern Palette *gulClutData;
extern volatile int gScreenX, gScreenY, gResV_div;

/* GS packet color expressions are evaluated for each vertex. */
#define IYN_BLUE(color) (((u64)(color) << 16) | ((u64)0xc000 << 17))
#define IYN_RED(color) ((color) | ((u64)0xc000 << 17))
#define IYN_GRAY(color) \
    ((color) | ((u64)0x8000 << 17) | (((u64)(color) << 16) | ((u64)(color) << 8)) | ((u64)0x8000 << 16))

void IYNMake(int frame, u32 index, int x, int y, int visible)
{
    Packet *pk;
    Sprite *sp;
    int x0, x1, y0, y1, u0, u1, v0, v1;

    if (index < 14) {
        iyncp->visible[index] = visible;
        pk = &iyncp->packets[frame][index];
        pk->giftag[0] = VGT_TAG[0];
        pk->tag[0] = 0x11000000;
        pk->giftag[1] = VGT_TAG[1];
        sp = &pk->sprite;
        pk->tag[3] = 0x50000008;
        pk->tag[1] = 0;
        pk->tag[2] = 0;
        sp->tex0 = (sprt_tex0 & 0xfff8001fffffffffULL)
                 | ((gulClutData[iynid[index].palette + 80].address >> 6) << 37);
        sp->tex1 = ((u64)iynid[index].tex1_low << 4) | 0x200 | (((u64)iynid[index].tex1_high << 6) | 12) | 0x100;
        if (index == 0) {
            sp->v[0].rgba = IYN_BLUE(iynid[0].color);
            sp->v[1].rgba = IYN_BLUE(iynid[0].color);
            sp->v[3].rgba = IYN_BLUE(iynid[0].color);
            sp->v[2].rgba = IYN_BLUE(iynid[0].color);
        } else if (index == 13) {
            sp->v[0].rgba = IYN_RED(iynid[13].color);
            sp->v[1].rgba = IYN_RED(iynid[13].color);
            sp->v[2].rgba = IYN_RED(iynid[13].color);
            sp->v[3].rgba = IYN_RED(iynid[13].color);
        } else {
            int c = iynid[index].color;
            sp->v[0].rgba = IYN_GRAY(c);
            sp->v[3].rgba = IYN_GRAY(c);
            sp->v[1].rgba = IYN_GRAY(c);
            sp->v[2].rgba = IYN_GRAY(c);
        }
        if (index == 13) {
            if (iyncp->kind == 2) {
                x0 = gScreenX + iynid[13].width + (x + iynid[13].x);
            } else {
                x0 = gScreenX + iynid[13].x + x;
            }
        } else {
            x0 = gScreenX + iynid[index].x + x;
        }
        u0 = iynid[index].u;
        u1 = u0 + iynid[index].u_span;
        v0 = iynid[index].v;
        y0 = gScreenY + iynid[index].y / gResV_div + y / gResV_div;
        x1 = x0 + iynid[index].width;
        y1 = y0 + iynid[index].height / gResV_div;
        sp->v[2].xyz.x = x0 * 16;
        sp->v[0].xyz.y = y0 * 16;
        sp->v[3].uv.u = u1 * 16;
        v1 = v0 + iynid[index].v_span;
        sp->v[0].xyz.x = x0 * 16;
        sp->v[0].xyz.z = 0xffff;
        sp->v[1].uv.v = v0 * 16;
        sp->v[3].xyz.x = x1 * 16;
        sp->v[3].uv.v = v1 * 16;
        sp->v[2].uv.u = u0 * 16;
        sp->v[1].uv.u = u1 * 16;
        sp->v[3].xyz.z = 0xffff;
        sp->v[0].uv.u = u0 * 16;
        sp->v[2].xyz.y = y1 * 16;
        sp->v[1].xyz.y = y0 * 16;
        sp->v[2].uv.v = v1 * 16;
        sp->v[1].xyz.x = x1 * 16;
        sp->v[1].xyz.z = 0xffff;
        sp->v[3].xyz.y = y1 * 16;
        sp->v[2].xyz.z = 0xffff;
        sp->v[0].uv.v = v0 * 16;
    }
}
