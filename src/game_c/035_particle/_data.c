/* Data of 035_particle.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int PARTENVSET_TAG[4];
static u_char part_convP[80];

/* 0x3675d0 .data 16 B */
u_int PARTENVSET_TAG[4] = {
    0x00008009, 0x10000000, 0x0000000e
};
/* upVector.201 (.data, 16 B at 0x3675e0): function-local static, defined by its function source */
/* 0x403570 .bss 80 B, size from next symbol */
static u_char part_convP[80];
