#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef struct {
    char pad00[10];
    unsigned char character;    /* 0x0a */
    unsigned char subordinate;  /* 0x0b */
    char pad0c[4];
    unsigned char state;        /* 0x10 */
} LocusData;
typedef struct {
    char pad00[48];
    unsigned char side;         /* 0x30 */
    char pad31[3];
    unsigned char index;        /* 0x34 */
    char pad35[5];
    unsigned char army;         /* 0x3a */
    char pad3b[17];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(LocusData) data;             /* 0x4c */
#else
    LocusData *data;             /* 0x4c */
#endif
} LocusGroup;
typedef struct { char pad00[600]; int leader; char pad25c[52]; } LocusArmy; /* 0x290 */
typedef struct { LocusArmy armies[12]; } LocusSide; /* 0x1ec0 */
typedef struct {
    LocusSide sides[2];
    char pad3d80[0x3e91 - 2 * sizeof(LocusSide)];
    unsigned char mode;         /* 0x3e91 */
    char pad3e92[6];
    int side_swap;                 /* 0x3e98 */
} LocusMain;
typedef struct { char pad[3]; unsigned char kind; char pad4[3]; } LocusUnitData;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char pad[60]; DW2_REL32(unsigned char) side_locus; } LocusAlgoBuff;
#else
typedef struct { char pad[60]; unsigned char *side_locus; } LocusAlgoBuff;
#endif
extern LocusMain maindata;
extern LocusGroup group_info[2][255];
extern LocusUnitData unit_data_table[256];
extern unsigned char char_homeland[28];
extern LocusAlgoBuff algo_buff;
int get_locus_id(const LocusGroup *g)
{
    int side_offset = g->side * (int)sizeof(LocusSide);
    int army_offset = g->army * (int)sizeof(LocusArmy);
    const LocusArmy *army = (const LocusArmy *)((const unsigned char *)&maindata
                                               + (army_offset + side_offset));
    int leader = army->leader;
    const LocusGroup *gi = &group_info[g->side][leader];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    const LocusData *d = DW2_REL(gi->data);
#else
    const LocusData *d = gi->data;
#endif
    if (d->character == 40) return 2;
    if (gi->index >= 251) {
        unsigned char id;
        if (maindata.mode == 0 && maindata.side_swap == 1) id = 5;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        else id = unit_data_table[DW2_REL(gi->data)->subordinate].kind / 3;
#else
        else id = unit_data_table[gi->data->subordinate].kind / 3;
#endif
        return id;
    }
    if (d->state < 3 && d->character < 28) return char_homeland[d->character];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (!maindata.side_swap) return DW2_REL(algo_buff.side_locus)[g->side];
#else
    if (!maindata.side_swap) return algo_buff.side_locus[g->side];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    return DW2_REL(algo_buff.side_locus)[g->side ^ 1];
#else
    return algo_buff.side_locus[g->side ^ 1];
#endif
}
