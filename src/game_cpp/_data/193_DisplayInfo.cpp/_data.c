/* Data of 193_DisplayInfo.cpp (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int g_displayInfo[7];
extern u_int g_pDisplayInfo[1];

/* 0x3a2380 .data 28 B */
u_int g_displayInfo[7] = {
    0
};
/* 0x3bcaac .sdata 4 B */
u_int g_pDisplayInfo[1] = {
    (u_int)g_displayInfo
};
