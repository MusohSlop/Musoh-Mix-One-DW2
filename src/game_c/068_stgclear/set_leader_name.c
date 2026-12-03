#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "region.h"
#if DW2_REGION == DW2_REGION_FR
#define CL0_GROW 0x120 /* France: the Clear0 work area before the replay matrices is 288 B larger */
#elif DW2_REGION == DW2_REGION_DE
#define CL0_GROW 0x900 /* Germany: 2304 B larger */
#else
#define CL0_GROW 0
#endif
#include "042_maindata.h"
#include "068_stgclear.h"

typedef struct { int handles[50], used[50]; } FontSlots;
typedef float ReplayVector[4] __attribute__((aligned(16)));
typedef float ReplayMatrix[4][4] __attribute__((aligned(16)));

typedef struct {
    char pad[0x7820 + CL0_GROW];
    FontSlots font;
    char pad2[0x7ab0 - 0x79b0];
    ReplayMatrix matrix[54];
    ReplayVector rotation[54], position[54];
    ReplayMatrix light_matrix[54];
    float scale[54];
    int state, x, y, time, has_player;
    int counts[2];
    int replay_index[2][12], leader_font_slots[2][12], indices[2][12], ranks[2][12];
} StageClear;
extern StageClear *cl0buf;
extern const char *chara_name[256];
typedef struct {
    short x, y;
} LeaderPosition;
extern LeaderPosition cl0_leader_xy[2];
extern void g_clear_font_moji(FontSlots *, unsigned int);
extern void KWindowPutType(int), g_kWindowCol(int, int);
#if DW2_REGION >= DW2_REGION_US
extern int g_set_font_mojiF(FontSlots *, const char *, int, int, int, int, int, int, int, int);
#else
extern int g_set_font_moji(FontSlots *, const char *, int, int, int, int, int);
#endif

void set_leader_name(int army)
{
    if ((unsigned)army > 1)
        return;
    {
        int side;
        int i, slot, x, y;
        const char *name;
        unsigned char *gb;

        /* FAKEMATCH: do/while(0) wrapper. Its loop notes weight the side copy at depth 2, so side
           reaches 14 refs and outranks i for s3 as in the original. */
#if DW2_REGION >= DW2_REGION_US
        side = army;
#else
        do { side = army; } while (0);
#endif
        for (i = 0; i < 12; i++) {
            if (cl0buf->leader_font_slots[side][i] >= 0) {
                g_clear_font_moji(&cl0buf->font, cl0buf->leader_font_slots[side][i]);
                cl0buf->leader_font_slots[side][i] = -1;
            }
        }
        STG_PUT_TYPE(2);
        for (i = 0; i < cl0buf->counts[side]; i++) {
            slot = cl0buf->indices[side][i];
            if (slot >= 0) {
                switch (cl0buf->ranks[side][i]) {
                case 0:
                    g_kWindowCol(7, 7);
                    goto draw_name;
                case 1:
                case 2:
                case 3:
                    cl0buf->leader_font_slots[side][slot] = -1;
                    break;
                case 4:
                case 5:
                    g_kWindowCol(15, 15);
                draw_name:
                    gb = (unsigned char *)group_info;
#if DW2_REGION >= DW2_REGION_US
                    x = cl0_leader_xy[side].x;
                    y = cl0_leader_xy[side].y + slot * 24;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    name = chara_name[DW2_REL(((GroupInfo *)((side * sizeof(group_info[0]) + ((Army *)((unsigned char *)&maindata + (side * sizeof(maindata.army[0]) + cl0buf->replay_index[side][i] * sizeof(Army))))->leader * sizeof(GroupInfo)) + gb))->data)->name];
#else
                    name = chara_name[((GroupInfo *)((side * sizeof(group_info[0]) + ((Army *)((unsigned char *)&maindata + (side * sizeof(maindata.army[0]) + cl0buf->replay_index[side][i] * sizeof(Army))))->leader * sizeof(GroupInfo)) + gb))->data->name];
#endif
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    name = chara_name[DW2_REL(((GroupInfo *)((side * sizeof(group_info[0]) + ((Army *)((unsigned char *)&maindata + (side * sizeof(maindata.army[0]) + cl0buf->replay_index[side][i] * sizeof(Army))))->leader * sizeof(GroupInfo)) + gb))->data)->name];
#else
                    name = chara_name[((GroupInfo *)((side * sizeof(group_info[0]) + ((Army *)((unsigned char *)&maindata + (side * sizeof(maindata.army[0]) + cl0buf->replay_index[side][i] * sizeof(Army))))->leader * sizeof(GroupInfo)) + gb))->data->name];
#endif
                    x = cl0_leader_xy[side].x;
                    y = cl0_leader_xy[side].y + slot * 24;
#endif
#if DW2_REGION >= DW2_REGION_US
                    /* US: 180 x 22 box, 12 x 22 glyphs */
                    cl0buf->leader_font_slots[side][slot] = g_set_font_mojiF(
                        &cl0buf->font, name, x, y, 180, 22, 12, 22, 1, 0);
#else
                    cl0buf->leader_font_slots[side][slot] = g_set_font_moji(
                        &cl0buf->font, name, x, y, 66, 22, 1);
#endif
                    /* FAKEMATCH: identical arms. flow deletes the dead slot++ arms; the sign test gives the
                       hoisted cl0_leader_xy base two loop refs, so it outranks the y base for s6, and jump2
                       deletes the empty test. */
#if DW2_REGION >= DW2_REGION_US
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    if ((__INTPTR_TYPE__)cl0_leader_xy < 0) slot++; else slot++;
#else
                    if ((int)cl0_leader_xy < 0) slot++; else slot++;
#endif
#endif
                    break;
                }
            }
        }
        STG_PUT_TYPE(0);
    }
}
