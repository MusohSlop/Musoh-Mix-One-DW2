/* faceanim.c: InitFaceAnim */
typedef struct FaceAnim {
    float current;          /* 0x00 */
    float target;           /* 0x04 */
    int *data;              /* 0x08 */
    int interpolated;       /* 0x0c */
    int start;              /* 0x10 */
    int end;                /* 0x14 */
    char *schedule;         /* 0x18 */
    char buffer[4];         /* 0x1c */
} FaceAnim;

typedef struct FaceAnimSet {
    FaceAnim part[4];
    int count;              /* 0x80 */
} FaceAnimSet;

typedef struct FaceMotionData {
    int clip_count;
    int clip_size[0];
} FaceMotionData;

void InitFaceAnim(FaceAnimSet *set, int count, FaceMotionData *data)
{
    int i, j, offset;
    int *size;
    int none;
    FaceAnim *anim;

    for (i = 0; i < 4; i++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        anim = (FaceAnim *)((i << 5) + (__UINTPTR_TYPE__)set);
#else
        anim = (FaceAnim *)((i << 5) + (unsigned int)set);
#endif
        offset = (data->clip_count + 4) / 4 * 16;
        if (i > 0) {
            /* FAKEMATCH: the rounding of `(size + 15) / 16 * 16` is written out with its -1 in a local
               so that the -1 is set before the other two loop variables. */
            none = -1;
            size = data->clip_size;
            j = i;
            do {
                {
                    int bytes = *size + 15;
                    int rounded = bytes, aligned;
                    if (bytes <= none)
                        rounded = bytes + 15;
                    aligned = (rounded >> 4) * 16;
                    /* FAKEMATCH: loop notes; they even out the sched2 dependent counts of the two
                       insns in front of the conditional move. */
                    do {} while (0);
                    offset += aligned;
                }
            /* FAKEMATCH: the arm is never taken (never is 0 or 1). combine folds its test, but the
               dead backward goto is still there when cc1's short-loop pass runs, which pads it with
               the original's one NOP; jump2 then deletes the arm. The original is the plain loop. */
            again:
                {
                    int never = offset != 0;
                    if (never & 2) {
                        data->clip_count = 0;
                        anim->interpolated = 0;
                        size = 0;
                        j = 0;
                        goto again;
                    }
                }
                j--;
                size++;
            } while (j != 0);
        }
        anim->current = 0.0f;
        anim->target = 0.0f;
        anim->interpolated = 0;
        anim->data = (int *)data + offset / 4;
        switch (i) {
        case 0:
            anim->start = 38;
            anim->end = 38;
            break;
        case 1:
            anim->start = 35;
            anim->end = 37;
            break;
        case 2:
            anim->start = 39;
            anim->end = 40;
            break;
        case 3:
            anim->start = 34;
            anim->end = 34;
            break;
        default:
            anim->start = 34;
            anim->end = 34;
            break;
        }
        anim->schedule = anim->buffer;
        anim->buffer[0] = 0;
    }
    set->count = count;
}
