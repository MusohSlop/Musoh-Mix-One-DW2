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
#define SCE_GS_SET_RGBAQ(r,g,b,a,q) ((u64)(r)|((u64)(g)<<8)|((u64)(b)<<16)|((u64)(a)<<24)|((u64)(q)<<32))

void IYNMake(int frame, u32 index, int x, int y, int visible)
{
    Packet *pk;
    Sprite *sp;
    int x0, x1, y0, y1, u1, v1, w;
    u64 t;

    if (index < 14) {
        iyncp->visible[index] = visible;
        pk = &iyncp->packets[frame][index];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        sp = &pk->sprite;   /* PC: no VIF quadword or GIF tag (the sprite's recorder reads its words) */
#else
        pk->tag[0] = 0x11000000;
        pk->tag[3] = 0x50000008;
        sp = &pk->sprite;
        pk->giftag[0] = VGT_TAG[0];
        pk->giftag[1] = VGT_TAG[1];
        pk->tag[1] = 0;
        pk->tag[2] = 0;
#endif
        t = sprt_tex0;
        t = (t & 0xfff8001fffffffffULL) | ((gulClutData[iynid[index].palette + 80].address >> 6) << 37);
        sp->tex0 = t;
        sp->tex1 = 4ULL | (1ULL << 3) | ((u64)iynid[index].tex1_low << 4)
                 | ((u64)iynid[index].tex1_high << 6) | (1ULL << 8) | (1ULL << 9);
        switch (index) {
        case 0:
            sp->v[0].rgba = SCE_GS_SET_RGBAQ(0, 0, iynid[0].color, 0x80, 1);
            sp->v[1].rgba = SCE_GS_SET_RGBAQ(0, 0, iynid[0].color, 0x80, 1);
            sp->v[2].rgba = SCE_GS_SET_RGBAQ(0, 0, iynid[0].color, 0x80, 1);
            sp->v[3].rgba = SCE_GS_SET_RGBAQ(0, 0, iynid[0].color, 0x80, 1);
            break;
        case 13:
            sp->v[0].rgba = SCE_GS_SET_RGBAQ(iynid[13].color, 0, 0, 0x80, 1);
            sp->v[1].rgba = SCE_GS_SET_RGBAQ(iynid[13].color, 0, 0, 0x80, 1);
            sp->v[2].rgba = SCE_GS_SET_RGBAQ(iynid[13].color, 0, 0, 0x80, 1);
            sp->v[3].rgba = SCE_GS_SET_RGBAQ(iynid[13].color, 0, 0, 0x80, 1);
            break;
        default: {
            sp->v[0].rgba = SCE_GS_SET_RGBAQ(iynid[index].color, iynid[index].color, iynid[index].color, 0x80, 1);
            sp->v[1].rgba = SCE_GS_SET_RGBAQ(iynid[index].color, iynid[index].color, iynid[index].color, 0x80, 1);
            sp->v[2].rgba = SCE_GS_SET_RGBAQ(iynid[index].color, iynid[index].color, iynid[index].color, 0x80, 1);
            sp->v[3].rgba = SCE_GS_SET_RGBAQ(iynid[index].color, iynid[index].color, iynid[index].color, 0x80, 1);
            break;
        }
        }
        if (index == 13) {
            if (iyncp->kind == 2) {
                x0 = gScreenX + (iynid[13].width + (x + iynid[13].x));
            } else {
                x0 = gScreenX + iynid[13].x + x;
            }
        } else {
            x0 = gScreenX + iynid[index].x + x;
        }
        y0 = gScreenY + iynid[index].y / gResV_div + y / gResV_div;
        w = iynid[index].width;
        y1 = y0 + iynid[index].height / gResV_div;
        sp->v[0].xyz.z = 0xffff;
        sp->v[1].xyz.z = 0xffff;
        sp->v[2].xyz.z = 0xffff;
        sp->v[3].xyz.z = 0xffff;
        sp->v[0].xyz.x = x0 * 16;
        x1 = x0 + w;
        sp->v[0].xyz.y = y0 * 16;
        sp->v[1].xyz.x = x1 * 16;
        sp->v[3].xyz.x = x1 * 16;
        sp->v[1].xyz.y = y0 * 16;
        sp->v[2].xyz.x = x0 * 16;
        sp->v[2].xyz.y = y1 * 16;
        sp->v[3].xyz.y = y1 * 16;
        x0 = iynid[index].u;
        y0 = iynid[index].v;
        w = iynid[index].u_span;
        u1 = x0 + w;
        sp->v[1].uv.u = u1 * 16;
        sp->v[3].uv.u = u1 * 16;
        sp->v[0].uv.u = x0 * 16;
        sp->v[2].uv.u = x0 * 16;
        v1 = y0 + iynid[index].v_span;
        sp->v[0].uv.v = y0 * 16;
        sp->v[1].uv.v = y0 * 16;
        sp->v[2].uv.v = v1 * 16;
        sp->v[3].uv.v = v1 * 16;
    }
}
