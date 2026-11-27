/* Data of 072_mainknj.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int MKNJ_NameTexInfo[8];
static u_int MKNJ_NameColor[48];
static u_int MKNJ_NamePoint[4];
static u_int MKNJ_HPTexInfo[32];
static u_int MKNJ_NameDisp[1];
static u_char MKNJ_Tex[1024];
static u_char MKNJ_NamePkt[61824];

/* 0x383720 .data 32 B */
static u_int MKNJ_NameTexInfo[8] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000018, 0x00000018, 0x00000000, 0x00000001
};
/* 0x383740 .data 192 B */
static u_int MKNJ_NameColor[48] = {
    0x00000080, 0x00000080, 0x00000080, 0x00000080,
    0x00000080, 0x00000080, 0x00000080, 0x00000080,
    0x00000020, 0x00000080, 0x00000080, 0x00000080,
    0x00000020, 0x00000080, 0x00000080, 0x00000080,
    0x00000080, 0x00000080, 0x00000080, 0x00000080,
    0x00000080, 0x00000080, 0x00000080, 0x00000080,
    0x000000ff, 0x00000000, 0x00000000, 0x00000080,
    0x000000ff, 0x00000000, 0x00000000, 0x00000080,
    0x00000080, 0x00000080, 0x00000080, 0x00000080,
    0x00000080, 0x00000080, 0x00000080, 0x00000080,
    0x00000080, 0x00000080, 0x00000080, 0x00000080,
    0x00000080, 0x00000080, 0x00000080, 0x00000080
};
/* 0x383800 .data 16 B */
static u_int MKNJ_NamePoint[4] = {
    0x00000000, 0x00000000, 0x00000000, 0x3f800000
};
/* 0x383810 .data 128 B */
static u_int MKNJ_HPTexInfo[32] = {
    0x00000000, 0x00000000, 0x000001a8, 0x00000080,
    0x00000004, 0x00000006, 0x00000030, 0x00000000,
    0x00000000, 0x00000000, 0x000001ac, 0x00000080,
    0x00000004, 0x00000006, 0x00000030, 0x00000000,
    0x00000000, 0x00000000, 0x000001b0, 0x00000080,
    0x00000001, 0x00000006, 0x00000030, 0x00000000,
    0x00000000, 0x00000000, 0x000001b8, 0x00000038,
    0x00000001, 0x00000006, 0x00000031
};
/* 0x3bc760 .sdata 4 B */
static u_int MKNJ_NameDisp[1] = {
    0
};
/* 0x453730 .bss 1024 B, size from next symbol */
static u_char MKNJ_Tex[1024];
/* 0x453b30 .bss 61824 B, size from next symbol */
static u_char MKNJ_NamePkt[61824];
