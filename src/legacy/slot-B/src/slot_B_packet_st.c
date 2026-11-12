typedef unsigned long long u64;
void init_gourtex_st(u64 *packet, u64 texture, int mode)
{
    float q;
    u64 rgbaq;
    q = 1.0f;
    /* Preserve the float representation in the packet Q field. */
    rgbaq = ((u64)*(unsigned int *)&q << 32) | 0x80808080;
    packet[3] = rgbaq;
    packet[6] = rgbaq;
    packet[9] = rgbaq;
    packet[12] = rgbaq;
    packet[0] = texture;
    packet[1] = ((u64)mode << 9) | 0x5c;
}
