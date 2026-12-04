/* Data of 003_system.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int gDither[4];
static u_int gSetDIMX[32];
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* (PC: no IOP modules to load: init_system) */
static u_int iop_modules[11];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: the two frame packets are four pointers each (main_callback.c, set_main_callback.c: GifPacket) */
extern u_int gPacket[16] __attribute__((aligned(16)));
#else
extern u_int gPacket[8];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int gVif1Packet[36] __attribute__((aligned(16)));
#else
extern u_int gVif1Packet[16];
#endif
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int gpDBuffPtr[2] __attribute__((aligned(16)));
#else
extern u_int gpDBuffPtr[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int gDrawDmaChan[2] __attribute__((aligned(16)));
#else
extern u_int gDrawDmaChan[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int gVU1DmaChan[2] __attribute__((aligned(16)));
#else
extern u_int gVU1DmaChan[1];
#endif
extern u_int giDispFrame[1];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int gUserCallBack[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char gUserCallBack[4];
#endif
static u_char Crtc1DispEnv[64];

/* .data 16 B */
u_int gDither[4] = {
    0x24353524, 0x24353524, 0x60717160, 0x60717160
};
/* .data 128 B */
static u_int gSetDIMX[32] = {
    0x70000002, 0x00000000, 0x00000000, 0x00000000,
    0x00008001, 0x10000000, 0x0000000e, 0x00000000,
    0x24353524, 0x24353524, 0x00000044, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x70000002, 0x00000000, 0x00000000, 0x00000000,
    0x00008001, 0x10000000, 0x0000000e, 0x00000000,
    0x60717160, 0x60717160, 0x00000044
};
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
/* .data 44 B */
static u_int iop_modules[11] = {
    (u_int)"\\MODULES\\SIO2MAN.IRX", (u_int)"\\MODULES\\MCMAN.IRX", (u_int)"\\MODULES\\MCSERV.IRX", (u_int)"\\MODULES\\PADMAN.IRX",
    (u_int)"\\MODULES\\LIBSD.IRX", (u_int)"\\MODULES\\MODHSYN.IRX", (u_int)"\\MODULES\\MODMIDI.IRX", (u_int)"\\MODULES\\MODMSIN.IRX",
    (u_int)"\\MODULES\\CDROM\\KOEIADS.IRX", (u_int)"\\MODULES\\CDROM\\KESSOUND.IRX"
};
#endif
/* .data 32 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
u_int gPacket[16] __attribute__((aligned(16))) = {
    0
};
#else
u_int gPacket[8] = {
    0
};
#endif
/* .data 64 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 96 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int gVif1Packet[36] __attribute__((aligned(16))) = {
    0
};
#else
u_int gVif1Packet[16] = {
    0
};
#endif
/* .data 816 B */
u_int gDBuff[204] = {
    0
};
/* .sdata 4 B */
static u_int FeedBackID[1] = {
    0
};
/* .sdata 4 B */
u_int gResV_div[1] = {
    0
};
/* .sdata 4 B */
u_int gScreenX[1] = {
    0
};
/* .sdata 4 B */
u_int gScreenY[1] = {
    0
};
/* .sdata 4 B */
u_int giVSyncCnt[1] = {
    0
};
/* .sdata 4 B */
u_int giFrameCnt[1] = {
    0
};
/* .sdata 4 B */
u_int gResH[1] = {
    0
};
/* .sdata 4 B */
u_int gResV[1] = {
    0
};
/* .sdata 4 B */
u_int gInterraceMode[1] = {
    0
};
/* .sdata 8 B */
u_int pad_old[2] = {
    0
};
/* .sdata 8 B */
u_int pad_data[2] = {
    0
};
/* .sdata 8 B */
u_int pad_tr[2] = {
    0
};
/* .sdata 8 B */
u_int pad_rp[2] = {
    0
};
/* .sdata 8 B */
u_int gClearColor[2] = {
    0
};
/* .sdata 4 B */
u_int gbMainRun[1] = {
    0
};
/* .sdata 4 B */
u_int gbDrawFlag[1] = {
    0
};
/* .sdata 4 B */
u_int gbCrtOnFlag[1] = {
    0
};
/* .sdata 1 B */
u_char gbCrtBCol_R[1] = {
    0x00
};
/* .sdata 1 B */
u_char gbCrtBCol_G[1] = {
    0x00
};
/* .sdata 1 B */
u_char gbCrtBCol_B[1] = {
    0x00
};
/* .sdata 4 B */
u_int giIntcHandlerID[1] = {
    0
};
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int gpDBuffPtr[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int gpDBuffPtr[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int gDrawDmaChan[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int gDrawDmaChan[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int gVU1DmaChan[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int gVU1DmaChan[1] = {
    0
};
#endif
/* .sdata 4 B */
u_int giDispFrame[1] = {
    0
};
/* .sbss 4 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int gUserCallBack[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char gUserCallBack[4];
#endif
/* .bss 64 B, size from next symbol */
static u_char Crtc1DispEnv[64];
