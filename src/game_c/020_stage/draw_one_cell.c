/* stage.c: draw_one_cell */
typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned long long u64;
typedef union {
    u128 q;
    u64 l[2];
    unsigned int w[4];
} Quad;
typedef struct {
    int a, b;
    Quad *last;
    int d;
    Quad *start;
} PacketInfo;
typedef struct CellVertex {
    float x, y, z, h;
    unsigned char r, g, b, pad13;
    unsigned short tex;
    unsigned short pad16;
} CellVertex;                       /* 24 bytes; a cell row holds 161 */
typedef struct StageTexInfo {
    int id, pad4;
    u64 tex0;
    float uv[4][2];
} StageTexInfo;

extern PacketInfo Pinf;
extern int Blk_num;
extern StageTexInfo *Stg_texinfp;
extern u64 Stg_tex0_buff[];
extern Quad *sceVif1PkReserve(void *packet, int qwc);

/* Same body as init_stbase_head; inlined here in the original. */
static __inline__ Quad *stage_base_head(void *packet, int addr)
{
    Quad *p = sceVif1PkReserve(packet, 24);
    unsigned int unpack;

    p[0].q = (u128){0};
    unpack = Pinf.b | 0x6c000000;
    p[0].w[3] = unpack | 0x58000;
    p[1].q = (u128){0};
    p[2].l[0] = 0x1000000000000002ULL;
    p[2].l[1] = 14;
    p[3].q = (u128){0};
    p[4].q = (u128){0};
    p[5].l[0] = addr | (0xc479ULL << 46);
    p[5].l[1] = 0x412;
    p[1].w[1] = 1;
    p[1].w[0] = 1;
    p[3].w[2] = 9;
    p[4].w[2] = 7;
    Pinf.last = p;
    Pinf.b += 5;
    return p;
}

static inline void FlushCells(void *packet)
{
    Quad *p = Pinf.start;
    Quad *end = sceVif1PkReserve(packet, 4);
    int size = end - p;
    unsigned int tag = size | 0x10000000;
    ((unsigned int *)Pinf.last)[20] |= 0x8000;
    p->q = (u128){0};
    p->w[0] = tag;
    p->w[3] = 0x01000404;
    p++;
    p->q = (u128){0};
    p->w[3] = 0x6c018000;
    p++;
    p->q = (u128){0};
    p->w[0] = Blk_num;
    end->q = (u128){0};
    end->w[0] = 0x17000000;
    Blk_num = 0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* the batch drawn without the vector unit (port/src/native_stage.c) */
        extern void dw2_native_cells(void *, void *);
        dw2_native_cells(Pinf.start, end);
    }
#endif
}

void draw_one_cell(CellVertex *v0, float *pos, void *packet)
{
    CellVertex *v1 = v0 + 161;
    float z = pos[2];
    float x = pos[0];
    StageTexInfo *tex = Stg_texinfp;
    Quad *head;
    unsigned int *q;
    float *xyz, *top, *rgb, *uv;
    int i;

    tex += v0->tex;
    if (!Blk_num) {
        Pinf.start = sceVif1PkReserve(packet, 12);
        Pinf.b = 1;
    }
    head = stage_base_head(packet, 4);
    q = (unsigned int *)sceVif1PkReserve(packet, 48);
    q[0] = Pinf.b | 0x68088000;
    xyz = (float *)(q + 1);
    top = (float *)(q + 13);
    Pinf.b += 8;
    q += 25;
    q[0] = Pinf.b | 0x68048000;
    rgb = (float *)(q + 1);
    Pinf.b += 4;
    q += 13;
    q[0] = Pinf.b | 0x64048000;
    uv = (float *)(q + 1);
    Pinf.b += 4;
    q += 9;
    q[0] = 0;
    Blk_num++;
    head[3].l[0] = tex->tex0;
    head[4].l[0] = Stg_tex0_buff[tex->id];
    for (i = 0; ; ) {
        xyz[0] = x;
        xyz[1] = v0->h;
        xyz[2] = z;
        xyz += 3;
        top[0] = v0->x;
        top[1] = v0->y;
        top[2] = v0->z;
        top += 3;
        uv[0] = tex->uv[i * 2][0];
        uv[1] = tex->uv[i * 2][1];
        uv += 2;
        rgb[0] = v0->r;
        rgb[1] = v0->g;
        rgb[2] = v0->b;
        rgb += 3;
        v0++;
        xyz[0] = x;
        xyz[1] = v1->h;
        xyz[2] = z + 500.0f;
        xyz += 3;
        top[0] = v1->x;
        top[1] = v1->y;
        top[2] = v1->z;
        top += 3;
        uv[0] = tex->uv[i * 2 + 1][0];
        uv[1] = tex->uv[i * 2 + 1][1];
        uv += 2;
        rgb[0] = v1->r;
        rgb[1] = v1->g;
        rgb[2] = v1->b;
        rgb += 3;
        v1++;
        if (++i >= 2)
            break;
        x += 500.0f;
    }
    if ((unsigned int)(Pinf.b + 21) > 262) {
        FlushCells(packet);
    }
}
