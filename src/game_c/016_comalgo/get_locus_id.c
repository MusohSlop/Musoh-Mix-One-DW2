typedef struct { char pad00[10]; unsigned char chara; unsigned char type; char pad0c[4]; unsigned char rank; } LocusData;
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
    char pad3d80[16017 - 2 * 7872];
    unsigned char mode;         /* 0x3e91 */
    char pad3e92[6];
    int versus;                 /* 0x3e98 */
} LocusMain;
typedef struct { char pad[3]; unsigned char area; char pad4[3]; } LocusUnitData;
typedef struct { char pad[60]; unsigned char *side_locus; } LocusAlgoBuff;
extern LocusMain maindata;
extern LocusGroup group_info[2][255];
extern LocusUnitData unit_data_table[];
extern unsigned char char_homeland[];
extern LocusAlgoBuff algo_buff;
int get_locus_id(const LocusGroup *g)
{
    int leader = maindata.sides[g->side].armies[g->army].leader;
    LocusGroup *gi = &group_info[g->side][leader];
    LocusData *d = gi->data;
    if (d->chara == 40) return 2;
    if (gi->index >= 251) {
        if (maindata.mode == 0 && maindata.versus == 1) return 5;
        return (unsigned char)(unit_data_table[gi->data->type].area / 3);
    }
    if (d->rank < 3 && d->chara < 28) return char_homeland[d->chara];
    if (!maindata.versus) return algo_buff.side_locus[g->side];
    return algo_buff.side_locus[g->side ^ 1];
}
