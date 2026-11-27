/* Data of 004_view.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int GameView[48];
static u_int _nWinCam[56];
extern u_int GsWVMATRIX[16];
extern u_int GsWSMATRIX[16];
extern u_int GsWCMATRIX[16];
extern u_int GsVCMATRIX[16];
extern u_int GsVWMATRIX[16];
static u_int StackViewID[1];
extern u_int ViewDebFlag[1];
extern u_int PROJECTION[1];
extern u_int MAX_XZANG[1];
extern u_int MAX_YZANG[1];
static u_char pWinCamData[4];
static u_char pLoseCamData[8];
static u_char StackView[768];
static u_char ViewBaseMATRIX[64];

/* 0x32d9c0 .data 192 B */
static u_int GameView[48] = {
    0x00000000, 0x3f800000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x3f800000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0xc3480000, 0xc47a0000, 0x3f800000,
    0x00000000, 0xc3480000, 0x00000000, 0x3f800000,
    0x00000000, 0x00000000, 0x00000000, 0x3f800000,
    0x00000000, 0x00000000, 0x00000000, 0x3f800000,
    0x00000000, 0x00000000, 0x00000000, 0x3f800000,
    0x00000000, 0x00000000, 0x00000000, 0x3f800000,
    0x00000000, 0x422627f0
};
/* 0x32da80 .data 224 B */
static u_int _nWinCam[56] = {
    0x0000ed5a, 0x00000001, 0x0000ed5a, 0x00000001,
    0x0000ed5b, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5c, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5c, 0x00000001, 0x0000ed5a, 0x00000001,
    0x0000ed5c, 0x00000001, 0x0000ed5a, 0x00000001,
    0x0000ed5a, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5a, 0x00000001, 0x0000ed5a, 0x00000001,
    0x0000ed5a, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5c, 0x00000001, 0x0000ed5a, 0x00000001,
    0x0000ed5c, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5a, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5d, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5c, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5c, 0x00000001, 0x0000ed5a, 0x00000001
};
/* zd.228 (.data, 16 B at 0x32db60): function-local static, defined by its function source */
/* yd.229 (.data, 16 B at 0x32db70): function-local static, defined by its function source */
/* zd.233 (.data, 16 B at 0x32db80): function-local static, defined by its function source */
/* yd.234 (.data, 16 B at 0x32db90): function-local static, defined by its function source */
/* view_pos.322 (.data, 16 B at 0x32dba0): function-local static, defined by its function source */
/* 0x32dbb0 .data 64 B */
u_int GsWVMATRIX[16] = {
    0
};
/* 0x32dbf0 .data 64 B */
u_int GsWSMATRIX[16] = {
    0
};
/* 0x32dc30 .data 64 B */
u_int GsWCMATRIX[16] = {
    0
};
/* 0x32dc70 .data 64 B */
u_int GsVCMATRIX[16] = {
    0
};
/* 0x32dcb0 .data 64 B */
u_int GsVWMATRIX[16] = {
    0
};
/* 0x3bb718 .sdata 4 B */
static u_int StackViewID[1] = {
    0
};
/* 0x3bb71c .sdata 4 B */
u_int ViewDebFlag[1] = {
    0
};
/* 0x3bb724 .sdata 4 B */
u_int PROJECTION[1] = {
    0
};
/* 0x3bb728 .sdata 4 B */
u_int MAX_XZANG[1] = {
    0
};
/* 0x3bb72c .sdata 4 B */
u_int MAX_YZANG[1] = {
    0
};
/* 0x3bcd84 .sbss 4 B, size from next symbol */
static u_char pWinCamData[4];
/* 0x3bcd88 .sbss 8 B, size from next symbol */
static u_char pLoseCamData[8];
/* 0x3bd1a0 .bss 768 B, size from next symbol */
static u_char StackView[768];
/* 0x3bd4a0 .bss 64 B, size from next symbol */
static u_char ViewBaseMATRIX[64];
