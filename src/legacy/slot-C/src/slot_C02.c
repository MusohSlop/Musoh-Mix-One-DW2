#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
/* Exact: set_locus_tex_on. The fixed 0x70003ffc read is PS2 scratchpad. */
typedef unsigned long long LocusBits;

typedef struct {
    unsigned char header[0x50];
    LocusBits flags;
    unsigned char gap[8];
    unsigned int packets[34][12];
} LocusBuffer;
typedef struct {
    unsigned char header[0x120];
    LocusBuffer buffers[2];
    unsigned char pad[4];
    unsigned char color[3];
} LocusObject;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the word keeps the strip's PRIM by itself (InitLocusData; read by name by the trail's recorder,
   include/dw2_setprim_rec.h d2s_ref_locus): its texture bit (TME) is bit 4, not bit 51 of a GIF tag's word */
void set_locus_tex_on(LocusObject *object, int enabled)
{
    int frame = DW2_FRAME_PARITY;
    LocusBuffer *buffer = &object->buffers[frame];
    LocusBits *flags = &buffer->flags;
    unsigned int *packet;
    int i, j;
    if (enabled) {
        if (!(*flags & (1ULL << 4))) {
            *flags |= 1ULL << 4;
            packet = &buffer->packets[0][0];
            for (i = 0; i < 17; i++) {
                for (j = 0; j < 2; j++) {
                    packet += 4;
                    packet[0] = 128;
                    packet[1] = 128;
                    packet[2] = 128;
                    packet[3] = (16 - i) * 8;
                    if (j == 0)
                        packet[3] >>= 2;
                    packet += 8;
                }
            }
        }
    } else {
        if (*flags & (1ULL << 4)) {
            *flags &= ~(1ULL << 4);
            packet = &buffer->packets[0][0];
            for (i = 0; i < 17; i++) {
                for (j = 0; j < 2; j++) {
                    packet += 4;
                    packet[0] = object->color[0];
                    packet[1] = object->color[1];
                    packet[2] = object->color[2];
                    packet[3] = (16 - i) * 2;
                    if (j == 0)
                        packet[3] >>= 2;
                    packet += 8;
                }
            }
        }
    }
}
#else
void set_locus_tex_on(LocusObject *object, int enabled)
{
    int frame = DW2_FRAME_PARITY;
    LocusBuffer *buffer = &object->buffers[frame];
    LocusBits *flags = &buffer->flags;
    unsigned int *packet;
    int i, j;
    if (enabled) {
        if (!(*flags & (1ULL << 51))) {
            *flags |= 1ULL << 51;
            packet = &buffer->packets[0][0];
            for (i = 0; i < 17; i++) {
                for (j = 0; j < 2; j++) {
                    packet += 4;
                    packet[0] = 128;
                    packet[1] = 128;
                    packet[2] = 128;
                    packet[3] = (16 - i) * 8;
                    if (j == 0)
                        packet[3] >>= 2;
                    packet += 8;
                }
            }
        }
    } else {
        if (*flags & (1ULL << 51)) {
            *flags &= ~(1ULL << 51);
            packet = &buffer->packets[0][0];
            for (i = 0; i < 17; i++) {
                for (j = 0; j < 2; j++) {
                    packet += 4;
                    packet[0] = object->color[0];
                    packet[1] = object->color[1];
                    packet[2] = object->color[2];
                    packet[3] = (16 - i) * 2;
                    if (j == 0)
                        packet[3] >>= 2;
                    packet += 8;
                }
            }
        }
    }
}
#endif
