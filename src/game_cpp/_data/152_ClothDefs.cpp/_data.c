/* Data of 152_ClothDefs.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int s_flagDefs[13];
extern const u_int s_clothDefs[483];

/* .data 52 B */
u_int s_flagDefs[13] = {
    0
};
/* .rodata 1932 B */
const u_int s_clothDefs[483] = {
    0x00000000, 0xffffffff, 0x3ecccccd, 0x41f00000,
    0x3f866666, 0x49ef4200, 0x4a958940, 0x47992000,
    0x47bf6800, 0x3dcccccd, 0x0000000a, 0x0000006c,
    0x00000001, 0x00000000, 0x00000000, 0x00000000,
    0x00000100, 0x00000000, 0x00000000, 0x00010000,
    0x00000000, 0x00000001, 0x00000000, 0x3f800000,
    0x41700000, 0x40400000, 0x47e5b001, 0x47e5b001,
    0x47192000, 0x46992000, 0x3f000000, 0x00000009,
    0x0000003c, 0x00000000, 0x00000000, 0x03030303,
    0x03030303, 0x01010303, 0x01010100, 0x03030303,
    0x03030303, 0x00000303, 0x00000002, 0x00000001,
    0x3f800000, 0x41f00000, 0x3d4ccccd, 0x47bf6800,
    0x473f6800, 0x45992000, 0x4665b000, 0x3dcccccd,
    0x0000000a, 0x0000003c, 0x00000000, 0x00000000,
    0x03030303, 0x03030303, 0x01010303, 0x01010100,
    0x03030303, 0x03030303, 0x00000303, 0x00000003,
    0x00000002, 0x3f800000, 0x41700000, 0x40400000,
    0x483f6800, 0x47192000, 0x45992000, 0x45992000,
    0x3f4ccccd, 0x00000010, 0x0000003c, 0x00000001,
    0x00000000, 0x03030303, 0x03030303, 0x01010303,
    0x01010100, 0x03030303, 0x03030303, 0x00000303,
    0x00000004, 0x00000002, 0x3f800000, 0x41700000,
    0x40400000, 0x483f6800, 0x47192000, 0x45992000,
    0x45992000, 0x3f4ccccd, 0x00000010, 0x0000003c,
    0x00000001, 0x00000000, 0x03030303, 0x03030303,
    0x01010303, 0x01010100, 0x03030303, 0x03030303,
    0x00000303, 0x00000005, 0x00000006, 0x3f800000,
    0x414e6667, 0x3fc00000, 0x483f6800, 0x47f8d3ff,
    0x46192000, 0x463f6800, 0x3dcccccd, 0x00000008,
    0x0000003c, 0x00000001, 0x00000001, 0x03030303,
    0x01030303, 0x01010303, 0x01010100, 0x03030303,
    0x03030303, 0x00000303, 0x00000006, 0x00000008,
    0x3f800000, 0x41100000, 0x3fd33333, 0x480f8e00,
    0x483f6800, 0x46192000, 0x463f6800, 0x3e800000,
    0x00000007, 0x0000003c, 0x00000001, 0x00000001,
    0x03030303, 0x03000003, 0x01010303, 0x01010100,
    0x03030303, 0x03030303, 0x00000303, 0x00000007,
    0x0000000a, 0x3f800000, 0x41f00000, 0x3fc00000,
    0x47bf6800, 0x473f6800, 0x46192000, 0x46192000,
    0x3dcccccd, 0x0000000a, 0x0000003c, 0x00000000,
    0x00000000, 0x03010303, 0x03030303, 0x01010303,
    0x01010100, 0x03030301, 0x03030303, 0x00000303,
    0x00000008, 0x0000000b, 0x3f800000, 0x41700000,
    0x40400000, 0x47992000, 0x483f6800, 0x48bf6800,
    0x483f6800, 0x3dcccccd, 0x00000010, 0x0000003c,
    0x00000000, 0x00000000, 0x00030000, 0x03000000,
    0x01010300, 0x01010100, 0x03030300, 0x00030003,
    0x00000000, 0x00000009, 0x0000000b, 0x3f800000,
    0x41700000, 0x40400000, 0x47992000, 0x483f6800,
    0x48bf6800, 0x483f6800, 0x3dcccccd, 0x00000010,
    0x0000003c, 0x00000000, 0x00000000, 0x00030000,
    0x03000000, 0x01010300, 0x01010100, 0x03030300,
    0x00030003, 0x00000000, 0x0000000a, 0x00000012,
    0x3f800000, 0x41700000, 0x3fc00000, 0x480f8e00,
    0x480f8e00, 0x45992000, 0x46192000, 0x3dcccccd,
    0x00000008, 0x0000003c, 0x00000001, 0x00000000,
    0x03030303, 0x03030303, 0x01010303, 0x01010100,
    0x03030303, 0x03030303, 0x00000303, 0x0000000b,
    0x00000013, 0x3f800000, 0x41f00000, 0x41400000,
    0x46992000, 0x47bf6800, 0x45992000, 0x45992000,
    0x3f000000, 0x0000000d, 0x0000003c, 0x00000001,
    0x00000000, 0x03030303, 0x03030303, 0x01010303,
    0x03010100, 0x03030303, 0x03030303, 0x00000303,
    0x0000000c, 0x00000013, 0x3f800000, 0x41f00000,
    0x41400000, 0x46992000, 0x47bf6800, 0x45992000,
    0x45992000, 0x3f000000, 0x0000000d, 0x0000003c,
    0x00000001, 0x00000000, 0x03030303, 0x03030303,
    0x01010303, 0x03010100, 0x03030303, 0x03030303,
    0x00000303, 0x0000000d, 0x00000013, 0x3f800000,
    0x41f00000, 0x41400000, 0x47bf6800, 0x46992000,
    0x45992000, 0x45992000, 0x3e4ccccd, 0x0000000d,
    0x0000003c, 0x00000001, 0x00000000, 0x03030303,
    0x03030303, 0x01010303, 0x03010100, 0x03030303,
    0x03030303, 0x00000303, 0x0000000e, 0x00000013,
    0x3f800000, 0x41f00000, 0x41400000, 0x47bf6800,
    0x46992000, 0x45992000, 0x45992000, 0x3f000000,
    0x0000000d, 0x0000003c, 0x00000001, 0x00000000,
    0x03030303, 0x03030303, 0x01010303, 0x03010100,
    0x03030303, 0x03030303, 0x00000303, 0x0000000f,
    0x00000015, 0x3f800000, 0x41700000, 0x3fc00000,
    0x480f8e00, 0x480f8e00, 0x45e5b000, 0x463f6800,
    0x3ecccccd, 0x00000009, 0x0000003c, 0x00000001,
    0x00000001, 0x03030303, 0x03030303, 0x01010303,
    0x01010100, 0x03030303, 0x03030303, 0x00000103,
    0x00000010, 0x00000016, 0x3f800000, 0x41700000,
    0x3fc00000, 0x47e5b001, 0x47e5b001, 0x46992000,
    0x46992000, 0x3dcccccd, 0x00000009, 0x0000003c,
    0x00000000, 0x00000000, 0x03030303, 0x03030303,
    0x00000300, 0x00000000, 0x03030300, 0x03030303,
    0x00000303, 0x00000011, 0x00000016, 0x3f800000,
    0x41700000, 0x3fc00000, 0x47e5b001, 0x47e5b001,
    0x46992000, 0x46992000, 0x3dcccccd, 0x00000009,
    0x0000003c, 0x00000000, 0x00000000, 0x03030303,
    0x03030303, 0x01010300, 0x03010100, 0x03030300,
    0x03030303, 0x00000303, 0x00000012, 0x00000017,
    0x3f800000, 0x41700000, 0x40400000, 0x47e5b001,
    0x46e5b001, 0x46192000, 0x46192000, 0x3dcccccd,
    0x00000010, 0x0000003c, 0x00000001, 0x00000000,
    0x03030303, 0x03030303, 0x01030300, 0x03000000,
    0x03030303, 0x03030303, 0x00000303, 0x00000013,
    0x00000017, 0x3f800000, 0x41700000, 0x40400000,
    0x46e5b001, 0x47e5b001, 0x46192000, 0x46192000,
    0x3dcccccd, 0x00000010, 0x0000003c, 0x00000001,
    0x00000000, 0x03030303, 0x03030303, 0x01030300,
    0x03000000, 0x03030303, 0x03030303, 0x00000303,
    0x00000014, 0x0000001b, 0x3f800000, 0x41700000,
    0x3fc00000, 0x480f8e00, 0x480f8e00, 0x463f6800,
    0x463f6800, 0x3ecccccd, 0x00000008, 0x0000003c,
    0x00000001, 0x00000000, 0x03030303, 0x03030303,
    0x01010303, 0x01010100, 0x03030303, 0x03030303,
    0x00000303, 0x00000015, 0x00000018, 0x3f800000,
    0x41100000, 0x3fc00000, 0x47bf6800, 0x480f8e00,
    0x47192000, 0x47192000, 0x3dcccccd, 0x00000008,
    0x0000003c, 0x00000000, 0x00000000, 0x03030303,
    0x03030303, 0x00000303, 0x00000000, 0x03030303,
    0x01030303, 0x00000303, 0x00000016, 0x00000018,
    0x3f800000, 0x41700000, 0x3fc00000, 0x47992000,
    0x47992000, 0x467ca800, 0x467ca800, 0x3f000000,
    0x00000007, 0x0000003c, 0x00000000, 0x00000000,
    0x03030303, 0x03030303, 0x01010303, 0x03010100,
    0x03030303, 0x03030303, 0x00000303
};
#if DW2_REGION == DW2_REGION_FR
/* nCheckClothID.1608 (.rodata, 28 B): function-local static, defined by its function source */
/* 0x3e20f8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e20f8[] = "17CEulerInteraction";
/* 0x3e2110 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2110[] = "16CCollisionObject";
/* 0x3e2128 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2128[] = "10CSdfReader";
/* 0x3e2138 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2138[] = "7CCamera";
/* 0x3e2148 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2148[] = "bad_alloc";
/* 0x3e2158 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2158[] = "16CCollisionObject";
/* 0x3e2170 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2170[] = "10CSdfReader";
/* 0x3e2180 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2180[] = "7CCamera";
/* 0x3e2190 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2190[] = "Q22FU5CFile";
#elif DW2_REGION == DW2_REGION_DE
/* nCheckClothID.1608 (.rodata, 28 B): function-local static, defined by its function source */
/* 0x3e1f28 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1f28[] = "17CEulerInteraction";
/* 0x3e1f40 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1f40[] = "16CCollisionObject";
/* 0x3e1f58 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1f58[] = "10CSdfReader";
/* 0x3e1f68 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1f68[] = "7CCamera";
/* 0x3e1f78 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1f78[] = "bad_alloc";
/* 0x3e1f88 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1f88[] = "16CCollisionObject";
/* 0x3e1fa0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1fa0[] = "10CSdfReader";
/* 0x3e1fb0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1fb0[] = "7CCamera";
/* 0x3e1fc0 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1fc0[] = "Q22FU5CFile";
#elif DW2_REGION >= DW2_REGION_EU
/* nCheckClothID.1608 (.rodata, 28 B): function-local static, defined by its function source */
/* 0x3e0938 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0938[] = "17CEulerInteraction";
/* 0x3e0950 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0950[] = "16CCollisionObject";
/* 0x3e0968 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0968[] = "10CSdfReader";
/* 0x3e0978 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0978[] = "7CCamera";
/* 0x3e0988 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0988[] = "bad_alloc";
/* 0x3e0998 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0998[] = "16CCollisionObject";
/* 0x3e09b0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e09b0[] = "10CSdfReader";
/* 0x3e09c0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e09c0[] = "7CCamera";
/* 0x3e09d0 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e09d0[] = "Q22FU5CFile";
#elif DW2_REGION >= DW2_REGION_US
/* nCheckClothID.1608 (.rodata, 28 B): function-local static, defined by its function source */
/* 0x3dcff8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dcff8[] = "17CEulerInteraction";
/* 0x3dd010 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd010[] = "16CCollisionObject";
/* 0x3dd028 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd028[] = "10CSdfReader";
/* 0x3dd038 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd038[] = "7CCamera";
/* 0x3dd048 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd048[] = "bad_alloc";
/* 0x3dd058 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd058[] = "16CCollisionObject";
/* 0x3dd070 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd070[] = "10CSdfReader";
/* 0x3dd080 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd080[] = "7CCamera";
/* 0x3dd090 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd090[] = "Q22FU5CFile";
#else
/* nCheckClothID.1611 (.rodata, 28 B): function-local static, defined by its function source */
/* 0x3b6b08 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6b08[] = "17CEulerInteraction";
/* 0x3b6b20 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6b20[] = "16CCollisionObject";
/* 0x3b6b38 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6b38[] = "10CSdfReader";
/* 0x3b6b48 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6b48[] = "7CCamera";
/* 0x3b6b58 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6b58[] = "bad_alloc";
/* 0x3b6b68 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6b68[] = "16CCollisionObject";
/* 0x3b6b80 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6b80[] = "10CSdfReader";
/* 0x3b6b90 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6b90[] = "7CCamera";
/* 0x3b6ba0 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6ba0[] = "Q22FU5CFile";
#endif
