/* Data of 075_etcinfo.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int EInfBanTexInfo[16];
static u_int EInf_BanVert[4];
static u_char EInf_BanMan[32];
static u_char EInf_BanPkt[864];

/* .data 64 B */
static u_int EInfBanTexInfo[16] = {
    0x00000000, 0x00000000, 0x000002e0, 0x000000d0,
    0x00000020, 0x00000020, 0x00000033, 0x00000001,
    0x00000000, 0x00000000, 0x000002e0, 0x000000f0,
    0x00000010, 0x00000010, 0x00000034, 0x00000001
};
/* .data 16 B */
static u_int EInf_BanVert[4] = {
    0x00000000, 0x00000000, 0x00000000, 0x3f800000
};
/* .bss 32 B, size from next symbol */
static u_char EInf_BanMan[32];
/* .bss 864 B, size from next symbol */
static u_char EInf_BanPkt[864];
