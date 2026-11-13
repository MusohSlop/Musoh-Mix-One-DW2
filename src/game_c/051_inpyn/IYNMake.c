/* inpyn.c: build the sprite packet of dialog element `index` (m2c draft, wave 2 n5c). */
typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct { u32 tag[4]; u64 giftag[2]; u64 body[14]; } Packet;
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
typedef struct { short u, v; int pad; } UV;
typedef struct { short x, y; int z; } XYZ;
typedef struct { u64 rgba; UV uv; XYZ xyz; } Vertex;
typedef struct { u64 tex0; u64 tex1; Vertex v[4]; } Sprite;

extern Dialog *iyncp;
extern int iynid[14][12];
extern u64 VGT_TAG[2];
extern u64 sprt_tex0;
extern char *gulClutData;
extern volatile int gScreenX, gScreenY, gResV_div;

void IYNMake(int frame, u32 index, int x, int y, int visible)
{
    Packet *pk;
    Sprite *sp;
    u64 rgba;
    int x0, x1, y0, y1, u0, u1, v0, v1;

    if (index < 14) {
        iyncp->visible[index] = visible;
        pk = &iyncp->packets[frame][index];
        pk->tag[3] = 0x50000008;
        pk->giftag[0] = VGT_TAG[0];
        pk->tag[0] = 0x11000000;
        pk->tag[1] = 0;
        pk->tag[2] = 0;
        pk->giftag[1] = VGT_TAG[1];
        sp = (Sprite *)pk->body;
        sp->tex0 = (sprt_tex0 & 0xfff8001fffffffffULL)
                 | ((*(u64 *)(gulClutData + (iynid[index][11] << 5) + 0xa00) >> 6) << 37);
        sp->tex1 = ((u64)iynid[index][0] << 4) | 0x200 | (((u64)iynid[index][1] << 6) | 12) | 0x100;
        if (index == 0) {
            rgba = ((u64)iynid[0][2] << 16) | ((u64)0xc000 << 17);
        } else if (index == 13) {
            rgba = iynid[13][2] | ((u64)0xc000 << 17);
        } else {
            int c = iynid[index][2];
            rgba = c | ((u64)0x8000 << 17) | (((u64)c << 16) | ((u64)c << 8)) | ((u64)0x8000 << 16);
        }
        sp->v[0].rgba = rgba;
        sp->v[1].rgba = rgba;
        sp->v[2].rgba = rgba;
        sp->v[3].rgba = rgba;
        if (index == 13) {
            if (iyncp->kind == 2) {
                x0 = gScreenX + iynid[13][5] + (x + iynid[13][3]);
            } else {
                x0 = gScreenX + iynid[13][3] + x;
            }
        } else {
            x0 = gScreenX + iynid[index][3] + x;
        }
        x1 = x0 + iynid[index][5];
        u0 = iynid[index][7];
        u1 = u0 + iynid[index][9];
        v0 = iynid[index][8];
        v1 = v0 + iynid[index][10];
        y0 = gScreenY + iynid[index][4] / gResV_div + y / gResV_div;
        y1 = y0 + iynid[index][6] / gResV_div;
        sp->v[0].uv.u = u0 * 16;  sp->v[0].uv.v = v0 * 16;
        sp->v[0].xyz.x = x0 * 16; sp->v[0].xyz.y = y0 * 16; sp->v[0].xyz.z = 0xffff;
        sp->v[1].uv.u = u1 * 16;  sp->v[1].uv.v = v0 * 16;
        sp->v[1].xyz.x = x1 * 16; sp->v[1].xyz.y = y0 * 16; sp->v[1].xyz.z = 0xffff;
        sp->v[2].uv.u = u0 * 16;  sp->v[2].uv.v = v1 * 16;
        sp->v[2].xyz.x = x0 * 16; sp->v[2].xyz.y = y1 * 16; sp->v[2].xyz.z = 0xffff;
        sp->v[3].uv.u = u1 * 16;  sp->v[3].uv.v = v1 * 16;
        sp->v[3].xyz.x = x1 * 16; sp->v[3].xyz.y = y1 * 16; sp->v[3].xyz.z = 0xffff;
    }
}
