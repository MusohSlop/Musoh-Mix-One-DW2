#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef struct { char pad[19]; unsigned char kind; } CfData;
typedef struct {
    char pad00[30];
    unsigned char pos[2];       /* 0x1e */
    char pad20[2];
    unsigned char next[2];      /* 0x22 */
    char pad24[13];
    unsigned char size;         /* 0x31 */
    char pad32[4];
    unsigned char height;       /* 0x36 */
    char pad37[21];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(CfData) data;               /* 0x4c */
#else
    CfData *data;               /* 0x4c */
#endif
} CfUnit;
extern int check_wall_and_breakable(unsigned char *, unsigned char *, int, int, int);
extern int check_field_over_unit(CfUnit *, unsigned char *, int);
extern int abs(int);
#define ABS(x) abs(x)
int check_field_cant_move(CfUnit *g, unsigned char *dest, int use_next, int unused, unsigned char mode)
{
    unsigned char pos[2];
    int result;
    int ret;
    int size;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    size = (DW2_REL(g->data)->kind == 3) ? 4 : g->size;
#else
    size = (g->data->kind == 3) ? 4 : g->size;
#endif
    ret = check_wall_and_breakable(g->pos, dest, size, g->height, mode);
    if (ret) return ret;
    result = 0;
    if (use_next) { pos[0] = g->next[0]; pos[1] = g->next[1]; }
    else { pos[0] = g->pos[0]; pos[1] = g->pos[1]; }
    if (ABS(pos[0] - dest[0]) >= 2 || ABS(pos[1] - dest[1]) >= 2) {
        result = 1;
    } else if (check_field_over_unit(g, dest, use_next)) {
        result = 1;
    }
    return result;
}
