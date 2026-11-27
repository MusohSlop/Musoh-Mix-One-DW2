/* Data of 071_gagedisp.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int GdMrTexInfo[8];
static u_int GdMrGageXYPos[8];
static u_int GdMrGageColor[32];
static u_int GdPlTexInfo[136];
static u_int GdPlMusoRGB[4];
static u_int GdEnTexInfo[136];
static u_int GdEnCorpsGageXYPos[8];
static u_int GdEnCorpsGageColor[16];
static u_int GdMrGageLen[1];
static u_int GdPlMaxLenNow[1];
static u_int GdPlLifeLenNow[1];
static u_int GdPlLifeLenTimer[1];
static u_int GdPlMusoLenNow[1];
static u_int GdPlMusoTimer[1];
static u_int GdPlYumiCount[1];
static u_int GdEnDispFlag[1];
static u_int GdEnMaxLenNow[1];
static u_int GdEnLifeLenNow[1];
static u_int GdEnLifeLenTimer[1];
static u_int GdEnNameID[1];
static u_int GdEnModelID[1];
static u_int GdEnTeamID[1];
static u_int GdEnUnitID[1];
static u_int GdEnGroupeID[1];
static u_int GdEnCorpsNameID[1];
static u_int GdEnCorpsMorale[1];
static u_char GdMrPkt[1344];
static u_char GdPlPkt[7616];
static u_char GdPlTimeLen[16];
static u_char GdEnPkt[8576];

/* 0x3831b0 .data 32 B */
static u_int GdMrTexInfo[8] = {
    0x000001d0, 0x0000000a, 0x00000100, 0x00000000,
    0x000000a0, 0x00000020, 0x0000000b
};
/* 0x3831d0 .data 32 B */
static u_int GdMrGageXYPos[8] = {
    0x000001d8, 0x00000016, 0x0000026a, 0x00000016,
    0x000001d8, 0x00000022, 0x0000026a, 0x00000022
};
/* 0x3831f0 .data 128 B */
static u_int GdMrGageColor[32] = {
    0x00000000, 0x00000005, 0x000000ff, 0x00000080,
    0x00000061, 0x000000fb, 0x000000ff, 0x00000080,
    0x00000000, 0x00000005, 0x000000ff, 0x00000080,
    0x00000061, 0x000000fb, 0x000000ff, 0x00000080,
    0x000000ff, 0x0000000d, 0x000000fc, 0x00000080,
    0x000000ff, 0x00000005, 0x0000000a, 0x00000080,
    0x000000ff, 0x0000000d, 0x000000fc, 0x00000080,
    0x000000ff, 0x00000005, 0x0000000a, 0x00000080
};
/* 0x383270 .data 544 B */
static u_int GdPlTexInfo[136] = {
    0x00000014, 0x00000174, 0x000001d0, 0x00000000,
    0x00000030, 0x00000030, 0x0000000c, 0x00000000,
    0x0000000c, 0x00000164, 0x00000100, 0x00000020,
    0x00000074, 0x00000048, 0x00000012, 0x00000000,
    0x00000080, 0x00000164, 0x00000174, 0x00000020,
    0x0000000c, 0x00000048, 0x00000012, 0x00000000,
    0x00000040, 0x0000018e, 0x00000180, 0x00000040,
    0x00000040, 0x00000018, 0x00000013, 0x00000000,
    0x00000040, 0x0000018e, 0x00000180, 0x00000040,
    0x00000040, 0x00000018, 0x00000013, 0x00000000,
    0x00000040, 0x00000198, 0x00000180, 0x00000058,
    0x00000040, 0x00000010, 0x00000016, 0x00000000,
    0x0000001c, 0x0000017c, 0x00000200, 0x00000000,
    0x00000020, 0x00000020, 0x00000039, 0x00000000,
    0x00000088, 0x0000017c, 0x00000078, 0x000000f0,
    0x00000010, 0x00000010, 0x00000017, 0x00000000,
    0x00000098, 0x0000017c, 0x00000088, 0x000000f0,
    0x00000010, 0x00000010, 0x00000018, 0x00000000,
    0x000000a8, 0x0000017c, 0x00000000, 0x000000f0,
    0x0000000c, 0x00000010, 0x00000004, 0x00000000,
    0x000000b4, 0x0000017c, 0x00000000, 0x000000f0,
    0x0000000c, 0x00000010, 0x00000004, 0x00000000,
    0x000000cc, 0x0000017c, 0x000001b8, 0x00000030,
    0x00000001, 0x00000008, 0x0000002c, 0x00000000,
    0x000000cc, 0x00000180, 0x000001b8, 0x00000030,
    0x00000001, 0x00000008, 0x0000002c, 0x00000000,
    0x000000cc, 0x00000184, 0x000001b8, 0x00000030,
    0x00000001, 0x00000008, 0x0000002c, 0x00000000,
    0x000000cc, 0x0000017c, 0x000001b8, 0x00000030,
    0x00000001, 0x00000008, 0x0000002d, 0x00000000,
    0x000000cc, 0x00000180, 0x000001b8, 0x00000030,
    0x00000001, 0x00000008, 0x0000002e, 0x00000000,
    0x000000cc, 0x00000184, 0x000001b8, 0x00000030,
    0x00000001, 0x00000008, 0x0000002f
};
/* 0x383490 .data 16 B */
static u_int GdPlMusoRGB[4] = {
    0x00000080, 0x00000080, 0x00000080, 0x00000080
};
/* 0x3834a0 .data 544 B */
static u_int GdEnTexInfo[136] = {
    0x00000014, 0x00000024, 0x000001d0, 0x00000000,
    0x00000030, 0x00000030, 0x0000000c, 0x00000000,
    0x00000040, 0x0000001c, 0x00000100, 0x000000b0,
    0x0000009c, 0x00000018, 0x00000036, 0x00000000,
    0x00000010, 0x00000020, 0x00000100, 0x00000068,
    0x00000038, 0x00000038, 0x0000001a, 0x00000000,
    0x00000010, 0x0000000c, 0x000001b8, 0x00000018,
    0x00000008, 0x00000014, 0x00000019, 0x00000000,
    0x00000018, 0x0000000c, 0x000001c0, 0x00000018,
    0x00000008, 0x00000014, 0x00000019, 0x00000000,
    0x00000018, 0x0000000c, 0x000001c8, 0x00000018,
    0x00000001, 0x00000014, 0x0000001b, 0x00000000,
    0x00000018, 0x0000000c, 0x000001c8, 0x00000018,
    0x00000001, 0x00000014, 0x0000001b, 0x00000000,
    0x0000001c, 0x0000002c, 0x00000200, 0x00000000,
    0x00000020, 0x00000020, 0x00000039, 0x00000000,
    0x00000078, 0x00000020, 0x00000188, 0x000000a0,
    0x00000020, 0x00000010, 0x00000037, 0x00000000,
    0x0000009a, 0x00000022, 0x000001a8, 0x000000a0,
    0x00000008, 0x00000008, 0x00000038, 0x00000000,
    0x000000a2, 0x00000022, 0x000001a8, 0x000000a0,
    0x00000008, 0x00000008, 0x00000038, 0x00000000,
    0x000000aa, 0x00000022, 0x000001a8, 0x000000a0,
    0x00000008, 0x00000008, 0x00000038, 0x00000000,
    0x000000b2, 0x00000022, 0x000001a8, 0x000000a0,
    0x00000008, 0x00000008, 0x00000038, 0x00000000,
    0x000000ba, 0x00000022, 0x000001a8, 0x000000a0,
    0x00000008, 0x00000008, 0x00000038, 0x00000000,
    0x000000c2, 0x00000022, 0x000001a8, 0x000000a0,
    0x00000008, 0x00000008, 0x00000038, 0x00000000,
    0x000000ca, 0x00000022, 0x000001a8, 0x000000a0,
    0x00000008, 0x00000008, 0x00000038, 0x00000000,
    0x000000d2, 0x00000022, 0x000001a8, 0x000000a0,
    0x00000008, 0x00000008, 0x00000038
};
/* 0x3836c0 .data 32 B */
static u_int GdEnCorpsGageXYPos[8] = {
    0x0000009a, 0x0000002c, 0x000000da, 0x0000002c,
    0x0000009a, 0x0000002e, 0x000000da, 0x0000002e
};
/* 0x3836e0 .data 64 B */
static u_int GdEnCorpsGageColor[16] = {
    0x000000e0, 0x000000c8, 0x00000010, 0x00000080,
    0x000000f0, 0x000000f8, 0x000000b8, 0x00000080,
    0x000000e0, 0x000000c8, 0x00000010, 0x00000080,
    0x000000f0, 0x000000f8, 0x000000b8, 0x00000080
};
/* 0x3bc718 .sdata 4 B */
static u_int GdMrGageLen[1] = {
    0
};
/* 0x3bc71c .sdata 4 B */
static u_int GdPlMaxLenNow[1] = {
    0
};
/* 0x3bc720 .sdata 4 B */
static u_int GdPlLifeLenNow[1] = {
    0
};
/* 0x3bc724 .sdata 4 B */
static u_int GdPlLifeLenTimer[1] = {
    0
};
/* 0x3bc728 .sdata 4 B */
static u_int GdPlMusoLenNow[1] = {
    0
};
/* 0x3bc72c .sdata 4 B */
static u_int GdPlMusoTimer[1] = {
    0
};
/* 0x3bc730 .sdata 4 B */
static u_int GdPlYumiCount[1] = {
    0
};
/* 0x3bc734 .sdata 4 B */
static u_int GdEnDispFlag[1] = {
    0
};
/* 0x3bc738 .sdata 4 B */
static u_int GdEnMaxLenNow[1] = {
    0
};
/* 0x3bc73c .sdata 4 B */
static u_int GdEnLifeLenNow[1] = {
    0
};
/* 0x3bc740 .sdata 4 B */
static u_int GdEnLifeLenTimer[1] = {
    0
};
/* 0x3bc744 .sdata 4 B */
static u_int GdEnNameID[1] = {
    0x00000100
};
/* 0x3bc748 .sdata 4 B */
static u_int GdEnModelID[1] = {
    0x00000027
};
/* 0x3bc74c .sdata 4 B */
static u_int GdEnTeamID[1] = {
    0x00000006
};
/* 0x3bc750 .sdata 4 B */
static u_int GdEnUnitID[1] = {
    0x00000009
};
/* 0x3bc754 .sdata 4 B */
static u_int GdEnGroupeID[1] = {
    0x000000ff
};
/* 0x3bc758 .sdata 4 B */
static u_int GdEnCorpsNameID[1] = {
    0
};
/* 0x3bc75c .sdata 4 B */
static u_int GdEnCorpsMorale[1] = {
    0
};
/* 0x44f2a0 .bss 1344 B, size from next symbol */
static u_char GdMrPkt[1344];
/* 0x44f7e0 .bss 7616 B, size from next symbol */
static u_char GdPlPkt[7616];
/* 0x4515a0 .bss 16 B, size from next symbol */
static u_char GdPlTimeLen[16];
/* 0x4515b0 .bss 8576 B, size from next symbol */
static u_char GdEnPkt[8576];
