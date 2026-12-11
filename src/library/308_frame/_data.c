/* Data of 308_frame.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int object_mutex[];
static u_char objects[32];

/* .data 4 B */
static u_int object_mutex[] = {
    0x00000000
};
/* .bss 32 B, size from next symbol */
static u_char objects[32];
