/* Data of 003_system.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int gDither[4];
static u_int gSetDIMX[32];
static u_int iop_modules[11];
extern u_int gPacket[8];
extern u_int gVif1Packet[16];
extern u_int gDBuff[204];
static u_int FeedBackID[1];
extern u_int gResV_div[1];
extern u_int gScreenX[1];
extern u_int gScreenY[1];
extern u_int giVSyncCnt[1];
extern u_int giFrameCnt[1];
extern u_int gResH[1];
extern u_int gResV[1];
extern u_int gInterraceMode[1];
extern u_int pad_old[2];
extern u_int pad_data[2];
extern u_int pad_tr[2];
extern u_int pad_rp[2];
extern u_int gClearColor[2];
extern u_int gbMainRun[1];
extern u_int gbDrawFlag[1];
extern u_int gbCrtOnFlag[1];
extern u_char gbCrtBCol_R[1];
extern u_char gbCrtBCol_G[1];
extern u_char gbCrtBCol_B[1];
extern u_int giIntcHandlerID[1];
extern u_int gpDBuffPtr[1];
extern u_int gDrawDmaChan[1];
extern u_int gVU1DmaChan[1];
extern u_int giDispFrame[1];
static u_char gUserCallBack[4];
static u_char Crtc1DispEnv[64];

/* 0x32d540 .data 16 B */
u_int gDither[4] = {
    0x24353524, 0x24353524, 0x60717160, 0x60717160
};
/* 0x32d580 .data 128 B */
static u_int gSetDIMX[32] = {
    0x70000002, 0x00000000, 0x00000000, 0x00000000,
    0x00008001, 0x10000000, 0x0000000e, 0x00000000,
    0x24353524, 0x24353524, 0x00000044, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x70000002, 0x00000000, 0x00000000, 0x00000000,
    0x00008001, 0x10000000, 0x0000000e, 0x00000000,
    0x60717160, 0x60717160, 0x00000044
};
/* 0x32d600 .data 44 B */
static u_int iop_modules[11] = {
    (u_int)"\\MODULES\\SIO2MAN.IRX", (u_int)"\\MODULES\\MCMAN.IRX", (u_int)"\\MODULES\\MCSERV.IRX", (u_int)"\\MODULES\\PADMAN.IRX",
    (u_int)"\\MODULES\\LIBSD.IRX", (u_int)"\\MODULES\\MODHSYN.IRX", (u_int)"\\MODULES\\MODMIDI.IRX", (u_int)"\\MODULES\\MODMSIN.IRX",
    (u_int)"\\MODULES\\CDROM\\KOEIADS.IRX", (u_int)"\\MODULES\\CDROM\\KESSOUND.IRX"
};
/* 0x32d630 .data 32 B */
u_int gPacket[8] = {
    0
};
/* 0x32d650 .data 64 B */
u_int gVif1Packet[16] = {
    0
};
/* 0x32d690 .data 816 B */
u_int gDBuff[204] = {
    0
};
/* 0x3bb688 .sdata 4 B */
static u_int FeedBackID[1] = {
    0
};
/* 0x3bb6a4 .sdata 4 B */
u_int gResV_div[1] = {
    0
};
/* 0x3bb6a8 .sdata 4 B */
u_int gScreenX[1] = {
    0
};
/* 0x3bb6ac .sdata 4 B */
u_int gScreenY[1] = {
    0
};
/* 0x3bb6b0 .sdata 4 B */
u_int giVSyncCnt[1] = {
    0
};
/* 0x3bb6b4 .sdata 4 B */
u_int giFrameCnt[1] = {
    0
};
/* 0x3bb6b8 .sdata 4 B */
u_int gResH[1] = {
    0
};
/* 0x3bb6bc .sdata 4 B */
u_int gResV[1] = {
    0
};
/* 0x3bb6c0 .sdata 4 B */
u_int gInterraceMode[1] = {
    0
};
/* 0x3bb6c8 .sdata 8 B */
u_int pad_old[2] = {
    0
};
/* 0x3bb6d0 .sdata 8 B */
u_int pad_data[2] = {
    0
};
/* 0x3bb6d8 .sdata 8 B */
u_int pad_tr[2] = {
    0
};
/* 0x3bb6e0 .sdata 8 B */
u_int pad_rp[2] = {
    0
};
/* 0x3bb6e8 .sdata 8 B */
u_int gClearColor[2] = {
    0
};
/* 0x3bb6f0 .sdata 4 B */
u_int gbMainRun[1] = {
    0
};
/* 0x3bb6f4 .sdata 4 B */
u_int gbDrawFlag[1] = {
    0
};
/* 0x3bb6f8 .sdata 4 B */
u_int gbCrtOnFlag[1] = {
    0
};
/* 0x3bb6fc .sdata 1 B */
u_char gbCrtBCol_R[1] = {
    0x00
};
/* 0x3bb6fd .sdata 1 B */
u_char gbCrtBCol_G[1] = {
    0x00
};
/* 0x3bb6fe .sdata 1 B */
u_char gbCrtBCol_B[1] = {
    0x00
};
/* 0x3bb700 .sdata 4 B */
u_int giIntcHandlerID[1] = {
    0
};
/* 0x3bb704 .sdata 4 B */
u_int gpDBuffPtr[1] = {
    0
};
/* 0x3bb708 .sdata 4 B */
u_int gDrawDmaChan[1] = {
    0
};
/* 0x3bb70c .sdata 4 B */
u_int gVU1DmaChan[1] = {
    0
};
/* 0x3bb710 .sdata 4 B */
u_int giDispFrame[1] = {
    0
};
/* 0x3bcd80 .sbss 4 B, size from next symbol */
static u_char gUserCallBack[4];
/* 0x3bd160 .bss 64 B, size from next symbol */
static u_char Crtc1DispEnv[64];
