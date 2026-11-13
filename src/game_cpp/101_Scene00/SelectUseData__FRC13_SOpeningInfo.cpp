/* Scene00.cpp: SelectUseData marks the models, motions, textures and user data an
   opening scene needs. Index constants are slots of the bUse* tables. */

enum ID { ID_DUMMY = 0x7fffffff };

struct _SOpeningInfo {
    ID player;             /* 0x00 */
    ID playerModel;        /* 0x04 */
    ID pad08[2];
    ID weapon[2];          /* 0x10 */
    ID weaponModel;        /* 0x18 */
    ID pad1c[2];
    ID general;            /* 0x24 */
    ID generalModel;       /* 0x28 */
    ID pad2c[2];
    ID officer[2];         /* 0x34 */
    ID officerModel;       /* 0x3c */
    ID pad40[2];
    ID horse;              /* 0x48 */
    ID horseModel;         /* 0x4c */
    ID pad50[2];
    ID item;               /* 0x58 */
    ID pad5c[2];
    ID soldier[7];         /* 0x64 */
    ID pad80[2];
    ID enemy[3];           /* 0x88 */
    ID enemyModel;         /* 0x94 */
    ID pad98[2];
    ID extra[3];           /* 0xa0 */
    ID padac[3];
    ID boss[3];            /* 0xb8 */
    ID bossModel;          /* 0xc4 */
};

extern int GetWeaponID(int id, int slot);
extern int GetWeaponType(int id, int slot);
extern int GetOppositeWeapon(int id);
extern "C" int rand(void);

static int bUseTexture[58];
static int bUseModel[88];
static int bUseMotion[318];
static int bUseUserData[22];
static const int MODEL2FTX_TABLE[87] __attribute__((section(".rodata.model2ftx"))) = {
    5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19,
    20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34,
    35, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 3, 3, 3, 4, 36, 37, 38, 39, 40, 41,
    42, 43, 1, 44, 45, 37, 46, 38, 39, 47, 48, 40, 49, 50, 41,
    51, 52, 42, 53, 43, 2, 54, 42, 55, 56, 0, 3
};

