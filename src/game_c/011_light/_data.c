/* Data of 011_light.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   gLocalLightColor+0x10: pointer to static gArrowBuf of 041_arrow.c (+0xab0)
 */


static u_int cof_buff[96];
static u_int gLocalLightColor[7];
extern u_int Light_cof[16];
extern u_int NLMATRIX[16];
extern u_int NCMATRIX[16];
extern u_int Stage_lightp[1];
extern u_int Now_lightp[1];
static u_char Light_chara0[16];
static u_char Light_stage0[16];
static u_char Ambient[16];
static u_char Ambient_stage[16];
static u_char Light_stgeffc[16];
static u_char Light_stgeffd[16];
static u_char gLightInfo[96];
static u_char gLocalLight[48];

/* 0x3369c0 .data 384 B */
static u_int cof_buff[96] = {
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f6b851f,
    0x3f6b851f, 0x3f6b851f, 0x3f51eb85, 0x3f428f5c,
    0x3f3d70a4, 0x3f70a3d7, 0x3f70a3d7, 0x3f70a3d7,
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f3851ec,
    0x3f3851ec, 0x3f3851ec, 0x3f51eb85, 0x3f4ccccd,
    0x3f4ccccd, 0x3f666666, 0x3f666666, 0x3f666666,
    0x3f99999a, 0x3f99999a, 0x3fa66666, 0x3f9eb852,
    0x3f9eb852, 0x3fab851f, 0x3ecccccd, 0x3ee147ae,
    0x3f000000, 0x3ecccccd, 0x3ecccccd, 0x3ec28f5c,
    0x3f7ae148, 0x3f6b851f, 0x3f7ae148, 0x3f6147ae,
    0x3f4ccccd, 0x3f5c28f6, 0x3ef5c28f, 0x3eeb851f,
    0x3f3851ec, 0x3f666666, 0x3f428f5c, 0x3f7ae148,
    0x3f333333, 0x3f333333, 0x3f4ccccd, 0x3f800000,
    0x3f800000, 0x3f8ccccd, 0x3f23d70a, 0x3f23d70a,
    0x3f333333, 0x3f5c28f6, 0x3f570a3d, 0x3f3d70a4,
    0x3f75c28f, 0x3f666666, 0x3f6147ae, 0x3f6147ae,
    0x3f47ae14, 0x3f570a3d, 0x3f28f5c3, 0x3f147ae1,
    0x3f19999a, 0x3f51eb85, 0x3f147ae1, 0x3eb851ec,
    0x3f800000, 0x3f800000, 0x3f8ccccd, 0x3f800000,
    0x3f800000, 0x3f8ccccd, 0x3f19999a, 0x3f19999a,
    0x3f333333, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f8ccccd, 0x3f8ccccd,
    0x3f8ccccd, 0x3f99999a, 0x3ee147ae, 0x3ee147ae,
    0x3eeb851f, 0x3f800000, 0x3f800000, 0x3f800000
};
/* 0x336b40 .data 28 B */
static u_int gLocalLightColor[7] = {
    0x00000080, 0x00008000, 0x00800000, 0x00008080,
    0x00404080, 0x00808080, 0x00f3f3f3
};
/* 0x336b60 .data 64 B */
u_int Light_cof[16] = {
    0
};
/* 0x336ba0 .data 64 B */
u_int NLMATRIX[16] = {
    0
};
/* 0x336be0 .data 64 B */
u_int NCMATRIX[16] = {
    0
};
/* 0x3bb768 .sdata 4 B */
u_int Stage_lightp[1] = {
    0
};
/* 0x3bb76c .sdata 4 B */
u_int Now_lightp[1] = {
    0
};
/* 0x3be540 .bss 16 B, size from next symbol */
static u_char Light_chara0[16];
/* 0x3be550 .bss 16 B, size from next symbol */
static u_char Light_stage0[16];
/* 0x3be560 .bss 16 B, size from next symbol */
static u_char Ambient[16];
/* 0x3be570 .bss 16 B, size from next symbol */
static u_char Ambient_stage[16];
/* 0x3be580 .bss 16 B, size from next symbol */
static u_char Light_stgeffc[16];
/* 0x3be590 .bss 16 B, size from next symbol */
static u_char Light_stgeffd[16];
/* 0x3be5a0 .bss 96 B, size from next symbol */
static u_char gLightInfo[96];
/* 0x3be600 .bss 48 B, size from next symbol */
static u_char gLocalLight[48];
