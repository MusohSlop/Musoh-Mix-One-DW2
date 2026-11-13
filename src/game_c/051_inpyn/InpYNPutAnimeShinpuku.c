/* inpyn.c: scale ("shinpuku") animation of one dialog element sprite. Layout from InpYNPut (E271). */
typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct { char header[32]; u64 body[14]; } Packet;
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
typedef struct { short x, y; int z; int pad[4]; } Vertex;   /* 24-byte GS XYZ2 block */

extern Dialog *iyncp;
extern int iynid[14][12];
extern volatile int gScreenX, gScreenY, gResV_div;

void InpYNPutAnimeShinpuku(int frame, u32 index, Anim *a, u64 *packet)
{
    Vertex *v = (Vertex *)((char *)packet + 0x20);
    int *id;
    int x, y;

    if (index < 14 && iyncp->visible[index] && a->active) {
        if (a->time < a->period / 2) {
            id = iynid[index];
            x = gScreenX + a->x + (iyncp->x + id[3]);
            y = gScreenY + a->y / gResV_div + (iyncp->y / gResV_div + id[4] / gResV_div);
            v[0].x = x * 16;
            v[0].y = y * 16;
            v[0].z = 0xffff;
            v[1].x = (x + id[5]) * 16;
            v[1].y = y * 16;
            v[1].z = 0xffff;
            y += id[6] / gResV_div;
            v[2].x = x * 16;
            v[2].y = y * 16;
            v[2].z = 0xffff;
            v[3].x = (x + id[5]) * 16;
            v[3].y = y * 16;
            v[3].z = 0xffff;
        }
        a->time = (a->time + 1) % (a->period <= 0 ? 1 : a->period);
    }
}
