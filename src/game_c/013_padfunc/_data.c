/* Data of 013_padfunc.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int g_aPadData[17];
extern u_int g_aPadInfo[38];
extern u_int g_aPadWorkData[216];
extern u_int g_bSoftReset[1];
static u_int g_n32VSyncPadCounter[1];
static u_int g_ui32PadVTimer[1];
extern u_int g_pPadData[1];
static u_char g_ui32Repeat1st[4];
static u_char g_ui32Repeat2nd[4];

/* .data 68 B */
u_int g_aPadData[17] = {
    0
};
/* .data 152 B */
u_int g_aPadInfo[38] = {
    0
};
/* .data 864 B */
u_int g_aPadWorkData[216] = {
    0
};
/* .sdata 4 B */
u_int g_bSoftReset[1] = {
    0
};
/* .sdata 4 B */
static u_int g_n32VSyncPadCounter[1] = {
    0
};
/* .sdata 4 B */
static u_int g_ui32PadVTimer[1] = {
    0
};
/* aui8OneShot.153 (.sdata, 2 B): function-local static, defined by its function source */
/* .sdata 4 B */
u_int g_pPadData[1] = {
    0
};
/* .sbss 4 B, size from next symbol */
static u_char g_ui32Repeat1st[4];
/* .sbss 4 B, size from next symbol */
static u_char g_ui32Repeat2nd[4];
