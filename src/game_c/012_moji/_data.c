/* Data of 012_moji.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int Wides[3];
extern u_int CharBuff[6408];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Cbp[2] __attribute__((aligned(16)));
#else
extern u_int Cbp[1];
#endif
static u_char Sp_cnt[4];
static u_char Now_x[4];
static u_char Now_y[4];
static u_char Now_wide[4];

/* .data 12 B */
static u_int Wides[3] = {
    0x00000020, 0x00000020, 0x00000010
};
/* .data 25632 B */
u_int CharBuff[6408] = {
    0
};
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int Cbp[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int Cbp[1] = {
    0
};
#endif
/* .sbss 4 B, size from next symbol */
static u_char Sp_cnt[4];
/* .sbss 4 B, size from next symbol */
static u_char Now_x[4];
/* .sbss 4 B, size from next symbol */
static u_char Now_y[4];
/* .sbss 4 B, size from next symbol */
static u_char Now_wide[4];
