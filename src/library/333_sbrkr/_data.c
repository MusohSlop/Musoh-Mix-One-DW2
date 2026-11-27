/* Data of 333_sbrkr.c (Japan and US), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region jp|us. */
typedef unsigned int u_int;
typedef unsigned char u_char;



/* .sbss 4 B */
u_char errno[4] __attribute__((section(".sbss")));
