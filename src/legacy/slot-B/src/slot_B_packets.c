typedef unsigned long long u64;

void init_tile(u64 *packet, int mode)
{
    packet[1] = 0x180808080ULL;
    packet[0] = ((u64)mode << 9) | 0x146;
}

void init_spritex(u64 *packet, u64 texture, int mode)
{
    packet[0] = texture;
    packet[1] = ((u64)mode << 9) | 0x156;
    packet[2] = 0x180808080ULL;
}

void init_flat3(u64 *packet, int mode)
{
    packet[1] = 0x180808080ULL;
    packet[3] = 0x180808080ULL;
    packet[5] = 0x180808080ULL;
    packet[0] = ((u64)mode << 9) | 0x143;
}

void init_gour(u64 *packet, int mode)
{
    packet[1] = 0x180808080ULL;
    packet[3] = 0x180808080ULL;
    packet[5] = 0x180808080ULL;
    packet[7] = 0x180808080ULL;
    packet[0] = ((u64)mode << 9) | 0x14c;
}

void init_square(u64 *packet, int mode)
{
    packet[1] = 0x180808080ULL;
    packet[3] = 0x180808080ULL;
    packet[5] = 0x180808080ULL;
    packet[7] = 0x180808080ULL;
    packet[9] = 0x180808080ULL;
    packet[0] = ((u64)mode << 9) | 0x142;
}

void init_gourtex3(u64 *packet, u64 texture, int mode)
{
    packet[2] = 0x180808080ULL;
    packet[5] = 0x180808080ULL;
    packet[8] = 0x180808080ULL;
    packet[0] = texture;
    packet[1] = ((u64)mode << 9) | 0x15c;
}

void init_gourtex(u64 *packet, u64 texture, int mode)
{
    packet[2] = 0x180808080ULL;
    packet[5] = 0x180808080ULL;
    packet[8] = 0x180808080ULL;
    packet[11] = 0x180808080ULL;
    packet[0] = texture;
    packet[1] = ((u64)mode << 9) | 0x15c;
}
