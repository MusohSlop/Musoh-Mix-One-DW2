typedef unsigned long long u64;
typedef unsigned u32;
typedef unsigned int u128 __attribute__((mode(TI)));
union Quad { u128 all; u64 values[2]; u32 words[4]; };
struct Vertex { unsigned short x, y; u32 z; };
struct Tile { union Quad tag, primitive; struct Vertex point[2]; };
struct Environment { union Quad header, giftag, zbuffer; struct Tile tile; };
extern struct Environment Brief_stgenv;
extern volatile int gScreenX, gScreenY, gResH, gResV;
extern void init_tile_tag(u64 *, int);

void init_renew_zbuff_env(void)
{
    union Quad *packet = &Brief_stgenv.header;
    struct Tile *tile;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: no VIF quadword or GIF tag (d2s_ref_zbuff records TEST_2 and the tile from their words) */
    packet += 2;
#else
    packet->all = (u128){0};
    packet->words[0] = 0x11000000;
    packet->words[3] = 0x50000005;
    ++packet;
    packet->values[0] = 0x1000000000000001ULL;
    packet->values[1] = 14;
    ++packet;
#endif
    packet->values[0] = 0x32001;
    packet->values[1] = 72;
    ++packet;
    init_tile_tag(packet->values, 1);
    tile = (struct Tile *)packet;
    tile->point[0].x = gScreenX * 16;
    tile->point[0].y = gScreenY * 16;
    tile->point[1].x = (gScreenX + gResH) * 16;
    tile->point[1].y = (gScreenY + gResV) * 16;
    tile->point[0].z = 1;
    tile->point[1].z = 1;
}
