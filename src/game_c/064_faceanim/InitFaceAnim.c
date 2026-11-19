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
    FaceAnim *anim;

    for (i = 0; i < 4; i++) {
        anim = (FaceAnim *)((i << 5) + (unsigned int)set);
        offset = (data->clip_count + 4) / 4 * 16;
        for (j = 0; j < i; j++) {
            offset += (data->clip_size[j] + 15) / 16 * 16;
            /* FAKEMATCH: loop notes keep sched2 from hoisting the counter decrement above the body. */
            do {} while (0);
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
