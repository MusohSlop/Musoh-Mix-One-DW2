/* Data of 048_event.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _nGeneMot[29];
static u_int _nGeneHorseMot[29];
static u_char EndEventDeadFlag_rob[4];
static u_char EvBaseYANG[4];
static u_char EndEventDeadFlag_evcont[16];
static u_char EvBaseMATRIX[64];

/* 0x370e00 .data 116 B */
static u_int _nGeneMot[29] = {
    0x00000000, 0x00000001, 0x00000002, 0x00000003,
    0x00000004, 0x00000005, 0x00000006, 0x00000007,
    0x00000008, 0x00000009, 0x0000000a, 0x0000000b,
    0x0000000c, 0x0000000d, 0x0000000e, 0x0000000e,
    0x0000000e, 0x0000000e, 0x0000000e, 0x0000000f,
    0x0000000e, 0x0000000e, 0x00000010, 0x0000000e,
    0x00000010, 0x0000000e, 0x0000000f, 0x0000000e,
    0x0000000e
};
/* 0x370e78 .data 116 B */
static u_int _nGeneHorseMot[29] = {
    0x00000066, 0x00000066, 0x00000066, 0x00000067,
    0x00000065, 0x00000068, 0x00000065, 0x00000065,
    0x00000065, 0x00000065, 0x00000065, 0x00000065,
    0x00000066, 0x00000065, 0x00000065, 0x00000065,
    0x00000065, 0x00000065, 0x00000065, 0x00000066,
    0x00000065, 0x00000065, 0x00000066, 0x00000065,
    0x00000066, 0x00000065, 0x00000066, 0x00000065,
    0x00000065
};
/* 0x3bce5c .sbss 4 B, size from next symbol */
static u_char EndEventDeadFlag_rob[4];
/* 0x3bce60 .sbss 4 B, size from next symbol */
static u_char EvBaseYANG[4];
/* 0x426440 .bss 16 B, size from next symbol */
static u_char EndEventDeadFlag_evcont[16];
/* 0x426450 .bss 64 B, size from next symbol */
static u_char EvBaseMATRIX[64];
