/* Data of data-only impure.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int impure_data[187];
extern u_int _impure_ptr[];

/* .data 748 B */
static u_int impure_data[187] = {
    0x00000000, (u_int)impure_data + 0x1e4, (u_int)impure_data + 0x23c, (u_int)impure_data + 0x294,
    [13] = (u_int)"C",
    [22] = 0x00000001
};
/* .data 4 B */
u_int _impure_ptr[] = {
    (u_int)impure_data
};
