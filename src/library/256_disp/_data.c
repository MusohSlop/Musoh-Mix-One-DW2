/* Data of 256_disp.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int iPlayMovIsCountVblank[1];
extern u_int iPlayMovVblankCount[1];
extern u_int iPlayMovFrameDropCount[1];
extern u_int iPlayMovDisplayPage[1];
extern u_int iPlayMovIsSwitchWait[1];
static u_char clearTags[320];

/* .sdata 4 B */
u_int iPlayMovIsCountVblank[1] = {
    0
};
/* .sdata 4 B */
u_int iPlayMovVblankCount[1] = {
    0
};
/* .sdata 4 B */
u_int iPlayMovFrameDropCount[1] = {
    0
};
/* .sdata 4 B */
u_int iPlayMovDisplayPage[1] = {
    0
};
/* .sdata 4 B */
u_int iPlayMovIsSwitchWait[1] = {
    0
};
/* .bss 320 B */
static u_char clearTags[320];
