typedef struct { char pad00[10]; unsigned char chara; unsigned char type; char pad0c[4]; unsigned char rank; } LocusData;
typedef struct { char pad00[52]; unsigned char leader; char pad35[23]; LocusData *data; } LocusGroup; /* 0x50 */
typedef struct { char pad00[600]; int group; char pad25c[52]; } LocusSlot;   /* 0x290 */
typedef struct {
    LocusSlot slot[2][12];
    char pad3d80[16017 - 2 * 7872];
    unsigned char mode;         /* 0x3e91 */
    char pad3e92[6];
    int versus;                 /* 0x3e98 */
} LocusMain;
typedef struct { char pad[3]; unsigned char area; char pad4[3]; } LocusUnitData;
typedef struct { char pad[60]; unsigned char *side_locus; } LocusAlgoBuff;
typedef struct { char pad30[48]; unsigned char side; char pad31[9]; unsigned char slot; } LocusUnit;
extern LocusMain maindata;
extern LocusGroup group_info[2][255];
extern LocusUnitData unit_data_table[];
extern unsigned char char_homeland[];
extern LocusAlgoBuff algo_buff;
int get_locus_id(LocusUnit *u)
{
    LocusGroup *gi = &group_info[u->side][maindata.slot[u->side][u->slot].group];
    LocusData *d = gi->data;
    if (d->chara == 40) return 2;
    if (gi->leader >= 251) {
        if (maindata.mode == 0 && maindata.versus == 1) return 5;
        return (unsigned char)(unit_data_table[gi->data->type].area / 3);
    }
    if (d->rank < 3 && d->chara < 28) return char_homeland[d->chara];
    if (!maindata.versus) return algo_buff.side_locus[u->side];
    return algo_buff.side_locus[u->side ^ 1];
}
