/* Fire chips falling: each group holds four chips (position, velocity, alpha). */
typedef struct FireChip {
    float position[4];
    float velocity[4];
    int pad20[3];
    int alpha;              /* 0x2c */
} FireChip;

typedef struct FireChipGroup {
    char head[32];
    FireChip chip[4];
} FireChipGroup;            /* 0xe0 */

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a vu1-part-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20 on x86-64 */
typedef struct FireChipPtcl {
    char prefix[8];
    void *dw2_next, *dw2_prev;
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char dw2_prefix10[0xa0];
    FireChipGroup group[11];    /* 0xb0 */
    char padab0[0xa0];
    unsigned short alpha;       /* 0xaf0 */
    unsigned short life;        /* 0xaf2 */
    unsigned short count;       /* 0xaf4 */
    char padaf6[6];
    float gravity;              /* 0xafc */
    float speed;                /* 0xb00 */
    char padb04[0x3c];
    int limit;                  /* 0xb40 */
} FireChipPtcl;
#else
typedef struct FireChipPtcl {
    char prefix[0xb0];
    FireChipGroup group[11];    /* 0xb0 */
    char padab0[0xa0];
    unsigned short alpha;       /* 0xaf0 */
    unsigned short life;        /* 0xaf2 */
    unsigned short count;       /* 0xaf4 */
    char padaf6[6];
    float gravity;              /* 0xafc */
    float speed;                /* 0xb00 */
    char padb04[0x3c];
    int limit;                  /* 0xb40 */
} FireChipPtcl;
#endif

extern int g_bEventNow;
extern void UnlinkList(void *);
extern void sceVu0ScaleVector(float *, float *, float);

void _ControlPtclFireChipDown(FireChipPtcl *ptcl)
{
    FireChipGroup *group;
    FireChip *chip;
    int i, j;

    if (!g_bEventNow) {
        UnlinkList(ptcl);
        return;
    }
    if (!ptcl->life) {
        UnlinkList(ptcl);
        return;
    }
    if (ptcl->life < ptcl->limit)
        ptcl->alpha = ptcl->alpha > 8 ? ptcl->alpha - 8 : 0;
    ptcl->life--;
    for (i = 0; i < ptcl->count; i++) {
        group = &ptcl->group[i];
        for (j = 0; j < 4; j++) {
            chip = &group->chip[j];
            sceVu0ScaleVector(chip->velocity, chip->velocity, 0.95f);
            chip->velocity[1] += ptcl->gravity * 0.2f;
            chip->alpha = ptcl->alpha;
            chip->position[0] += chip->velocity[0] * ptcl->speed;
            chip->position[1] += chip->velocity[1] * ptcl->speed;
            chip->position[2] += chip->velocity[2] * ptcl->speed;
        }
    }
}
