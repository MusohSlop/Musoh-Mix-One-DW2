/* Data of 069_setprim.c (Japan and US), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region jp|us. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int GSPRM_ClipMinv[4];
extern u_int GSPRM_ClipMaxv[4];

/* .data 16 B */
u_int GSPRM_ClipMinv[4] = {
    0x44d80000, 0x44f20000, 0x00000000, 0x42800000
};
/* .data 16 B */
u_int GSPRM_ClipMaxv[4] = {
    0x45140000, 0x45070000, 0x00000000, 0x463b8000
};
