/* Data of 033_locus.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_char ApproxCoeffA[64];
static u_char ApproxCoeffB[128];

/* .bss 64 B, size from next symbol */
static u_char ApproxCoeffA[64];
/* .bss 128 B, size from next symbol */
static u_char ApproxCoeffB[128];
