/* Data of 008_mdlview.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int gInitVU1Packet[16];
static u_int sym_amb_item_atk_195[4] __asm__("amb_item_atk.195");
static u_int sym_amb_item_def_196[4] __asm__("amb_item_def.196");
static u_int sym_amb_item_musou_197[4] __asm__("amb_item_musou.197");
static u_int sym_ambient_198[4] __asm__("ambient.198");
static u_int gDispShadowHead[16];

/* 0x3368a0 .data 64 B */
static u_int gInitVU1Packet[16] = {
    0x11000000, 0x00000000, 0x00000000, 0x50000003,
    0x00008002, 0x10000000, 0x0000000e, 0x00000000,
    0x0005000d, 0x00000000, 0x00000048, 0x00000000,
    0x00008080, 0x00000080, 0x0000003b
};
/* 0x3368e0 .data 16 B */
static u_int sym_amb_item_atk_195[4] __asm__("amb_item_atk.195") = {
    0x43400000, 0x42c00000, 0x42c00000
};
/* 0x3368f0 .data 16 B */
static u_int sym_amb_item_def_196[4] __asm__("amb_item_def.196") = {
    0x42c00000, 0x43400000, 0x42c00000
};
/* 0x336900 .data 16 B */
static u_int sym_amb_item_musou_197[4] __asm__("amb_item_musou.197") = {
    0x43400000, 0x43400000, 0x42c00000
};
/* 0x336910 .data 16 B */
static u_int sym_ambient_198[4] __asm__("ambient.198") = {
    0x42cccccd, 0x42cccccd, 0x42cccccd
};
/* 0x336920 .data 64 B */
static u_int gDispShadowHead[16] = {
    0x11000000, 0x00000000, 0x00000000, 0x50000003,
    0x00008002, 0x10000000, 0x0000000e, 0x00000000,
    0x00000044, 0x00000000, 0x00000043, 0x00000000,
    0x00051ff9, 0x00000000, 0x00000048
};
