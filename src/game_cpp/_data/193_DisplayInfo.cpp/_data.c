/* Data of 193_DisplayInfo.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int g_displayInfo[7];
extern u_int g_pDisplayInfo[1];

/* .data 28 B */
u_int g_displayInfo[7] = {
    0
};
/* .sdata 4 B */
u_int g_pDisplayInfo[1] = {
    (u_int)g_displayInfo
};
