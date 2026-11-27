/* Data of 043_miyalist.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int EvrobLiveID[50];
extern u_int ViewRotForEffect[4];
extern u_int ViewRotMatForEffLight[16];
static u_char SheetObjStack[4];
static u_char TopOfSheetObj[4];
static u_char EndOfSheetObj[4];
static u_char EffectObjStack[4];
static u_char TopOfEffectObj[4];
static u_char EndOfEffectObj[4];
static u_char EffLightObjStack[4];
static u_char TopOfEffLightObj[4];
static u_char EndOfEffLightObj[4];
static u_char Vu1PartObjStack[4];
static u_char TopOfVu1PartObj[4];
static u_char EndOfVu1PartObj[4];
static u_char ContObjStack[4];
static u_char TopOfContObj[4];
static u_char EndOfContObj[4];
static u_char EvrobObjStack[4];
static u_char TopOfEvrobObj[4];
static u_char EndOfEvrobObj[4];
static u_char EvContObjStack[4];
static u_char TopOfEvContObj[4];
static u_char EndOfEvContObj[4];
static u_char ZsortEffectObj[3200];

/* 0x36c610 .data 200 B */
u_int EvrobLiveID[50] = {
    0
};
/* 0x36c6e0 .data 16 B */
u_int ViewRotForEffect[4] = {
    0
};
/* 0x36c6f0 .data 64 B */
u_int ViewRotMatForEffLight[16] = {
    0
};
/* i.207 (.sbss, 4 B at 0x3bcde0): function-local static, defined by its function source */
/* 0x3bcde4 .sbss 4 B, size from next symbol */
static u_char SheetObjStack[4];
/* 0x3bcde8 .sbss 4 B, size from next symbol */
static u_char TopOfSheetObj[4];
/* 0x3bcdec .sbss 4 B, size from next symbol */
static u_char EndOfSheetObj[4];
/* 0x3bcdf0 .sbss 4 B, size from next symbol */
static u_char EffectObjStack[4];
/* 0x3bcdf4 .sbss 4 B, size from next symbol */
static u_char TopOfEffectObj[4];
/* 0x3bcdf8 .sbss 4 B, size from next symbol */
static u_char EndOfEffectObj[4];
/* 0x3bcdfc .sbss 4 B, size from next symbol */
static u_char EffLightObjStack[4];
/* 0x3bce00 .sbss 4 B, size from next symbol */
static u_char TopOfEffLightObj[4];
/* 0x3bce04 .sbss 4 B, size from next symbol */
static u_char EndOfEffLightObj[4];
/* 0x3bce08 .sbss 4 B, size from next symbol */
static u_char Vu1PartObjStack[4];
/* 0x3bce0c .sbss 4 B, size from next symbol */
static u_char TopOfVu1PartObj[4];
/* 0x3bce10 .sbss 4 B, size from next symbol */
static u_char EndOfVu1PartObj[4];
/* 0x3bce14 .sbss 4 B, size from next symbol */
static u_char ContObjStack[4];
/* 0x3bce18 .sbss 4 B, size from next symbol */
static u_char TopOfContObj[4];
/* 0x3bce1c .sbss 4 B, size from next symbol */
static u_char EndOfContObj[4];
/* 0x3bce20 .sbss 4 B, size from next symbol */
static u_char EvrobObjStack[4];
/* 0x3bce24 .sbss 4 B, size from next symbol */
static u_char TopOfEvrobObj[4];
/* 0x3bce28 .sbss 4 B, size from next symbol */
static u_char EndOfEvrobObj[4];
/* 0x3bce2c .sbss 4 B, size from next symbol */
static u_char EvContObjStack[4];
/* 0x3bce30 .sbss 4 B, size from next symbol */
static u_char TopOfEvContObj[4];
/* 0x3bce34 .sbss 4 B, size from next symbol */
static u_char EndOfEvContObj[4];
/* 0x4061f0 .bss 3200 B, size from next symbol */
static u_char ZsortEffectObj[3200];
