/* Data of 259_koeiads.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int gInitialized[1];
extern u_int giKoeiAdsStatus[1];
static u_char buff[448];
static u_char gCd[48];

/* 0x3bcaec .sdata 4 B */
static u_int gInitialized[1] = {
    0
};
/* 0x3bcaf0 .sdata 4 B */
u_int giKoeiAdsStatus[1] = {
    0
};
/* 0x470e40 .bss 448 B */
static u_char buff[448];
/* 0x471000 .bss 48 B, size from next symbol */
static u_char gCd[48];
