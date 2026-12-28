/* Disc geometry shared by the launcher, the host and all disc readers. */
#ifndef DW2_DISC_GEOMETRY_H
#define DW2_DISC_GEOMETRY_H

static inline int dw2_primary_descriptor(const unsigned char *sector)
{
    return sector[0] == 1 && sector[1] == 'C' && sector[2] == 'D' &&
           sector[3] == '0' && sector[4] == '0' && sector[5] == '1';
}

/* 128 raw sectors and 147 ISO sectors occupy exactly the same number of
   bytes. Probe sector 16 in both layouts when length alone cannot decide.
   The host always needs the descriptor to look up the boot filename.
   Runtime readers pass NULL and skip the probe for unambiguous lengths.
   Return 1 for raw, 0 for ISO, or -1 if the image cannot be identified. */
static inline int dw2_disc_geometry(long long bytes, void *file,
                                   int (*sector)(void *, int, unsigned int, unsigned char *),
                                   unsigned char *descriptor)
{
    unsigned char scratch[2048];
    int raw = bytes % 2352 == 0;
    int ambiguous = raw && bytes % 2048 == 0;
    if (bytes <= 0) return -1;
    if (!descriptor && !ambiguous) return raw;
    if (!descriptor) descriptor = scratch;
    if (sector(file, raw, 16, descriptor) && dw2_primary_descriptor(descriptor))
        return raw;
    if (ambiguous && sector(file, 0, 16, descriptor) && dw2_primary_descriptor(descriptor))
        return 0;
    return -1;
}

#endif
