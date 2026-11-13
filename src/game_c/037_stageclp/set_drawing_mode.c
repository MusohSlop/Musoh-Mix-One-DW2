/* stageclp.c: set_drawing_mode
 * code: 8 corners x 6 clip flags (VU0 CLIP register, 6 bits per corner). */
typedef unsigned long long u64;

#define CLIP_ALL(bit) (0x041041041041ULL << (bit))

int set_drawing_mode(u64 code, u64 code2, int flags)
{
    int mode = 0;

    if ((code | ~CLIP_ALL(4)) != ~0ULL && (code | ~CLIP_ALL(5)) != ~0ULL &&
        (code | ~CLIP_ALL(0)) != ~0ULL && (code | ~CLIP_ALL(1)) != ~0ULL &&
        (code | ~CLIP_ALL(2)) != ~0ULL && (code | ~CLIP_ALL(3)) != ~0ULL) {
        if ((code & CLIP_ALL(5)) && code2)
            mode = (flags & 0x1000) ? 1 : 2;
        else if ((code & CLIP_ALL(0)) && (code2 & CLIP_ALL(0)))
            mode = (flags & 0x1000) ? 1 : 2;
        else if ((code & CLIP_ALL(1)) && (code2 & CLIP_ALL(1)))
            mode = (flags & 0x1000) ? 1 : 2;
        else if ((code & CLIP_ALL(2)) && (code2 & CLIP_ALL(2)))
            mode = (flags & 0x1000) ? 1 : 2;
        else if ((code & CLIP_ALL(3)) && (code2 & CLIP_ALL(3)))
            mode = (flags & 0x1000) ? 1 : 2;
        else
            mode = 1;
    }
    return mode;
}
