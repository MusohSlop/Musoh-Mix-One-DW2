/* Data of 014_sprite.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int GT3_TAG[4];
extern u_int GT_ST_TAG[4];
extern u_int GT_TAG[4];
extern u_int GR_TAG[4];
extern u_int FL3_TAG[4];
extern u_int SQ_TAG[4];
extern u_int TL_TAG[4];
extern u_int SPTEX_TAG[4];

/* 0x33d4e0 .data 16 B */
u_int GT3_TAG[4] = {
    0x00008000, 0xc4000000, 0x53153106, 0x0000f531
};
/* 0x33d4f0 .data 16 B */
u_int GT_ST_TAG[4] = {
    0x00008000, 0xe4000000, 0x51251206, 0x00512512
};
/* 0x33d500 .data 16 B */
u_int GT_TAG[4] = {
    0x00008000, 0xe4000000, 0x53153106, 0x00531531
};
/* 0x33d510 .data 16 B */
u_int GR_TAG[4] = {
    0x00008000, 0xa4000000, 0x15151510, 0x000000f5
};
/* 0x33d520 .data 16 B */
u_int FL3_TAG[4] = {
    0x00008000, 0x84000000, 0xf5151510
};
/* 0x33d530 .data 16 B */
u_int SQ_TAG[4] = {
    0x00008000, 0xc4000000, 0x15151510, 0x0000f515
};
/* 0x33d540 .data 16 B */
u_int TL_TAG[4] = {
    0x00008000, 0x44000000, 0x00005510
};
/* 0x33d550 .data 16 B */
u_int SPTEX_TAG[4] = {
    0x00008000, 0x84000000, 0xf5353106
};
