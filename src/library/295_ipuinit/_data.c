/* Data of 295_ipuinit.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_char __ps2_libinfo__[14];
static u_int iqval[20];
static u_int vqval[8];

/* .data 14 B */
static u_char __ps2_libinfo__[14] = {
    0x50, 0x73, 0x49, 0x49, 0x6c, 0x69, 0x62, 0x69, 0x70, 0x75, 0x20, 0x20,
    0x31, 0x35
};
/* .data 80 B */
static u_int iqval[20] = {
    0x13101008, 0x16161310, 0x16161616, 0x1b1a181a,
    0x1a1a1b1b, 0x1b1b1a1a, 0x1d1d1d1b, 0x1d222222,
    0x1b1b1d1d, 0x20201d1d, 0x26252222, 0x22232325,
    0x28262623, 0x30302828, 0x38382e2e, 0x5345453a,
    0x10101010, 0x10101010, 0x10101010, 0x10101010
};
/* .data 32 B */
static u_int vqval[8] = {
    0x04210000, 0x03e00842, 0x14a51084, 0x1ce718c6,
    0x2529001f, 0x7c00294a, 0x35ad318c, 0x39ce7fff
};
