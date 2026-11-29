/* Data of 189_KzPad.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_char g_bActAlign[6];
static u_int g_bInitialized[1];

/* .sdata 6 B */
static u_char g_bActAlign[6] = {
    0x00, 0x01, 0xff, 0xff, 0xff, 0xff
};
/* .sdata 4 B */
static u_int g_bInitialized[1] = {
    0
};
