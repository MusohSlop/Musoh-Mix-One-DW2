/* stage.c: close_stage_base_data */
typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned long long u64;
typedef union {
    u128 q;
    u64 l[2];
    unsigned int w[4];
} Quad;
typedef struct {
    int a, b;
    unsigned int *last;
    int d;
    Quad *start;
} PacketInfo;

extern PacketInfo Pinf;
extern int Blk_num;
extern Quad *sceVif1PkReserve(void *packet, int qwc);

void close_stage_base_data(void *packet)
{
    Quad *p = Pinf.start;
    Quad *end = sceVif1PkReserve(packet, 4);
    int size = end - p;

    Pinf.last[20] |= 0x8000;
    p->q = (u128){0};
    p->w[0] = size | 0x10000000;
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
