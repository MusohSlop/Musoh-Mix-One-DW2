/* inpyn.c: scale ("shinpuku") animation of one dialog element sprite. Layout from InpYNPut (E271). */
typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct { short x, y; int z; } XYZ;
typedef struct { u64 rgba, uv; XYZ xyz; } Vertex;
typedef struct { u64 tex0, tex1; Vertex vertex[4]; } Sprite;
typedef struct { u64 header[4]; Sprite sprite; } Packet;
typedef struct { int active, type; int x, y, v2, v3, v4, v5, period, time; } Anim;
typedef struct {
    char prefix[0x140];
    Packet packets[2][14];
    u32 state;
    char gap[0x11c];
    u32 time;
    int x, y;
    Anim animation[14][2];
    int visible[14];
} Dialog;

typedef struct {
    int prefix[3];
    int x, y, width, height;
    int suffix[5];
} Image;

extern Dialog *iyncp;
extern Image iynid[14];
extern volatile int gScreenX, gScreenY, gResV_div;

void InpYNPutAnimeShinpuku(int frame, u32 index, Anim *a, u64 *packet)
{
    Sprite *draw = (Sprite *)packet;
    int x, y;

    if (index < 14 && iyncp->visible[index] && a->active) {
        if (a->time < a->period / 2) {
            int right, bottom;

            int animated_x = gScreenX + a->x;
            int dialog_x = iyncp->x + iynid[index].x;
            int animated_y = gScreenY + a->y / gResV_div;
            int dialog_y = iyncp->y / gResV_div + iynid[index].y / gResV_div;

            x = animated_x + dialog_x;
            y = animated_y + dialog_y;
            right = x + iynid[index].width;
            bottom = y + iynid[index].height / gResV_div;
            draw->vertex[0].xyz.z = 0xffff;
            draw->vertex[0].xyz.x = x * 16;
            draw->vertex[1].xyz.x = right * 16;
            draw->vertex[1].xyz.z = 0xffff;
            draw->vertex[2].xyz.z = 0xffff;
            draw->vertex[2].xyz.x = x * 16;
            draw->vertex[3].xyz.x = right * 16;
            draw->vertex[3].xyz.z = 0xffff;
            draw->vertex[1].xyz.y = draw->vertex[0].xyz.y = y * 16;
            draw->vertex[3].xyz.y = draw->vertex[2].xyz.y = bottom * 16;
        }
        a->time = (a->time + 1) % (a->period <= 0 ? 1 : a->period);
    }
}
