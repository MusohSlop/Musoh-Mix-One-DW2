/* Data of 032_fobcon.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int fobjFile[32];
static u_int lineFile[32];
static u_int unitLineFile[32];
static u_int sebFile[32];
static u_int weatherFile[32];
extern u_int fieldObj[2048];
extern u_int weather[64];
extern u_int pLineListHead[1];
extern u_int pLineListTail[1];
extern u_int pULineListHead[1];
extern u_int pULineListTail[1];
extern u_int pAreaSeHead[1];
extern u_int pFobjHeapHead[1];
extern u_int pFobjHeap[1];
extern u_int pLineHeapHead[1];
extern u_int pLineHeap[1];
extern u_int pUlHeapHead[1];
extern u_int pUlHeap[1];
static u_char fieldHeaderNum[4];
static u_char blockHeaderNum[4];

/* 0x3551c0 .data 128 B */
static u_int fobjFile[32] = {
    0x00006e7c, 0x0000016c, 0x00000000, 0x00000000,
    0x00005469, 0x000001b7, 0x00000000, 0x00000000,
    0x000096f4, 0x00000193, 0x00000000, 0x00000000,
    0x0000a42f, 0x0000015f, 0x00000000, 0x00000000,
    0x00008758, 0x00000094, 0x00000000, 0x00000000,
    0x000061da, 0x0000013b, 0x00000000, 0x00000000,
    0x0000af5d, 0x000001bf, 0x00000000, 0x00000000,
    0x00007b0b, 0x0000019b
};
/* 0x355240 .data 128 B */
static u_int lineFile[32] = {
    0x00006fe8, 0x0000000b, 0x00000000, 0x00000000,
    0x00005620, 0x00000012, 0x00000000, 0x00000000,
    0x00009887, 0x0000000e, 0x00000000, 0x00000000,
    0x0000a58e, 0x0000000c, 0x00000000, 0x00000000,
    0x000087ec, 0x00000013, 0x00000000, 0x00000000,
    0x00006315, 0x0000000d, 0x00000000, 0x00000000,
    0x0000b11c, 0x0000000d, 0x00000000, 0x00000000,
    0x00007ca6, 0x00000012
};
/* 0x3552c0 .data 128 B */
static u_int unitLineFile[32] = {
    0x00007087, 0x00000021, 0x00000000, 0x00000000,
    0x00005674, 0x0000001d, 0x00000000, 0x00000000,
    0x00009968, 0x0000002a, 0x00000000, 0x00000000,
    0x0000a5d2, 0x00000013, 0x00000000, 0x00000000,
    0x0000885b, 0x00000027, 0x00000000, 0x00000000,
    0x000063dd, 0x00000027, 0x00000000, 0x00000000,
    0x0000b1a8, 0x00000021, 0x00000000, 0x00000000,
    0x00007d41, 0x00000022
};
/* 0x355340 .data 128 B */
static u_int sebFile[32] = {
    0x00007113, 0x00000004, 0x00000000, 0x00000000,
    0x0000571a, 0x00000004, 0x00000000, 0x00000000,
    0x000099ee, 0x00000004, 0x00000000, 0x00000000,
    0x0000a641, 0x00000004, 0x00000000, 0x00000000,
    0x000088f4, 0x00000004, 0x00000000, 0x00000000,
    0x0000646c, 0x00000004, 0x00000000, 0x00000000,
    0x0000b23b, 0x00000004, 0x00000000, 0x00000000,
    0x00007db1, 0x00000004
};
/* 0x3553c0 .data 128 B */
static u_int weatherFile[32] = {
    0x00007117, 0x00000001, 0x00000000, 0x00000000,
    0x0000571e, 0x00000001, 0x00000000, 0x00000000,
    0x000099f2, 0x00000001, 0x00000000, 0x00000000,
    0x0000a645, 0x00000001, 0x00000000, 0x00000000,
    0x000088f8, 0x00000001, 0x00000000, 0x00000000,
    0x00006470, 0x00000001, 0x00000000, 0x00000000,
    0x0000b23f, 0x00000001, 0x00000000, 0x00000000,
    0x00007db5, 0x00000001
};
/* 0x355440 .data 8192 B */
u_int fieldObj[2048] = {
    0
};
/* 0x357440 .data 256 B */
u_int weather[64] = {
    0
};
/* 0x3bb910 .sdata 4 B */
u_int pLineListHead[1] = {
    0
};
/* 0x3bb914 .sdata 4 B */
u_int pLineListTail[1] = {
    0
};
/* 0x3bb918 .sdata 4 B */
u_int pULineListHead[1] = {
    0
};
/* 0x3bb91c .sdata 4 B */
u_int pULineListTail[1] = {
    0
};
/* 0x3bb920 .sdata 4 B */
u_int pAreaSeHead[1] = {
    0
};
/* 0x3bb924 .sdata 4 B */
u_int pFobjHeapHead[1] = {
    0
};
/* 0x3bb928 .sdata 4 B */
u_int pFobjHeap[1] = {
    0
};
/* 0x3bb92c .sdata 4 B */
u_int pLineHeapHead[1] = {
    0
};
/* 0x3bb930 .sdata 4 B */
u_int pLineHeap[1] = {
    0
};
/* 0x3bb934 .sdata 4 B */
u_int pUlHeapHead[1] = {
    0
};
/* 0x3bb938 .sdata 4 B */
u_int pUlHeap[1] = {
    0
};
/* 0x3bcdd4 .sbss 4 B, size from next symbol */
static u_char fieldHeaderNum[4];
/* 0x3bcdd8 .sbss 4 B, size from next symbol */
static u_char blockHeaderNum[4];
