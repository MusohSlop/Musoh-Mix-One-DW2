/* Data of 030_gobcon.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int gobjFile[32];
extern u_int pGobjHeapHead[1];
extern u_int pGobjHeap[1];
extern u_int pGobjHead[1];
extern u_int pGobjTail[1];
extern u_int pPobjHead[1];
extern u_int pPobjTail[1];
extern u_int pSobjHead[1];
extern u_int pSobjTail[1];
extern u_int pFragBoxHead[1];
extern u_int pFragPotHead[1];
extern u_int pFragRockHead[1];
extern u_int fragBoxNum[1];
extern u_int fragPotNum[1];
extern u_int fragRockNum[1];

/* .data 128 B */
static u_int gobjFile[32] = {
#if DW2_REGION >= DW2_REGION_EU
    0x0000668e, 0x0000004a, 0x00000000, 0x00000000,
    0x00004ca0, 0x00000028, 0x00000000, 0x00000000,
    0x00008eeb, 0x0000006a, 0x00000000, 0x00000000,
    0x00009c67, 0x00000029, 0x00000000, 0x00000000,
    0x00007f8c, 0x0000002b, 0x00000000, 0x00000000,
    0x000059cc, 0x0000006c, 0x00000000, 0x00000000,
    0x0000a78a, 0x00000034, 0x00000000, 0x00000000,
    0x0000731a, 0x0000004f
#elif DW2_REGION >= DW2_REGION_US
    0x00006e2f, 0x0000004a, 0x00000000, 0x00000000,
    0x00005441, 0x00000028, 0x00000000, 0x00000000,
    0x0000968c, 0x0000006a, 0x00000000, 0x00000000,
    0x0000a408, 0x00000029, 0x00000000, 0x00000000,
    0x0000872d, 0x0000002b, 0x00000000, 0x00000000,
    0x0000616d, 0x0000006c, 0x00000000, 0x00000000,
    0x0000af2b, 0x00000034, 0x00000000, 0x00000000,
    0x00007abb, 0x0000004f
#else
    0x00006e32, 0x0000004a, 0x00000000, 0x00000000,
    0x00005441, 0x00000028, 0x00000000, 0x00000000,
    0x0000968b, 0x00000069, 0x00000000, 0x00000000,
    0x0000a406, 0x00000029, 0x00000000, 0x00000000,
    0x0000872e, 0x0000002a, 0x00000000, 0x00000000,
    0x0000616d, 0x0000006d, 0x00000000, 0x00000000,
    0x0000af29, 0x00000034, 0x00000000, 0x00000000,
    0x00007abd, 0x0000004e
#endif
};
/* .sdata 4 B */
u_int pGobjHeapHead[1] = {
    0
};
/* .sdata 4 B */
u_int pGobjHeap[1] = {
    0
};
/* .sdata 4 B */
u_int pGobjHead[1] = {
    0
};
/* .sdata 4 B */
u_int pGobjTail[1] = {
    0
};
/* .sdata 4 B */
u_int pPobjHead[1] = {
    0
};
/* .sdata 4 B */
u_int pPobjTail[1] = {
    0
};
/* .sdata 4 B */
u_int pSobjHead[1] = {
    0
};
/* .sdata 4 B */
u_int pSobjTail[1] = {
    0
};
/* .sdata 4 B */
u_int pFragBoxHead[1] = {
    0
};
/* .sdata 4 B */
u_int pFragPotHead[1] = {
    0
};
/* .sdata 4 B */
u_int pFragRockHead[1] = {
    0
};
/* .sdata 4 B */
u_int fragBoxNum[1] = {
    0
};
/* .sdata 4 B */
u_int fragPotNum[1] = {
    0
};
/* .sdata 4 B */
u_int fragRockNum[1] = {
    0
};
