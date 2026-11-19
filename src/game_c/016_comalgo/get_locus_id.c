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
    LocusData *data;             /* 0x4c */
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
typedef struct { char pad[60]; unsigned char *side_locus; } LocusAlgoBuff;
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
    const LocusData *d = gi->data;
    if (d->character == 40) return 2;
    if (gi->index >= 251) {
        unsigned char id;
        if (maindata.mode == 0 && maindata.side_swap == 1) id = 5;
        else id = unit_data_table[gi->data->subordinate].kind / 3;
        return id;
    }
    if (d->state < 3 && d->character < 28) return char_homeland[d->character];
    if (!maindata.side_swap) return algo_buff.side_locus[g->side];
    return algo_buff.side_locus[g->side ^ 1];
}
