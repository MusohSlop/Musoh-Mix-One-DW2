/* Data of 079_crystal.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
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

/* .data 96 B */
static u_int CrystalCubeFace[24] = {
    0x00000000, 0x00000003, 0x00000004, 0x00000007,
    0x00000001, 0x00000002, 0x00000000, 0x00000003,
    0x00000005, 0x00000006, 0x00000001, 0x00000002,
    0x00000004, 0x00000007, 0x00000005, 0x00000006,
    0x00000007, 0x00000003, 0x00000006, 0x00000002,
    0x00000004, 0x00000005, 0x00000000, 0x00000001
};
/* .data 128 B */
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
/* .data 32 B */
static u_int CrystalPlateVert[8] = {
    0xc2800000, 0xc1800000, 0x00000000, 0x3f800000,
    0x42800000, 0x41800000, 0x00000000, 0x3f800000
};
/* .sbss 8 B, size from next symbol */
static u_char CrystalWorkBufferAddr[8];
/* .bss 192 B, size from next symbol */
static u_char CrystalManage[192];
/* .bss 15552 B, size from next symbol */
static u_char CrystalCubePkt[15552];
/* .bss 2592 B, size from next symbol */
static u_char CrystalPlatePkt[2592];
/* .bss 96 B, size from next symbol */
static u_char CrystalNormals[96];
/* .bss 16 B, size from next symbol */
static u_char CrystalEyeDir[16];
/* .bss 16 B, size from next symbol */
static u_char CrystalReflectDir[16];
/* .bss 64 B, size from next symbol */
static u_char CrystalLocalScrMatrixReal[64];
/* .bss 64 B, size from next symbol */
static u_char CrystalLocalScrMatrixNoRot[64];
/* .bss 64 B, size from next symbol */
static u_char CrystalLocalRotMatrix[64];
/* .bss 16 B, size from next symbol */
static u_char CrystalPlateZ[16];
/* .bss 72 B, size from next symbol */
static u_char CrystalSortTable[72];
/* .bss 24 B, size from next symbol */
static u_char CrystalSortPlate[24];
