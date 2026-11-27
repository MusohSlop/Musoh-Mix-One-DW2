/* Data of 006_cdlib.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int gDataSector[2];
static u_int gDataFileName[2];
extern u_int gSecReadListCnt[1];
extern u_int gSecReadListNow[1];
extern u_int gLockTime[1];
static u_int gCdRMode[1];
static u_char gSecReadList[4096];

/* 0x3bb738 .sdata 8 B */
static u_int gDataSector[2] = {
    0
};
/* 0x3bb740 .sdata 8 B */
static u_int gDataFileName[2] = {
    (u_int)"\\LINKDATA.BNS;1", (u_int)"\\BGM.BNS;1"
};
/* 0x3bb74c .sdata 4 B */
u_int gSecReadListCnt[1] = {
    0
};
/* 0x3bb750 .sdata 4 B */
u_int gSecReadListNow[1] = {
    0
};
/* 0x3bb754 .sdata 4 B */
u_int gLockTime[1] = {
    0
};
/* 0x3bb758 .sdata 4 B */
static u_int gCdRMode[1] = {
    0x0000010a
};
/* 0x3bd540 .bss 4096 B, size from next symbol */
static u_char gSecReadList[4096];
