/* Data of 052_farscene.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int far_col[8];
static u_int sky_col[8];
extern u_int base_ang_buff[8];
extern u_int Fog_color[4];
extern u_int Sky_color[4];
extern u_int Sky_bright[4];
extern u_int Fscene_tex0[8];
extern u_int Fscenes[440];
extern u_int Fscene_base_ang[1];
extern u_int Stage_last_tex0add[2];
extern u_int FsOfsx[1];

/* 0x371660 .data 32 B */
static u_int far_col[8] = {
    0x01e8d0b8, 0x01f1e5d3, 0x01432223, 0x015296f8,
    0x0126140a, 0x01decef6, 0x01100800, 0x01100800
};
/* 0x371680 .data 32 B */
static u_int sky_col[8] = {
    0x01985028, 0x01f59b59, 0x0189494b, 0x01101018,
    0x01281004, 0x0191565a, 0x01000000, 0x01000000
};
/* 0x3716a0 .data 32 B */
u_int base_ang_buff[8] = {
    0x3e0f5c29, 0x3df5c28f, 0x3d75c28f, 0x3df5c28f,
    0x3d75c28f, 0x3d75c28f, 0x3df5c28f, 0x3df5c28f
};
/* 0x3716c0 .data 16 B */
u_int Fog_color[4] = {
    0x000000cc, 0x000000f3, 0x000000ff, 0x00000001
};
/* 0x3716d0 .data 16 B */
u_int Sky_color[4] = {
    0x000000cc, 0x000000f3, 0x000000ff, 0x00000001
};
/* 0x3716e0 .data 16 B */
u_int Sky_bright[4] = {
    0x00000080, 0x00000080, 0x00000080, 0x00000001
};
/* 0x3716f0 .data 32 B */
u_int Fscene_tex0[8] = {
    0
};
/* 0x371710 .data 1760 B */
u_int Fscenes[440] = {
    0
};
/* 0x3bc110 .sdata 4 B */
u_int Fscene_base_ang[1] = {
    0
};
/* 0x3bc118 .sdata 8 B */
u_int Stage_last_tex0add[2] = {
    0
};
/* 0x3bc120 .sdata 4 B */
u_int FsOfsx[1] = {
    0
};