void SelectUseData(const _SOpeningInfo &info)
{
    int i;

    for (i = 0; i < 87; i++)
        bUseModel[i] = 0;
    for (i = 0; i < 318; i++)
        bUseMotion[i] = 0;
    for (i = 0; i < 57; i++)
        bUseTexture[i] = 0;

    int slots[24] = { 1, 2, 2, 3, 4, 4, 5, 6, 7, 7, 7, 7, 7, 7, 7, 8, 8, 8, 9, 9, 9, 10, 10, 10 };
    int ids[24];
    ids[0] = info.player;
    ids[1] = info.weapon[0];
    ids[2] = info.weapon[1];
    ids[3] = info.general;
    ids[4] = info.officer[0];
    ids[5] = info.officer[1];
    ids[6] = info.horse;
    ids[7] = info.item;
    for (i = 0; i < 7; i++)
        ids[8 + i] = info.soldier[i];
    for (i = 0; i < 3; i++) {
        ids[15 + i] = info.enemy[i];
        ids[18 + i] = info.extra[i];
        ids[21 + i] = info.boss[i];
    }
    for (i = 0; i < 24; i++)
        bUseModel[ids[i]] = 1;
    for (i = 0; i < 24; i++) {
        int weapon = GetWeaponID(ids[i], slots[i]);
        int opposite = GetOppositeWeapon(weapon);

        bUseModel[weapon] = 1;
        bUseModel[opposite] = 1;
    }
    bUseModel[28] = 1;
    bUseModel[29] = 1;
    bUseModel[30] = 1;
    bUseModel[43] = 1;
    bUseModel[44] = 1;
    bUseModel[45] = 1;
    bUseModel[47] = 1;
    bUseModel[86] = 1;
    bUseModel[40] = 1;
    bUseModel[31] = 1;
    bUseModel[41] = 1;
    bUseModel[34] = 1;
    bUseModel[33] = 1;
    bUseModel[36] = 1;
    bUseModel[53] = 1;
    bUseModel[54] = 1;
    bUseModel[info.playerModel] = 1;
    bUseModel[info.weaponModel] = 1;
    bUseModel[info.generalModel] = 1;
    bUseModel[info.officerModel] = 1;
    bUseModel[info.horseModel] = 1;
    bUseModel[info.enemyModel] = 1;
    bUseModel[info.bossModel] = 1;
    bUseModel[57] = 1;
    bUseModel[68] = 1;
    bUseModel[62] = 1;
    bUseModel[80] = 1;
    bUseModel[81] = 1;
    if (bUseModel[55]) {
        bUseModel[63] = 1;
        bUseModel[64] = 1;
        bUseModel[65] = 1;
    }
    if (bUseModel[56]) {
        bUseModel[66] = 1;
        bUseModel[67] = 1;
    }
    if (bUseModel[58]) {
        bUseModel[69] = 1;
        bUseModel[70] = 1;
        bUseModel[71] = 1;
    }
    if (bUseModel[59]) {
        bUseModel[72] = 1;
        bUseModel[73] = 1;
        bUseModel[74] = 1;
    }
    if (bUseModel[60]) {
        bUseModel[75] = 1;
        bUseModel[76] = 1;
        bUseModel[77] = 1;
        bUseModel[82] = 1;
    }
    if (bUseModel[61]) {
        bUseModel[78] = 1;
        bUseModel[79] = 1;
    }
    bUseModel[85] = 1;
    for (i = 0; i < 87; i++)
        bUseTexture[MODEL2FTX_TABLE[i]] = bUseModel[i];

    if (info.player == 13) {
        bUseMotion[0] = 1;
        bUseMotion[1] = 1;
        bUseMotion[2] = 1;
    } else {
        switch (GetWeaponType(GetWeaponID(info.player, 1), 0)) {
        case 0:
            bUseMotion[17] = 1;
            bUseMotion[18] = 1;
            bUseMotion[19] = 1;
            break;
        case 1:
            bUseMotion[11] = 1;
            bUseMotion[12] = 1;
            bUseMotion[13] = 1;
            break;
        case 2:
            bUseMotion[14] = 1;
            bUseMotion[15] = 1;
            bUseMotion[16] = 1;
            break;
        case 3:
            if (info.player == 4 || info.player == 20) {
                bUseMotion[3] = 1;
                bUseMotion[5] = 1;
                bUseMotion[4] = 1;
                bUseMotion[6] = 1;
            } else {
                bUseMotion[7] = 1;
                bUseMotion[9] = 1;
                bUseMotion[8] = 1;
                bUseMotion[10] = 1;
            }
            break;
        }
    }
    switch (GetWeaponType(GetWeaponID(info.weapon[0], 2), 0)) {
    case 0:
    case 1:
        bUseMotion[24] = 1;
        bUseMotion[25] = 1;
        break;
    case 2:
        bUseMotion[20] = 1;
        bUseMotion[21] = 1;
        break;
    case 3:
        bUseMotion[28] = 1;
        bUseMotion[30] = 1;
        bUseMotion[29] = 1;
        break;
    }
    switch (GetWeaponType(GetWeaponID(info.weapon[1], 2), 0)) {
    case 0:
    case 1:
        bUseMotion[26] = 1;
        bUseMotion[27] = 1;
        break;
    case 2:
        bUseMotion[22] = 1;
        bUseMotion[23] = 1;
        break;
    case 3:
        bUseMotion[31] = 1;
        bUseMotion[33] = 1;
        bUseMotion[32] = 1;
        break;
    }
    bUseMotion[34] = 1;
    for (i = 35; i < 46; i++)
        bUseMotion[i] = 1;
    if (info.general == 20 || info.general == 4) {
        bUseMotion[42] = 0;
        bUseMotion[53] = 1;
    }
    switch (info.general) {
    case 5:
        bUseMotion[46] = 1;
        bUseMotion[49] = 1;
        break;
    case 10:
        bUseMotion[46] = 1;
        bUseMotion[50] = 1;
        break;
    case 16:
        bUseMotion[46] = 1;
        bUseMotion[52] = 1;
        break;
    case 13:
        bUseMotion[46] = 1;
        bUseMotion[51] = 1;
        break;
    case 4:
        bUseMotion[46] = 1;
        bUseMotion[54] = 1;
        break;
    case 20:
        bUseMotion[46] = 1;
        bUseMotion[55] = 1;
        break;
    case 11:
        bUseMotion[46] = 1;
        bUseMotion[56] = 1;
        break;
    case 21:
        bUseMotion[46] = 1;
        bUseMotion[57] = 1;
        break;
    case 19:
        bUseMotion[46] = 1;
        bUseMotion[58] = 1;
        break;
    case 15:
        bUseMotion[46] = 1;
        bUseMotion[59] = 1;
        break;
    case 0:
    case 6:
    case 8:
    case 24:
    case 25:
    case 27:
        bUseMotion[46] = 1;
        bUseMotion[47] = 1;
        break;
    default:
        bUseMotion[46] = 1;
        bUseMotion[48] = 1;
        break;
    }
    if (info.officer[0] == 13) {
        for (i = 60; i < 81; i++)
            bUseMotion[i] = 1;
    } else {
        for (i = 77; i < 99; i++)
            bUseMotion[i] = 1;
    }
    switch (GetWeaponType(GetWeaponID(info.horse, 5), 0)) {
    case 0:
    case 1:
        bUseMotion[101] = 1;
        bUseMotion[108] = 1;
        bUseMotion[113] = 1;
        break;
    case 2:
        bUseMotion[100] = 1;
        bUseMotion[112] = 1;
        bUseMotion[113] = 1;
        break;
    case 3:
        bUseMotion[99] = 1;
        bUseMotion[111] = 1;
        bUseMotion[110] = 1;
        bUseMotion[109] = 1;
        break;
    }
    for (i = 102; i < 108; i++)
        bUseMotion[i] = 1;
    GetWeaponID(info.item, 6);
    switch (info.item) {
    case 21:
        bUseMotion[114] = 1;
        bUseMotion[115] = 1;
        break;
    case 12:
        bUseMotion[117] = 1;
        bUseMotion[118] = 1;
        break;
    case 19:
        bUseMotion[119] = 1;
        bUseMotion[120] = 1;
        break;
    default: {
        int r = rand() % 2;

        bUseMotion[r ? 114 : 119] = 1;
        bUseMotion[r ? 115 : 120] = 1;
        break;
    }
    }
    bUseMotion[116] = 1;
    for (i = 121; i < 179; i++)
        bUseMotion[i] = 1;
    for (i = 179; i < 224; i++)
        bUseMotion[i] = 1;
    switch (info.extra[0]) {
    case 24:
        bUseMotion[224] = 1;
        break;
    case 6:
        bUseMotion[225] = 1;
        break;
    case 27:
        bUseMotion[226] = 1;
        break;
    case 18:
        bUseMotion[227] = 1;
        break;
    case 22:
        bUseMotion[228] = 1;
        break;
    case 23:
        bUseMotion[229] = 1;
        break;
    case 2:
        bUseMotion[230] = 1;
        break;
    }
    for (i = 1; i < 3; i++) {
        switch (info.extra[i]) {
        case 1:
            bUseMotion[235] = 1;
            bUseMotion[236] = 1;
            break;
        case 4:
            bUseMotion[237] = 1;
            bUseMotion[261] = 1;
            bUseMotion[260] = 1;
            break;
        case 5:
            bUseMotion[238] = 1;
            bUseMotion[239] = 1;
            break;
        case 8:
            bUseMotion[240] = 1;
            bUseMotion[241] = 1;
            break;
        case 10:
            bUseMotion[242] = 1;
            bUseMotion[243] = 1;
            break;
        case 12:
            bUseMotion[244] = 1;
            bUseMotion[231] = 1;
            break;
        case 13:
            bUseMotion[245] = 1;
            bUseMotion[246] = 1;
            break;
        case 15:
            bUseMotion[247] = 1;
            bUseMotion[261] = 1;
            bUseMotion[260] = 1;
            break;
        case 16:
            bUseMotion[248] = 1;
            bUseMotion[249] = 1;
            break;
        case 20:
            bUseMotion[250] = 1;
            bUseMotion[261] = 1;
            bUseMotion[260] = 1;
            break;
        case 21:
            bUseMotion[251] = 1;
            bUseMotion[231] = 1;
            break;
        case 25:
            bUseMotion[252] = 1;
            bUseMotion[261] = 1;
            bUseMotion[260] = 1;
            break;
        case 26:
            bUseMotion[253] = 1;
            bUseMotion[231] = 1;
            break;
        default:
            switch (GetWeaponID(info.extra[i], 9)) {
            case 52:
                bUseMotion[254] = 1;
                bUseMotion[259] = 1;
                break;
            case 44:
                bUseMotion[255] = 1;
                bUseMotion[258] = 1;
                break;
            case 46:
                bUseMotion[256] = 1;
                bUseMotion[231] = 1;
                break;
            default:
                bUseMotion[257] = 1;
                bUseMotion[231] = 1;
                break;
            }
            break;
        }
    }
    bUseMotion[231] = 1;
    bUseMotion[232] = 1;
    bUseMotion[233] = 1;
    bUseMotion[234] = 1;
    if (info.boss[0] == 13) {
        bUseMotion[313] = 1;
        bUseMotion[317] = 1;
    } else {
        switch (GetWeaponType(info.boss[0], 10)) {
        case 0:
        case 1:
            bUseMotion[262] = 1;
            bUseMotion[263] = 1;
            break;
        case 2:
            bUseMotion[309] = 1;
            bUseMotion[314] = 1;
            break;
        case 3:
            if (info.boss[0] == 4 || info.boss[0] == 20)
                bUseMotion[312] = 1;
            else
                bUseMotion[311] = 1;
            bUseMotion[316] = 1;
            bUseMotion[315] = 1;
            break;
        }
    }
    if (info.boss[1] == 13) {
        bUseMotion[313] = 1;
        bUseMotion[317] = 1;
    } else {
        switch (GetWeaponType(info.boss[1], 10)) {
        case 0:
        case 1:
            bUseMotion[265] = 1;
            bUseMotion[266] = 1;
            break;
        case 2:
            bUseMotion[310] = 1;
            bUseMotion[314] = 1;
            break;
        case 3:
            if (info.boss[1] == 4 || info.boss[1] == 20)
                bUseMotion[312] = 1;
            else
                bUseMotion[311] = 1;
            bUseMotion[316] = 1;
            bUseMotion[315] = 1;
            break;
        }
    }
    switch (info.boss[2]) {
    case 5:
        bUseMotion[268] = 1;
        bUseMotion[286] = 1;
        break;
    case 10:
        bUseMotion[269] = 1;
        bUseMotion[287] = 1;
        break;
    case 1:
        bUseMotion[280] = 1;
        bUseMotion[302] = 1;
        break;
    case 8:
        bUseMotion[281] = 1;
        bUseMotion[303] = 1;
        break;
    case 26:
        bUseMotion[270] = 1;
        bUseMotion[288] = 1;
        break;
    case 13:
        bUseMotion[271] = 1;
        bUseMotion[289] = 1;
        break;
    case 21:
        bUseMotion[272] = 1;
        bUseMotion[290] = 1;
        break;
    case 15:
        bUseMotion[273] = 1;
        bUseMotion[292] = 1;
        bUseMotion[291] = 1;
        break;
    case 25:
        bUseMotion[274] = 1;
        bUseMotion[294] = 1;
        bUseMotion[293] = 1;
        break;
    case 4:
        bUseMotion[275] = 1;
        bUseMotion[296] = 1;
        bUseMotion[295] = 1;
        break;
    case 12:
        bUseMotion[276] = 1;
        bUseMotion[297] = 1;
        break;
    case 24:
        bUseMotion[277] = 1;
        bUseMotion[298] = 1;
        break;
    case 16:
        bUseMotion[278] = 1;
        bUseMotion[299] = 1;
        break;
    case 20:
        bUseMotion[279] = 1;
        bUseMotion[301] = 1;
        bUseMotion[300] = 1;
        break;
    case 7:
    case 9:
    case 11:
        bUseMotion[282] = 1;
        bUseMotion[304] = 1;
        break;
    case 2:
    case 6:
    case 18:
    case 19:
    case 22:
    case 23:
    case 27:
        bUseMotion[283] = 1;
        bUseMotion[305] = 1;
        break;
    case 0:
    case 14:
        bUseMotion[284] = 1;
        bUseMotion[306] = 1;
        break;
    case 3:
    case 17:
        bUseMotion[285] = 1;
        bUseMotion[307] = 1;
        break;
    }
    bUseMotion[264] = 1;
    bUseMotion[267] = 1;
    bUseMotion[308] = 1;
    for (i = 0; i < 22; i++)
        bUseUserData[i] = 1;
}
