/* Data of 177_ModelObj.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int sym__11CMotionData_MAGIC_NUMBER[1] __asm__("_11CMotionData$MAGIC_NUMBER");
extern u_int sym__10CModelData_ROOT_OBJ_ID[1] __asm__("_10CModelData$ROOT_OBJ_ID");
extern u_int sym__10CModelData_MAGIC_NUMBER[1] __asm__("_10CModelData$MAGIC_NUMBER");

/* .sdata 4 B */
u_int sym__11CMotionData_MAGIC_NUMBER[1] __asm__("_11CMotionData$MAGIC_NUMBER") = {
    0x32444f54
};
/* .sdata 4 B */
u_int sym__10CModelData_ROOT_OBJ_ID[1] __asm__("_10CModelData$ROOT_OBJ_ID") = {
    0x0000ffff
};
/* .sdata 4 B */
u_int sym__10CModelData_MAGIC_NUMBER[1] __asm__("_10CModelData$MAGIC_NUMBER") = {
    0x32444d54
};
#if DW2_REGION == DW2_REGION_FR
/* 0x3e7c80 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7c80[5] = "\200\200\200\177";
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e7aa0 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7aa0[5] = "\200\200\200\177";
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e64e8 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e64e8[5] = "\200\200\200\177";
#elif DW2_REGION >= DW2_REGION_US
/* 0x3e2b28 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e2b28[5] = "\200\200\200\177";
#else
/* 0x3bca68 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bca68[5] = "\200\200\200\177";
#endif
