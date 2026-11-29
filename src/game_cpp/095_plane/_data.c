/* Data of 095_plane.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int uiFlareSize[32];

/* .data 128 B */
static u_int uiFlareSize[32] = {
    0x0000001a, 0x0000000a, 0x0000002a, 0x0000000f,
    0x00000023, 0x00000012, 0x00000040, 0x00000014,
    0x00000054, 0x0000001e, 0x0000001c, 0x0000000c,
    0x0000000e, 0x00000005, 0x00000046, 0x00000019,
    0x0000008c, 0x00000032, 0x0000001c, 0x0000000a,
    0x00000038, 0x00000014, 0x000000a8, 0x0000003c,
    0x00000070, 0x00000028, 0x00000046, 0x00000019,
    0x00000054, 0x0000001e, 0x00000038, 0x00000014
};
