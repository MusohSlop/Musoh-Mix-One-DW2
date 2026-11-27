/* Data of 079_crystal.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int CrystalCubeFace[24];
static u_int CrystalCubeVert[32];
static u_int CrystalPlateVert[8];
static u_char CrystalWorkBufferAddr[8];
static u_char CrystalManage[192];
static u_char CrystalCubePkt[15552];
static u_char CrystalPlatePkt[2592];
static u_char CrystalNormals[96];
static u_char CrystalEyeDir[16];
static u_char CrystalReflectDir[16];
static u_char CrystalLocalScrMatrixReal[64];
static u_char CrystalLocalScrMatrixNoRot[64];
static u_char CrystalLocalRotMatrix[64];
static u_char CrystalPlateZ[16];
static u_char CrystalSortTable[72];
static u_char CrystalSortPlate[24];

/* 0x383ed0 .data 96 B */
static u_int CrystalCubeFace[24] = {
    0x00000000, 0x00000003, 0x00000004, 0x00000007,
    0x00000001, 0x00000002, 0x00000000, 0x00000003,
    0x00000005, 0x00000006, 0x00000001, 0x00000002,
    0x00000004, 0x00000007, 0x00000005, 0x00000006,
    0x00000007, 0x00000003, 0x00000006, 0x00000002,
    0x00000004, 0x00000005, 0x00000000, 0x00000001
};
/* 0x383f30 .data 128 B */
static u_int CrystalCubeVert[32] = {
    0xc2800000, 0x42800000, 0xc2800000, 0x3f800000,
    0xc2800000, 0x42800000, 0x42800000, 0x3f800000,
    0x42800000, 0x42800000, 0x42800000, 0x3f800000,
    0x42800000, 0x42800000, 0xc2800000, 0x3f800000,
    0xc2800000, 0xc2800000, 0xc2800000, 0x3f800000,
    0xc2800000, 0xc2800000, 0x42800000, 0x3f800000,
    0x42800000, 0xc2800000, 0x42800000, 0x3f800000,
    0x42800000, 0xc2800000, 0xc2800000, 0x3f800000
};
/* 0x383fb0 .data 32 B */
static u_int CrystalPlateVert[8] = {
    0xc2800000, 0xc1800000, 0x00000000, 0x3f800000,
    0x42800000, 0x41800000, 0x00000000, 0x3f800000
};
/* 0x3bcee0 .sbss 8 B, size from next symbol */
static u_char CrystalWorkBufferAddr[8];
/* 0x4674a0 .bss 192 B, size from next symbol */
static u_char CrystalManage[192];
/* 0x467560 .bss 15552 B, size from next symbol */
static u_char CrystalCubePkt[15552];
/* 0x46b220 .bss 2592 B, size from next symbol */
static u_char CrystalPlatePkt[2592];
/* 0x46bc40 .bss 96 B, size from next symbol */
static u_char CrystalNormals[96];
/* 0x46bca0 .bss 16 B, size from next symbol */
static u_char CrystalEyeDir[16];
/* 0x46bcb0 .bss 16 B, size from next symbol */
static u_char CrystalReflectDir[16];
/* 0x46bcc0 .bss 64 B, size from next symbol */
static u_char CrystalLocalScrMatrixReal[64];
/* 0x46bd00 .bss 64 B, size from next symbol */
static u_char CrystalLocalScrMatrixNoRot[64];
/* 0x46bd40 .bss 64 B, size from next symbol */
static u_char CrystalLocalRotMatrix[64];
/* 0x46bd80 .bss 16 B, size from next symbol */
static u_char CrystalPlateZ[16];
/* 0x46bd90 .bss 72 B, size from next symbol */
static u_char CrystalSortTable[72];
/* 0x46bdd8 .bss 24 B, size from next symbol */
static u_char CrystalSortPlate[24];
