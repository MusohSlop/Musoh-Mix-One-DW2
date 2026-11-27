/* Data of 028_attack.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;

extern u_char set_disp_model[];

static u_int gAtkDataFallen[8];

/* 0x354c60 .data 32 B */
static u_int gAtkDataFallen[8] = {
    0x00000000, 0x00008100, 0xff000000, 0x00000000,
    (u_int)set_disp_model + 0x355, 0x0b000023
};
