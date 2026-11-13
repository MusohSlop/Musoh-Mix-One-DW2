/* faceanim.c: InitFaceAnim */
typedef struct FaceAnim {
    int current;            /* 0x00 */
    int target;             /* 0x04 */
    int *data;              /* 0x08 */
    int elapsed;            /* 0x0c */
    int start;              /* 0x10 */
    int end;                /* 0x14 */
    char *schedule;         /* 0x18 */
    char buffer[4];         /* 0x1c */
} FaceAnim;

typedef struct FaceAnimSet {
    FaceAnim part[4];
    int face;               /* 0x80 */
} FaceAnimSet;

void InitFaceAnim(FaceAnimSet *set, int face, int *data)
{
    int i, j, offset;
    FaceAnim *anim;

    for (i = 0; i < 4; i++) {
        anim = set->part + i;
        offset = (data[0] + 4) / 4 * 16;
        for (j = 0; j < i; j++) {
            offset += (data[j + 1] + 15) / 16 * 16;
        }
        anim->current = 0;
        anim->target = 0;
        anim->elapsed = 0;
        anim->data = data + offset / 4;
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
    set->face = face;
}
