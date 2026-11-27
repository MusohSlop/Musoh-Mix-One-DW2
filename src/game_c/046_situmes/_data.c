/* Data of 046_situmes.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   situation_message+0x0: pointer 0x3aabd0 into anonymous .rodata
 *   situation_message+0x4: pointer 0x3aabb0 into anonymous .rodata
 *   situation_message+0x8: pointer 0x3aab90 into anonymous .rodata
 *   situation_message+0xc: pointer 0x3aab60 into anonymous .rodata
 *   situation_message+0x10: pointer 0x3aab30 into anonymous .rodata
 *   situation_message+0x14: pointer 0x3aab00 into anonymous .rodata
 *   situation_message+0x18: pointer 0x3aaad0 into anonymous .rodata
 *   situation_message+0x1c: pointer 0x3aaaa8 into anonymous .rodata
 *   situation_message+0x20: pointer 0x3aaa78 into anonymous .rodata
 *   situation_message+0x24: pointer 0x3aaa48 into anonymous .rodata
 *   situation_message+0x28: pointer 0x3aaa20 into anonymous .rodata
 *   situation_message+0x2c: pointer 0x3aaa08 into anonymous .rodata
 *   situation_message+0x30: pointer 0x3aa9f0 into anonymous .rodata
 *   situation_message+0x34: pointer 0x3aa9c0 into anonymous .rodata
 *   situation_message+0x38: pointer 0x3aa9a8 into anonymous .rodata
 *   situation_message+0x3c: pointer 0x3aa980 into anonymous .rodata
 *   situation_message+0x40: pointer 0x3aa968 into anonymous .rodata
 *   situation_message+0x44: pointer 0x3aa950 into anonymous .rodata
 *   situation_message+0x48: pointer 0x3aa920 into anonymous .rodata
 *   situation_message+0x4c: pointer 0x3aa8f0 into anonymous .rodata
 *   situation_message+0x50: pointer 0x3aa8c0 into anonymous .rodata
 *   situation_message+0x54: pointer 0x3aa898 into anonymous .rodata
 *   situation_message+0x58: pointer 0x3aa868 into anonymous .rodata
 *   situation_message+0x5c: pointer 0x3aa840 into anonymous .rodata
 *   situation_message+0x60: pointer 0x3aa898 into anonymous .rodata
 *   situation_message+0x64: pointer 0x3aa828 into anonymous .rodata
 *   situation_message+0x68: pointer 0x3aa810 into anonymous .rodata
 *   situation_message+0x70: pointer 0x3aa7c0 into anonymous .rodata
 *   situation_message+0x74: pointer 0x3aa798 into anonymous .rodata
 *   situation_message+0x78: pointer 0x3aa778 into anonymous .rodata
 *   situation_message+0x7c: pointer 0x3aa758 into anonymous .rodata
 *   situation_message+0x80: pointer 0x3aa738 into anonymous .rodata
 *   situation_message+0x84: pointer 0x3aa718 into anonymous .rodata
 *   situation_message+0x88: pointer 0x3aa700 into anonymous .rodata
 *   situation_message+0x8c: pointer 0x3aa6c8 into anonymous .rodata
 *   situation_message+0x90: pointer 0x3aa6a8 into anonymous .rodata
 *   situation_message+0x94: pointer 0x3aa690 into anonymous .rodata
 *   situation_message+0x98: pointer 0x3aa678 into anonymous .rodata
 *   situation_message+0x9c: pointer 0x3aa660 into anonymous .rodata
 *   situation_message+0xa0: pointer 0x3aa648 into anonymous .rodata
 *   situation_message+0xa4: pointer 0x3aa620 into anonymous .rodata
 *   situation_message+0xa8: pointer 0x3aa5f8 into anonymous .rodata
 *   situation_message+0xac: pointer 0x3aa5d8 into anonymous .rodata
 *   situation_message+0xb0: pointer 0x3aa5a0 into anonymous .rodata
 *   situation_message+0xb4: pointer 0x3aa568 into anonymous .rodata
 *   situation_message+0xb8: pointer 0x3aa530 into anonymous .rodata
 *   situation_message+0xbc: pointer 0x3aa508 into anonymous .rodata
 *   situation_message+0xc0: pointer 0x3aa4f0 into anonymous .rodata
 *   situation_message+0xc4: pointer 0x3aa4c0 into anonymous .rodata
 *   situation_message+0xc8: pointer 0x3aa498 into anonymous .rodata
 *   situation_message+0xcc: pointer 0x3aa480 into anonymous .rodata
 *   situation_message+0xd0: pointer 0x3aa468 into anonymous .rodata
 *   situation_message+0xd4: pointer 0x3aa440 into anonymous .rodata
 *   situation_message+0xd8: pointer 0x3aa420 into anonymous .rodata
 *   situation_message+0xdc: pointer 0x3aa3f8 into anonymous .rodata
 *   situation_message+0xe0: pointer 0x3aa3d0 into anonymous .rodata
 *   situation_message+0xe4: pointer 0x3aa3a8 into anonymous .rodata
 *   situation_message+0xe8: pointer 0x3aa380 into anonymous .rodata
 *   situation_message+0xec: pointer 0x3aa358 into anonymous .rodata
 *   situation_message+0xf0: pointer 0x3aa328 into anonymous .rodata
 *   situation_message+0xf4: pointer 0x3aa2f8 into anonymous .rodata
 *   situation_message+0xf8: pointer 0x3aa2c0 into anonymous .rodata
 *   situation_message+0xfc: pointer 0x3aa278 into anonymous .rodata
 *   situation_message+0x100: pointer 0x3aa238 into anonymous .rodata
 *   situation_message+0x104: pointer 0x3aa1f8 into anonymous .rodata
 *   situation_message+0x108: pointer 0x3aa1c0 into anonymous .rodata
 *   situation_message+0x10c: pointer 0x3aa188 into anonymous .rodata
 *   situation_message+0x110: pointer 0x3aa168 into anonymous .rodata
 *   situation_message+0x114: pointer 0x3aa140 into anonymous .rodata
 *   situation_message+0x118: pointer 0x3aa108 into anonymous .rodata
 *   situation_message+0x11c: pointer 0x3aa0e0 into anonymous .rodata
 *   situation_message+0x120: pointer 0x3aa0b8 into anonymous .rodata
 *   situation_message+0x124: pointer 0x3aa088 into anonymous .rodata
 *   situation_message+0x128: pointer 0x3aa048 into anonymous .rodata
 *   situation_message+0x12c: pointer 0x3aa008 into anonymous .rodata
 *   situation_message+0x130: pointer 0x3a9fd8 into anonymous .rodata
 *   situation_message+0x134: pointer 0x3a9fa8 into anonymous .rodata
 *   situation_message+0x138: pointer 0x3a9f68 into anonymous .rodata
 *   situation_message+0x13c: pointer 0x3a9f40 into anonymous .rodata
 *   situation_message+0x140: pointer 0x3a9f00 into anonymous .rodata
 *   situation_message+0x144: pointer 0x3a9ec8 into anonymous .rodata
 *   situation_message+0x148: pointer 0x3a9e90 into anonymous .rodata
 *   situation_message+0x14c: pointer 0x3a9e48 into anonymous .rodata
 *   situation_message+0x150: pointer 0x3a9e18 into anonymous .rodata
 *   situation_message+0x154: pointer 0x3a9dc8 into anonymous .rodata
 *   situation_message+0x158: pointer 0x3a9d88 into anonymous .rodata
 *   situation_message+0x15c: pointer 0x3a9d50 into anonymous .rodata
 *   situation_message+0x160: pointer 0x3a9d20 into anonymous .rodata
 *   situation_message+0x164: pointer 0x3a9cf0 into anonymous .rodata
 *   situation_message+0x168: pointer 0x3a9cb0 into anonymous .rodata
 *   situation_message+0x16c: pointer 0x3a9c80 into anonymous .rodata
 *   situation_message+0x170: pointer 0x3a9c50 into anonymous .rodata
 *   situation_message+0x174: pointer 0x3a9c18 into anonymous .rodata
 *   situation_message+0x178: pointer 0x3a9be8 into anonymous .rodata
 *   situation_message+0x17c: pointer 0x3a9bc0 into anonymous .rodata
 *   situation_message+0x180: pointer 0x3a9b98 into anonymous .rodata
 *   situation_message+0x184: pointer 0x3a9b80 into anonymous .rodata
 *   situation_message+0x188: pointer 0x3a9b58 into anonymous .rodata
 *   situation_message+0x18c: pointer 0x3a9b28 into anonymous .rodata
 *   situation_message+0x190: pointer 0x3a9af8 into anonymous .rodata
 *   situation_message+0x194: pointer 0x3a9ab8 into anonymous .rodata
 *   situation_message+0x198: pointer 0x3a9a68 into anonymous .rodata
 *   situation_message+0x19c: pointer 0x3a9a30 into anonymous .rodata
 *   situation_message+0x1a0: pointer 0x3a9a08 into anonymous .rodata
 *   situation_message+0x1a4: pointer 0x3a99e0 into anonymous .rodata
 *   situation_message+0x1a8: pointer 0x3a99b0 into anonymous .rodata
 *   situation_message+0x1ac: pointer 0x3a9990 into anonymous .rodata
 *   situation_message+0x1b0: pointer 0x3a9978 into anonymous .rodata
 *   situation_message+0x1b4: pointer 0x3a9940 into anonymous .rodata
 *   situation_message+0x1b8: pointer 0x3a9910 into anonymous .rodata
 *   situation_message+0x1bc: pointer 0x3a98f8 into anonymous .rodata
 *   situation_message+0x1c0: pointer 0x3a98b8 into anonymous .rodata
 *   situation_message+0x1c4: pointer 0x3a9888 into anonymous .rodata
 *   situation_message+0x1c8: pointer 0x3a9850 into anonymous .rodata
 *   situation_message+0x1cc: pointer 0x3a9810 into anonymous .rodata
 *   situation_message+0x1d0: pointer 0x3a97d0 into anonymous .rodata
 *   situation_message+0x1d8: pointer 0x3a9780 into anonymous .rodata
 *   situation_message+0x1dc: pointer 0x3a9740 into anonymous .rodata
 *   situation_message+0x1e0: pointer 0x3a9718 into anonymous .rodata
 *   situation_message+0x1e4: pointer 0x3a96e0 into anonymous .rodata
 *   situation_message+0x1e8: pointer 0x3a96b8 into anonymous .rodata
 *   situation_message+0x1ec: pointer 0x3a9680 into anonymous .rodata
 *   situation_message+0x1f0: pointer 0x3a9640 into anonymous .rodata
 *   situation_message+0x1f4: pointer 0x3a9600 into anonymous .rodata
 *   situation_message+0x1f8: pointer 0x3a95b8 into anonymous .rodata
 *   situation_message+0x1fc: pointer 0x3a9578 into anonymous .rodata
 *   situation_message+0x204: pointer 0x3a9528 into anonymous .rodata
 *   situation_message+0x208: pointer 0x3a9500 into anonymous .rodata
 *   situation_message+0x20c: pointer 0x3a94e0 into anonymous .rodata
 *   situation_message+0x210: pointer 0x3a94b8 into anonymous .rodata
 *   situation_message+0x214: pointer 0x3a9480 into anonymous .rodata
 *   situation_message+0x218: pointer 0x3a9440 into anonymous .rodata
 *   situation_message+0x21c: pointer 0x3a9410 into anonymous .rodata
 *   situation_message+0x220: pointer 0x3a93e0 into anonymous .rodata
 *   situation_message+0x224: pointer 0x3a93b0 into anonymous .rodata
 *   situation_message+0x228: pointer 0x3a9360 into anonymous .rodata
 *   situation_message+0x22c: pointer 0x3a9328 into anonymous .rodata
 *   situation_message+0x230: pointer 0x3a92e8 into anonymous .rodata
 *   situation_message+0x234: pointer 0x3a92b0 into anonymous .rodata
 *   situation_message+0x238: pointer 0x3a9270 into anonymous .rodata
 *   situation_message+0x23c: pointer 0x3a9248 into anonymous .rodata
 *   situation_message+0x240: pointer 0x3a9210 into anonymous .rodata
 *   situation_message+0x244: pointer 0x3a91e0 into anonymous .rodata
 *   situation_message+0x248: pointer 0x3a9198 into anonymous .rodata
 *   situation_message+0x24c: pointer 0x3a9158 into anonymous .rodata
 *   situation_message+0x250: pointer 0x3a9120 into anonymous .rodata
 *   situation_message+0x254: pointer 0x3a9100 into anonymous .rodata
 *   situation_message+0x258: pointer 0x3a90c8 into anonymous .rodata
 *   situation_message+0x25c: pointer 0x3a90b0 into anonymous .rodata
 *   situation_message+0x260: pointer 0x3a9088 into anonymous .rodata
 *   situation_message+0x264: pointer 0x3a9050 into anonymous .rodata
 *   situation_message+0x268: pointer 0x3a9030 into anonymous .rodata
 *   situation_message+0x26c: pointer 0x3a8fe8 into anonymous .rodata
 *   situation_message+0x270: pointer 0x3a8fb0 into anonymous .rodata
 *   situation_message+0x278: pointer 0x3a8f60 into anonymous .rodata
 *   situation_message+0x27c: pointer 0x3a8f30 into anonymous .rodata
 *   situation_message+0x280: pointer 0x3a8f10 into anonymous .rodata
 *   situation_message+0x284: pointer 0x3a8ed0 into anonymous .rodata
 *   situation_message+0x288: pointer 0x3a8eb0 into anonymous .rodata
 *   situation_message+0x28c: pointer 0x3a8e78 into anonymous .rodata
 *   situation_message+0x290: pointer 0x3a8e40 into anonymous .rodata
 *   situation_message+0x294: pointer 0x3a8e08 into anonymous .rodata
 *   situation_message+0x298: pointer 0x3a8dc0 into anonymous .rodata
 *   situation_message+0x29c: pointer 0x3a8d80 into anonymous .rodata
 *   situation_message+0x2a0: pointer 0x3a8d48 into anonymous .rodata
 *   situation_message+0x2a4: pointer 0x3a8d08 into anonymous .rodata
 *   situation_message+0x2a8: pointer 0x3a8ce0 into anonymous .rodata
 *   situation_message+0x2ac: pointer 0x3a8cb0 into anonymous .rodata
 *   situation_message+0x2b0: pointer 0x3a8c78 into anonymous .rodata
 *   situation_message+0x2b4: pointer 0x3a8c48 into anonymous .rodata
 *   situation_message+0x2b8: pointer 0x3a8c18 into anonymous .rodata
 *   situation_message+0x2bc: pointer 0x3a8bd8 into anonymous .rodata
 *   situation_message+0x2c0: pointer 0x3a8b90 into anonymous .rodata
 *   situation_message+0x2c4: pointer 0x3a8b70 into anonymous .rodata
 *   situation_message+0x2c8: pointer 0x3a8b28 into anonymous .rodata
 *   situation_message+0x2cc: pointer 0x3a8af8 into anonymous .rodata
 *   situation_message+0x2d0: pointer 0x3a8ad0 into anonymous .rodata
 *   situation_message+0x2d4: pointer 0x3a8aa8 into anonymous .rodata
 *   situation_message+0x2d8: pointer 0x3a8a68 into anonymous .rodata
 *   situation_message+0x2dc: pointer 0x3a8a38 into anonymous .rodata
 *   situation_message+0x2e0: pointer 0x3a8a08 into anonymous .rodata
 *   situation_message+0x2e4: pointer 0x3a89c8 into anonymous .rodata
 *   situation_message+0x2e8: pointer 0x3a89a0 into anonymous .rodata
 *   situation_message+0x2ec: pointer 0x3a8958 into anonymous .rodata
 *   situation_message+0x2f0: pointer 0x3a8940 into anonymous .rodata
 *   situation_message+0x2f4: pointer 0x3a88f8 into anonymous .rodata
 *   situation_message+0x2f8: pointer 0x3a88b0 into anonymous .rodata
 *   situation_message+0x2fc: pointer 0x3a8870 into anonymous .rodata
 *   situation_message+0x300: pointer 0x3a8830 into anonymous .rodata
 *   situation_message+0x304: pointer 0x3a87f0 into anonymous .rodata
 *   situation_message+0x308: pointer 0x3a87b0 into anonymous .rodata
 *   situation_message+0x30c: pointer 0x3a8780 into anonymous .rodata
 *   situation_message+0x310: pointer 0x3a8738 into anonymous .rodata
 *   situation_message+0x314: pointer 0x3a8708 into anonymous .rodata
 *   situation_message+0x318: pointer 0x3a86e8 into anonymous .rodata
 *   situation_message+0x31c: pointer 0x3a86b0 into anonymous .rodata
 *   situation_message+0x324: pointer 0x3a8658 into anonymous .rodata
 *   situation_message+0x328: pointer 0x3a8608 into anonymous .rodata
 *   situation_message+0x32c: pointer 0x3a85c0 into anonymous .rodata
 *   situation_message+0x330: pointer 0x3a8578 into anonymous .rodata
 *   situation_message+0x334: pointer 0x3a8538 into anonymous .rodata
 *   situation_message+0x338: pointer 0x3a84f8 into anonymous .rodata
 *   situation_message+0x340: pointer 0x3a84a0 into anonymous .rodata
 *   situation_message+0x344: pointer 0x3a8468 into anonymous .rodata
 *   situation_message+0x348: pointer 0x3a8428 into anonymous .rodata
 *   situation_message+0x34c: pointer 0x3a8400 into anonymous .rodata
 *   situation_message+0x350: pointer 0x3a83e0 into anonymous .rodata
 *   situation_message+0x354: pointer 0x3a83a8 into anonymous .rodata
 *   situation_message+0x358: pointer 0x3a8380 into anonymous .rodata
 *   situation_message+0x35c: pointer 0x3a8340 into anonymous .rodata
 *   situation_message+0x364: pointer 0x3a82e8 into anonymous .rodata
 *   situation_message+0x368: pointer 0x3a8298 into anonymous .rodata
 *   situation_message+0x36c: pointer 0x3a8250 into anonymous .rodata
 *   situation_message+0x370: pointer 0x3a8220 into anonymous .rodata
 *   situation_message+0x374: pointer 0x3a81e0 into anonymous .rodata
 *   situation_message+0x378: pointer 0x3a81a0 into anonymous .rodata
 *   situation_message+0x37c: pointer 0x3a8178 into anonymous .rodata
 *   situation_message+0x380: pointer 0x3a8140 into anonymous .rodata
 *   situation_message+0x384: pointer 0x3a8100 into anonymous .rodata
 *   situation_message+0x388: pointer 0x3a80c0 into anonymous .rodata
 *   situation_message+0x38c: pointer 0x3a8080 into anonymous .rodata
 *   situation_message+0x390: pointer 0x3a8040 into anonymous .rodata
 *   situation_message+0x394: pointer 0x3a8000 into anonymous .rodata
 *   situation_message+0x39c: pointer 0x3a7fc0 into anonymous .rodata
 *   situation_message+0x3a0: pointer 0x3a7f80 into anonymous .rodata
 *   situation_message+0x3a8: pointer 0x3a7f38 into anonymous .rodata
 *   name_table+0x10: pointer 0x3bc090 into anonymous .sdata
 */

