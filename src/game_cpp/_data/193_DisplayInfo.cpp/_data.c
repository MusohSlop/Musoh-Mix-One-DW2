/* Data of 193_DisplayInfo.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
#endif


extern u_int g_displayInfo[7];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *g_pDisplayInfo[1];
#else
extern u_int g_pDisplayInfo[1];
#endif

/* .data 28 B */
u_int g_displayInfo[7] = {
    0
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
void *g_pDisplayInfo[1] = {
    g_displayInfo
};
#else
/* .sdata 4 B */
u_int g_pDisplayInfo[1] = {
    (u_int)g_displayInfo
};
#endif