extern u_char OptionOpEdInput[];
extern u_char _dtoa_r[];

static u_int situation_message[236];
static u_int name_table[5];
static u_int situ_mes_data[354];
extern u_int scenario_data[544];
extern u_int situ_save_data[272];
extern u_int situation_data[644];

/* 0x36e8b0 .data 944 B */
static u_int situation_message[236] = {
    0x003aabd0, 0x003aabb0, 0x003aab90, 0x003aab60,
    0x003aab30, 0x003aab00, 0x003aaad0, 0x003aaaa8,
    0x003aaa78, 0x003aaa48, 0x003aaa20, 0x003aaa08,
    0x003aa9f0, 0x003aa9c0, 0x003aa9a8, 0x003aa980,
    0x003aa968, 0x003aa950, 0x003aa920, 0x003aa8f0,
    0x003aa8c0, 0x003aa898, 0x003aa868, 0x003aa840,
    0x003aa898, 0x003aa828, 0x003aa810, (u_int)"\226{\220w\213\352\220\355\216\212\213}\227\210\211\207\202\271\202\346\201I\201I",
    0x003aa7c0, 0x003aa798, 0x003aa778, 0x003aa758,
    0x003aa738, 0x003aa718, 0x003aa700, 0x003aa6c8,
    0x003aa6a8, 0x003aa690, 0x003aa678, 0x003aa660,
    0x003aa648, 0x003aa620, 0x003aa5f8, 0x003aa5d8,
    0x003aa5a0, 0x003aa568, 0x003aa530, 0x003aa508,
    0x003aa4f0, 0x003aa4c0, 0x003aa498, 0x003aa480,
    0x003aa468, 0x003aa440, 0x003aa420, 0x003aa3f8,
    0x003aa3d0, 0x003aa3a8, 0x003aa380, 0x003aa358,
    0x003aa328, 0x003aa2f8, 0x003aa2c0, 0x003aa278,
    0x003aa238, 0x003aa1f8, 0x003aa1c0, 0x003aa188,
    0x003aa168, 0x003aa140, 0x003aa108, 0x003aa0e0,
    0x003aa0b8, 0x003aa088, 0x003aa048, 0x003aa008,
    0x003a9fd8, 0x003a9fa8, 0x003a9f68, 0x003a9f40,
    0x003a9f00, 0x003a9ec8, 0x003a9e90, 0x003a9e48,
    0x003a9e18, 0x003a9dc8, 0x003a9d88, 0x003a9d50,
    0x003a9d20, 0x003a9cf0, 0x003a9cb0, 0x003a9c80,
    0x003a9c50, 0x003a9c18, 0x003a9be8, 0x003a9bc0,
    0x003a9b98, 0x003a9b80, 0x003a9b58, 0x003a9b28,
    0x003a9af8, 0x003a9ab8, 0x003a9a68, 0x003a9a30,
    0x003a9a08, 0x003a99e0, 0x003a99b0, 0x003a9990,
    0x003a9978, 0x003a9940, 0x003a9910, 0x003a98f8,
    0x003a98b8, 0x003a9888, 0x003a9850, 0x003a9810,
    0x003a97d0, (u_int)"\223G\214\343\213l\202\337\214R\222c\223\236\222\205\201I\201I", 0x003a9780, 0x003a9740,
    0x003a9718, 0x003a96e0, 0x003a96b8, 0x003a9680,
    0x003a9640, 0x003a9600, 0x003a95b8, 0x003a9578,
    (u_int)"\226\241\225\373\214\343\213l\202\337\214R\222c\223\236\222\205\201I\201I", 0x003a9528, 0x003a9500, 0x003a94e0,
    0x003a94b8, 0x003a9480, 0x003a9440, 0x003a9410,
    0x003a93e0, 0x003a93b0, 0x003a9360, 0x003a9328,
    0x003a92e8, 0x003a92b0, 0x003a9270, 0x003a9248,
    0x003a9210, 0x003a91e0, 0x003a9198, 0x003a9158,
    0x003a9120, 0x003a9100, 0x003a90c8, 0x003a90b0,
    0x003a9088, 0x003a9050, 0x003a9030, 0x003a8fe8,
    0x003a8fb0, (u_int)"\215\266\227\203\221D\222c\211\212\217\343\201I\201I", 0x003a8f60, 0x003a8f30,
    0x003a8f10, 0x003a8ed0, 0x003a8eb0, 0x003a8e78,
    0x003a8e40, 0x003a8e08, 0x003a8dc0, 0x003a8d80,
    0x003a8d48, 0x003a8d08, 0x003a8ce0, 0x003a8cb0,
    0x003a8c78, 0x003a8c48, 0x003a8c18, 0x003a8bd8,
    0x003a8b90, 0x003a8b70, 0x003a8b28, 0x003a8af8,
    0x003a8ad0, 0x003a8aa8, 0x003a8a68, 0x003a8a38,
    0x003a8a08, 0x003a89c8, 0x003a89a0, 0x003a8958,
    0x003a8940, 0x003a88f8, 0x003a88b0, 0x003a8870,
    0x003a8830, 0x003a87f0, 0x003a87b0, 0x003a8780,
    0x003a8738, 0x003a8708, 0x003a86e8, 0x003a86b0,
    (u_int)"\223G\211\207\214R\225\224\221\340\223\236\222\205\201I\201I", 0x003a8658, 0x003a8608, 0x003a85c0,
    0x003a8578, 0x003a8538, 0x003a84f8, (u_int)"\226{\220w\223\214\202\311\223G\225\224\221\340\217\343\227\244\201I\201I",
    0x003a84a0, 0x003a8468, 0x003a8428, 0x003a8400,
    0x003a83e0, 0x003a83a8, 0x003a8380, 0x003a8340,
    (u_int)"\226\241\225\373\211\207\214R\225\224\221\340\223\236\222\205\201I\201I", 0x003a82e8, 0x003a8298, 0x003a8250,
    0x003a8220, 0x003a81e0, 0x003a81a0, 0x003a8178,
    0x003a8140, 0x003a8100, 0x003a80c0, 0x003a8080,
    0x003a8040, 0x003a8000, (u_int)"\215\266\211E\227\274\227\203\220i\214R\217\207\222\262\201I\201I", 0x003a7fc0,
    0x003a7f80, (u_int)"\215\266\211E\227\274\227\203\214R\214\343\225\373\202\311\223G\225\232\225\272\217o\214\273\201I\201I", 0x003a7f38, (u_int)"\223G\234W\225\272\225\224\221\340\221\275\220\224\212m\224F\201I\201I"
};
/* 0x36ec60 .data 20 B */
static u_int name_table[5] = {
    (u_int)"\214Z\216\322", (u_int)"\227\203\223\277", (u_int)"\226\320\223\277", (u_int)"\223\325\214Z",
    0x003bc090
};
/* 0x36ec80 .data 1416 B */
static u_int situ_mes_data[354] = {
    0x00090000, 0x00000100, 0x0000180d, 0x180d0000,
    0x00000000, 0x0000180d, 0x180d0000, 0x00000000,
    0x0000180d, 0x180d0000, 0x00000000, 0x0000180a,
    0x180a0000, 0x00040000, 0x0000180a, 0x00070004,
    0x00040100, 0x00000009, 0x00090004, 0x00040000,
    0x0000180a, 0x00070104, 0x00040100, 0x01000007,
    0x00090004, 0x02040100, 0x00000007, 0x180a0004,
    0x00040000, 0x0000180a, 0x180a0004, 0x00040000,
    0x0000180a, 0x180a0004, 0x00040000, 0x00011809,
    0x18090004, 0x00040001, 0x01000009, 0x000b0003,
    0x00030100, 0x0100000b, 0x180d0003, 0x00030000,
    0x0000180d, 0x180d0003, 0x00030000, 0x0000180d,
    0x180d0003, 0x00030000, 0x0000180d, 0x000b0203,
    0x00030000, 0x0000180d, 0x180d0003, 0x00030000,
    0x0100000b, 0x000b0003, 0x00030100, 0x0100000b,
    0x000b0003, 0x00030000, 0x0000180d, 0x180d0003,
    0x00030000, 0x0000180d, 0x18090003, 0x00030000,
    0x00001809, 0x18090003, 0x00030000, 0x00001809,
    0x000b0003, 0x00010100, 0x00001808, 0x00080001,
    0x00010100, 0x00000008, 0x00080001, 0x00010000,
    0x01000008, 0x180d0001, 0x00010000, 0x0000180d,
    0x180d0001, 0x00010000, 0x0000180d, 0x180d0001,
    0x00000000, 0x00001809, 0x18090000, 0x00000100,
    0x00001809, 0x18090000, 0x00000000, 0x01001809,
    0x18090000, 0x00000100, 0x01001809, 0x18090000,
    0x00000000, 0x00001809, 0x00090000, 0x00000100,
    0x00001809, 0x18090000, 0x00000000, 0x00001809,
    0x000b0003, 0x00000100, 0x00001809, 0x18090000,
    0x00000000, 0x00001809, 0x18090000, 0x00000000,
    0x00001809, 0x18090000, 0x00000000, 0x01000009,
    0x18090000, 0x00000000, 0x00001809, 0x18090000,
    0x00000000, 0x00001809, 0x00090000, 0x00000100,
    0x01001809, 0x18090000, 0x00000100, 0x01001809,
    0x00090000, 0x00000100, 0x01000009, 0x18090000,
    0x00000100, 0x00001809, 0x180d0000, 0x00000000,
    0x00001809, 0x180a0004, 0x00000100, 0x0000000b,
    0x000b0000, 0x00040000, 0x00000009, 0x18090000,
    0x00000000, 0x00001809, 0x18090000, 0x00000000,
    0x01001809, 0x18090000, 0x00000100, 0x00001809,
    0x180d0000, 0x00000000, 0x00001809, 0x18090000,
    0x00000100, 0x01000009, 0x00090000, 0x00000100,
    0x00001809, 0x180a0000, 0x00000100, 0x01000009,
    0x18090000, 0x00000100, 0x01001809, 0x18090000,
    0x00000100, 0x01001809, 0x18090000, 0x00000000,
    0x01000009, 0x18090000, 0x00000100, 0x01001809,
    0x18090000, 0x00000000, 0x0100180a, 0x18090000,
    0x00000000, 0x01001809, 0x18090000, 0x00000100,
    0x01001809, 0x18090000, 0x00000000, 0x00001809,
    0x00090000, 0x00000100, 0x01001809, 0x18090000,
    0x00030000, 0x0000000b, 0x18080001, 0x00000000,
    0x00001809, 0x18090000, 0x00000000, 0x00001809,
    0x18090000, 0x00000000, 0x00001809, 0x180b0003,
    0x00030100, 0x0000180b, 0x18090000, 0x00000100,
    0x01001809, 0x18090000, 0x00000000, 0x00001809,
    0x18090000, 0x00000000, 0x00001809, 0x18070004,
    0x00000000, 0x00001809, 0x18090000, 0x00000000,
    0x01000009, 0x18070004, 0x00000000, 0x00000009,
    0x18090000, 0x00000000, 0x00001809, 0x180b0003,
    0x00000100, 0x01001809, 0x18090000, 0x00000000,
    0x01000009, 0x180d0000, 0x00000000, 0x00001809,
    0x00090000, 0x00000100, 0x00001809, 0x18090000,
    0x00000000, 0x00001809, 0x18090000, 0x00000100,
    0x01001809, 0x18090000, 0x00000100, 0x01001809,
    0x18090000, 0x00030100, 0x0000180b, 0x000b0003,
    0x00000100, 0x01001809, 0x18090000, 0x00000100,
    0x00001809, 0x180b0003, 0x00000000, 0x00001809,
    0x18070004, 0x00040000, 0x01000007, 0x18090000,
    0x00000100, 0x01001809, 0x00090000, 0x00000100,
    0x01000009, 0x18070004, 0x00000000, 0x00001809,
    0x18090000, 0x00000000, 0x00001809, 0x000b0000,
    0x00000000, 0x00001809, 0x00080001, 0x00000100,
    0x01001809, 0x18090000, 0x00000100, 0x01001809,
    0x18090000, 0x00000000, 0x00001809, 0x18090000,
    0x00030000, 0x0100000b, 0x18090000, 0x00000100,
    0x00000009, 0x00070004, 0x00000100, 0x01001809,
    0x00090000, 0x00030100, 0x0100000b, 0x18090000,
    0x00000100, 0x01001809, 0x18090000, 0x00000100,
    0x00001809, 0x18090000, 0x00030000, 0x0100000b,
    0x18090000, 0x00000000, 0x00001809, 0x18090000,
    0x00000000, 0x00001809, 0x000b0003, 0x00030100,
    0x0000180b, 0x18090000, 0x00000000, 0x00001809,
    0x00090000, 0x00000000, 0x00001809, 0x18090000,
    0x00000100, 0x01001809, 0x18090000, 0x00000000,
    0x00001809, 0x18090000, 0x00000000, 0x01000009,
    0x18090000, 0x00000000, 0x01001809, 0x18090000,
    0x00000100, 0x01001809, 0x18090000, 0x00000100,
    0x01001809, 0x00090000, 0x00000100, 0x00001809,
    0x18090000, 0x00000100, 0x01000009, 0x18090000,
    0x00000000, 0x01000009
};
/* 0x36f210 .data 2176 B */
u_int scenario_data[544] = {
    0x00060503, 0x01d90126, 0x01160130, 0x00c201a6,
    0x01a6018a, 0x012601dd, 0x02560208, 0x130c0701,
    0x06010b00, 0x0c010b0c, 0x08110a01, 0x05010d02,
    0x0e031110, 0x0c130401, 0x00000f04, 0x00000000,
    0xf61400f6, 0x00d81400, 0x1400d814, 0x00000000,
    0x015e0000, 0x01c201c2, 0x015e01c2, 0x015e015e,
    0x015e015e, 0x0000015e, 0x02260000, 0x01c201c2,
    0x015e01c2, 0x015e015e, 0x015e015e, 0x0000015e,
    0x0a0e0000, 0x00010e01,
    [48] = 0x01010000, 0x00020100, 0x01000301, 0x0a010006,
    0x000b0100, 0x01000c01, 0x02010101, 0x01030101,
    0x01010601, 0x0b01010a, 0x010c0101,
    [68] = 0x00060304, 0x019e0142, 0x007c00b6, 0x01c2023f,
    0x023e0096, 0x0096020a, 0x00f50178, 0x100d0201,
    0x0d010b06, 0x0c070407, 0x12170c01, 0x0a010d08,
    0x0e091706, 0x06150301, 0x08010f0a, 0x100b0a0f,
    0xfb140afb, 0x0ae2140a, 0x1e0ae21e, 0x00000000,
    0x015e0000, 0x01c2015e, 0x01c201c2, 0x015e015e,
    0x015e015e, 0x0000015e, 0x02260000, 0x01c201c2,
    0x01c201c2, 0x015e015e, 0x015e015e, 0x00000226,
    0x0a100000, 0x00010f07, 0x00c80100, 0x01000101,
    0xc80100c9, 0x02010102, 0x0001c901,
    [116] = 0x00010000, 0x00050100, 0x01000601, 0x08010007,
    0x00090100, 0x01000a01, 0x0501000d, 0x01060101,
    0x01010701, 0x09010108, 0x010a0101, 0x00010d01,
    [136] = 0x00030400, 0x028a00ac, 0x0258017f, 0x01a601f3,
    0x00000000, 0x00000000, 0x00000000, 0x1a070a01,
    0x02010b0c, 0x0c0d180f, 0x11140100, 0x00000d0f,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x001e1400, 0x14ec1e14, 0x2814ec28, 0x00000000,
    0x01c20000, 0x01c201c2, 0x01c201c2, 0x01c201c2,
    0x01c200fa, 0x0000015e, 0x02260000, 0x02260226,
    0x02260226, 0x01c201c2, 0x01c2015e, 0x0000015e,
    0x0f100000, 0x00010d05, 0x000c0100, 0x01000d01,
    0x0d01010c, 0x00000001,
    [184] = 0x00010000, 0x00010100, 0x01000201, 0x04010003,
    0x00050100, 0x01001201, 0x02010101, 0x01030101,
    0x01010401, 0x12010105, 0x00000001,
    [204] = 0x00000002,
    [220] = 0x001e1400, 0x14ec1e14, 0x2814ec28, 0x00000000,
    0x01c20000, 0x02260226, 0x01c20226, 0x015e01c2,
    0x015e015e, 0x0000015e, 0x028a0000, 0x02260226,
    0x02260226, 0x02260226, 0x02260226, 0x00000226,
    0x0a0b0000, 0x0001090b, 0x00010100, 0x01000201,
    0x04010003, 0x00050100, 0x01010101, 0x03010102,
    0x01040101, 0x00010501, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00010000, 0x00010100, 0x01000201, 0x04010003,
    0x01010100, 0x01010201, 0x04010103, 0x00000001,
    [272] = 0x00000001,
    [288] = (u_int)OptionOpEdInput + 0x8d, 0x1ef61e14, 0x2814ec32, 0x00000000,
    0x01c20000, 0x02260226, 0x02260226, 0x01c20226,
    0x01c201c2, 0x000001c2, 0x028a0000, 0x02260226,
    0x02260226, 0x02260226, 0x0226028a, 0x00000226,
    0x060a0000, 0x00010b0b, 0x00010100, 0x01000201,
    0x04010003, 0x00050100, 0x01010101, 0x03010102,
    0x01040101, 0x00010501, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00010000, 0x00010100, 0x01000201, 0x04010003,
    0x00050100, 0x01020101, 0x03010202, 0x02040102,
    0x00020501,
    [340] = 0x00040001, 0x027101ea, 0x01ea0271, 0x0271021c,
    0x021c0271, 0x00000000, 0x00000000, 0x19160801,
    0x09010d12, 0x0e131619, 0x19140a01, 0x0e010b10,
    0x0c111419, 0x00000000, 0x00000000, 0x00000000,
    0x05281e05, 0x1ef6281e, 0x321ef632, 0x00000000,
    0x02260000, 0x01c201c2, 0x01c201c2, 0x01c2028a,
    0x01c201c2, 0x0000015e, 0x02260000, 0x01c201c2,
    0x01c201c2, 0x01c2028a, 0x01c201c2, 0x000001c2,
    0x100c0000, 0x00010d0b, 0x00010100, 0x01000201,
    0x04010003, 0x00050100, 0x01020101, 0x03010202,
    0x02040102, 0x00020501, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00010000, 0x00010100, 0x01000201, 0x04010003,
    0x00050100, 0x01000601, 0x02010201, 0x02030102,
    0x01020401, 0x06010205, 0x00000002,
    [408] = 0x00000201,
    [424] = 0x0532280a, 0x2800281e, 0x321ef63c, 0x00000000,
    0x02260000, 0x02260226, 0x02260226, 0x01c20226,
    0x01c201c2, 0x000001c2, 0x02260000, 0x02260226,
    0x02260226, 0x02260226, 0x015e015e, 0x0000015e,
    0x090b0000, 0x00010d0d, 0x00010100, 0x01000201,
    0x04010003, 0x00050100, 0x01000601, 0x02010201,
    0x02030102, 0x01020401, 0x06010205, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00010000, 0x00010100, 0x01000201, 0x04010003,
    0x00050100, 0x01000601, 0x02010201, 0x02030102,
    0x01020401, 0x06010205, 0x00000002,
    [476] = 0x00030002, 0x011700f1, 0x014501fc, 0x00c80177,
    0x00000000, 0x00000000, 0x00000000, 0x0b0a0d00,
    0x11000d16, 0x0e170d14, 0x080f0400, 0x00000f18,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    (u_int)_dtoa_r + 0xe88, 0x1e003228, 0x321e0032, 0x00000000,
    0x02260000, 0x02260226, 0x02260226, 0x02260226,
    0x02260226, 0x0000015e, 0x02260000, 0x02260226,
    0x02260226, 0x02260226, 0x02260226, 0x0000015e,
    0x0c110000, 0x00010f0d, 0x00010100, 0x01000201,
    0x04010003, 0x00050100, 0x01000601, 0x02010201,
    0x02030102, 0x01020401, 0x06010205, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00010000, 0x00010100, 0x01000201, 0x04010003,
    0x00050100, 0x01000601, 0x01010007, 0x02020102,
    0x01020301, 0x05010204, 0x02060102, 0x00020701
};
/* 0x36fa90 .data 1088 B */
u_int situ_save_data[272] = {
    0
};
/* 0x36fed0 .data 2576 B */
u_int situation_data[644] = {
    0
};
